// SPDX-License-Identifier: GPL-2.0-only
#include <linux/delay.h>
#include <linux/interrupt.h>
#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/of.h>
#include <linux/of_irq.h>
#include <linux/slab.h>
#include <linux/unaligned.h>

#include "bcm4773_sensorhub.h"

static void bcm4773_irq_work_func(struct work_struct *work)
{
	struct bcm4773_hub *hub =
		container_of(work, struct bcm4773_hub, irq_work);
	int ret;

	if (hub->stopping || hub->suspended || !hub->ready)
		return;
	ret = bcm4773_hub_pump(hub);
	if (ret)
		dev_dbg(hub->dev, "bcm4773: RX pump: %d\n", ret);
}

static void bcm4773_poll_work_func(struct work_struct *work)
{
	struct bcm4773_hub *hub =
		container_of(to_delayed_work(work), struct bcm4773_hub, poll_work);
	u32 period;

	if (hub->stopping || hub->suspended || !hub->ready)
		return;
	bcm4773_hub_pump(hub);
	if (!hub->lsm6dso.buffer_enabled || !hub->lsm6dso.enabled ||
	    !hub->lsm6dso.active)
		return;
	period = clamp_t(u32, hub->lsm6dso.period_ms, 20, 500);
	schedule_delayed_work(&hub->poll_work, msecs_to_jiffies(period));
}

static irqreturn_t bcm4773_irq_handler(int irq, void *dev_id)
{
	struct bcm4773_hub *hub = dev_id;

	if (hub->stopping || hub->suspended || !hub->ready)
		return IRQ_HANDLED;
	if (irq == hub->hub_irq && hub->hub_irq > 0) {
		bcm4773_hub_timestamp_tick(hub);
		gpiod_set_value_cansleep(hub->ap_sleep, 0);
		udelay(10);
		gpiod_set_value_cansleep(hub->ap_sleep, 1);
	}
	schedule_work(&hub->irq_work);
	return IRQ_HANDLED;
}

static void bcm4773_reset_work_func(struct work_struct *work)
{
	struct bcm4773_hub *hub =
		container_of(to_delayed_work(work), struct bcm4773_hub, reset_work);
	const struct firmware *fw;
	bool operational;
	int ret;

	if (hub->stopping || hub->suspended)
		return;
	mutex_lock(&hub->lsm6dso.config_lock);
	mutex_lock(&hub->command_lock);
	if (hub->stopping || hub->suspended)
		goto out;
	operational = hub->ready && hub->booted;
	hub->ready = false;
	cancel_work_sync(&hub->irq_work);
	cancel_delayed_work_sync(&hub->poll_work);
	mutex_lock(&hub->lsm6dso.lock);
	hub->lsm6dso.active = false;
	mutex_unlock(&hub->lsm6dso.lock);
	if (operational) {
		ret = bcm4773_ssp_command_locked(hub,
						 BCM4773_SSP_AP_STATUS_SHUTDOWN, 0);
		if (ret)
			dev_warn(hub->dev, "bcm4773: shutdown request failed: %d\n",
				 ret);
	}
	bcm4773_hub_shutdown(hub);
	ret = request_firmware(&fw, BCM4773_FIRMWARE_NAME, hub->dev);
	if (ret)
		goto error;
	if (hub->stopping || hub->suspended) {
		release_firmware(fw);
		goto out;
	}
	ret = bcm4773_hub_boot(hub, fw->data, fw->size);
	release_firmware(fw);
	if (ret)
		goto error;
	if (hub->stopping || hub->suspended)
		goto out;
	ret = bcm4773_hub_init_sensors(hub);
	if (ret)
		goto error;
	ret = bcm4773_lsm6dso_restore(&hub->lsm6dso);
	if (ret)
		goto error;
	hub->ready = true;
	if (hub->lsm6dso.buffer_enabled && hub->lsm6dso.enabled &&
	    hub->lsm6dso.active)
		schedule_delayed_work(&hub->poll_work,
				      msecs_to_jiffies(hub->lsm6dso.period_ms));
	hub->reset_count = 0;
	goto out;
error:
	dev_err(hub->dev, "bcm4773: reset failed: %d\n", ret);
	if (!hub->stopping && !hub->suspended && hub->reset_count < 5) {
		hub->reset_count++;
		schedule_delayed_work(&hub->reset_work,
				      msecs_to_jiffies(1000 * hub->reset_count));
	}
out:
	mutex_unlock(&hub->command_lock);
	mutex_unlock(&hub->lsm6dso.config_lock);
}

static void bcm4773_free_irqs(struct bcm4773_hub *hub)
{
	if (hub->host_irq_requested) {
		free_irq(hub->host_irq, hub);
		hub->host_irq_requested = false;
	}
	if (hub->hub_irq_requested) {
		free_irq(hub->hub_irq, hub);
		hub->hub_irq_requested = false;
	}
}

static void bcm4773_request_irqs(struct bcm4773_hub *hub)
{
	struct device_node *np = hub->dev->of_node;
	int ret;

	hub->host_irq = of_irq_get_byname(np, "host-req");
	if (hub->host_irq < 0 &&
	    !of_property_present(np, "interrupts-extended") &&
	    !of_property_present(np, "interrupts") && hub->spi->irq > 0)
		hub->host_irq = hub->spi->irq;
	if (hub->host_irq > 0) {
		ret = request_threaded_irq(hub->host_irq, NULL,
					   bcm4773_irq_handler,
					   IRQF_TRIGGER_HIGH | IRQF_ONESHOT,
					   "bcm4773-host-req", hub);
		if (ret)
			dev_warn(hub->dev, "bcm4773: host IRQ unavailable: %d\n",
				 ret);
		else
			hub->host_irq_requested = true;
	}

	hub->hub_irq = of_irq_get_byname(np, "shub-int");
	if (hub->hub_irq > 0) {
		ret = request_threaded_irq(hub->hub_irq, NULL,
					   bcm4773_irq_handler,
					   IRQF_TRIGGER_FALLING | IRQF_ONESHOT,
					   "bcm4773-shub-int", hub);
		if (ret)
			dev_warn(hub->dev, "bcm4773: hub IRQ unavailable: %d\n",
				 ret);
		else
			hub->hub_irq_requested = true;
	}
}

static void bcm4773_read_dt_u32(struct device_node *np, const char *name,
				u32 default_value, u32 *value)
{
	u32 temporary;

	*value = default_value;
	if (!of_property_read_u32(np, name, &temporary))
		*value = temporary;
}

int bcm4773_hub_init_sensors(struct bcm4773_hub *hub)
{
	u8 buf[8] = { };
	u8 ap_info[2];
	u8 positions[3];
	u8 glass[1];
	int ret;

	ret = bcm4773_ssp_read_locked(hub, BCM4773_SSP_WHOAMI, 1, buf, 1);
	if (ret < 0)
		return ret;
	if (ret != 1 || buf[0] != BCM4773_ROM_CHIP_ID) {
		dev_err(hub->dev, "bcm4773: unexpected chip id %#x\n", buf[0]);
		return -ENODEV;
	}
	hub->chip_id = buf[0];

	ap_info[0] = hub->ap_type;
	ap_info[1] = hub->ap_rev;
	ret = bcm4773_ssp_write_locked(hub, BCM4773_SSP_AP_INFORMATION,
				ap_info, sizeof(ap_info));
	if (ret)
		return ret;
	positions[0] = hub->accel_position;
	positions[1] = hub->accel_position;
	positions[2] = hub->mag_position;
	ret = bcm4773_ssp_write_locked(hub, BCM4773_SSP_SENSOR_FORMATION,
				positions, sizeof(positions));
	if (ret)
		return ret;
	glass[0] = hub->glass_type;
	ret = bcm4773_ssp_write_locked(hub, BCM4773_SSP_GLASS_TYPE, glass,
				sizeof(glass));
	if (ret)
		dev_warn(hub->dev, "bcm4773: glass type failed: %d\n", ret);

	memset(buf, 0, sizeof(buf));
	ret = bcm4773_ssp_read_locked(hub, BCM4773_SSP_SENSOR_SCANNING, 8,
			       buf, sizeof(buf));
	if (ret < 0)
		return ret;
	if (ret != 8)
		return -EPROTO;
	hub->sensor_mask = get_unaligned_le64(buf);
	if (!hub->sensor_mask)
		return -ENODEV;

	memset(buf, 0, sizeof(buf));
	ret = bcm4773_ssp_read_locked(hub, BCM4773_SSP_FIRMWARE_REV, 4, buf, 4);
	if (ret < 0)
		return ret;
	if (ret != 4)
		return -EPROTO;
	hub->firmware_revision = get_unaligned_le32(buf);

	hub->accel_range_g = 8;
	memset(buf, 0, sizeof(buf));
	ret = bcm4773_ssp_read_locked(hub, BCM4773_SSP_GET_ACCEL_RANGE, 1, buf, 1);
	if (ret == 1 && (buf[0] == 2 || buf[0] == 4 || buf[0] == 8 ||
			 buf[0] == 16))
		hub->accel_range_g = buf[0];
	else
		dev_warn(hub->dev,
			 "bcm4773: accelerometer range query failed; using 8 g\n");

	dev_info(hub->dev,
		 "bcm4773: chip %#x, sensors %#llx, firmware %u, accel %u g\n",
		 hub->chip_id, hub->sensor_mask, hub->firmware_revision,
		 hub->accel_range_g);
	return 0;
}

static int bcm4773_alloc_buffers(struct bcm4773_hub *hub)
{
	hub->ssi_tx = devm_kmalloc(hub->dev, BCM4773_SSI_FRAME_SIZE, GFP_KERNEL);
	hub->ssi_rx = devm_kmalloc(hub->dev, BCM4773_SSI_FRAME_SIZE, GFP_KERNEL);
	hub->tx_payload = devm_kmalloc(hub->dev, BCM4773_MAX_PACKET_PAYLOAD + 8,
				       GFP_KERNEL);
	hub->tx_wrap = devm_kmalloc(hub->dev, BCM4773_MAX_PACKET_PAYLOAD + 8,
				    GFP_KERNEL);
	hub->tx_frame = devm_kmalloc(hub->dev, BCM4773_TX_FRAME_SIZE, GFP_KERNEL);
	hub->rx_frame = devm_kmalloc(hub->dev, BCM4773_RX_FRAME_SIZE, GFP_KERNEL);
	hub->rx_chunk = devm_kmalloc(hub->dev, BCM4773_SSI_MAX_RX_PAYLOAD,
				     GFP_KERNEL);
	hub->rx_stream = devm_kmalloc(hub->dev, BCM4773_RX_BUFFER_SIZE,
				      GFP_KERNEL);
	hub->ssp_stream = devm_kmalloc(hub->dev, BCM4773_SSP_STREAM_SIZE,
				       GFP_KERNEL);
	if (!hub->ssi_tx || !hub->ssi_rx || !hub->tx_payload ||
	    !hub->tx_wrap || !hub->tx_frame || !hub->rx_frame ||
	    !hub->rx_chunk || !hub->rx_stream || !hub->ssp_stream)
		return -ENOMEM;
	return 0;
}

static int bcm4773_probe(struct spi_device *spi)
{
	struct bcm4773_hub *hub;
	struct device_node *np = spi->dev.of_node;
	const struct firmware *fw;
	int ret;

	hub = devm_kzalloc(&spi->dev, sizeof(*hub), GFP_KERNEL);
	if (!hub)
		return -ENOMEM;
	hub->spi = spi;
	hub->dev = &spi->dev;
	hub->host_irq = -1;
	hub->hub_irq = -1;
	spi_set_drvdata(spi, hub);

	hub->power = devm_gpiod_get(&spi->dev, "power", GPIOD_OUT_LOW);
	if (IS_ERR(hub->power))
		return dev_err_probe(&spi->dev, PTR_ERR(hub->power),
				     "failed to get power GPIO\n");
	hub->mcu_req = devm_gpiod_get(&spi->dev, "mcu-req", GPIOD_OUT_LOW);
	if (IS_ERR(hub->mcu_req))
		return dev_err_probe(&spi->dev, PTR_ERR(hub->mcu_req),
				     "failed to get mcu-req GPIO\n");
	hub->mcu_resp = devm_gpiod_get(&spi->dev, "mcu-resp", GPIOD_IN);
	if (IS_ERR(hub->mcu_resp))
		return dev_err_probe(&spi->dev, PTR_ERR(hub->mcu_resp),
				     "failed to get mcu-resp GPIO\n");
	hub->ap_sleep = devm_gpiod_get(&spi->dev, "ap-sleep", GPIOD_OUT_HIGH);
	if (IS_ERR(hub->ap_sleep))
		return dev_err_probe(&spi->dev, PTR_ERR(hub->ap_sleep),
				     "failed to get ap-sleep GPIO\n");
	hub->vdd = devm_regulator_get(&spi->dev, "vdd");
	if (IS_ERR(hub->vdd)) {
		if (PTR_ERR(hub->vdd) == -ENODEV)
			hub->vdd = NULL;
		else
			return dev_err_probe(&spi->dev, PTR_ERR(hub->vdd),
					     "failed to get vdd regulator\n");
	}

	bcm4773_read_dt_u32(np, "ssp-ap-type", 1, &hub->ap_type);
	bcm4773_read_dt_u32(np, "ssp-ap-rev", 1, &hub->ap_rev);
	bcm4773_read_dt_u32(np, "ssp-acc-position", 4, &hub->accel_position);
	bcm4773_read_dt_u32(np, "ssp-mag-position", 7, &hub->mag_position);
	bcm4773_read_dt_u32(np, "ssp-glass-type", 0, &hub->glass_type);

	spi->mode = SPI_MODE_3;
	if (!spi->max_speed_hz)
		spi->max_speed_hz = BCM4773_SPI_MAX_SPEED_HZ;
	ret = spi_setup(spi);
	if (ret)
		return dev_err_probe(&spi->dev, ret, "failed to setup SPI\n");

	mutex_init(&hub->command_lock);
	mutex_init(&hub->tx_lock);
	mutex_init(&hub->spi_lock);
	mutex_init(&hub->pump_lock);
	mutex_init(&hub->rx_lock);
	mutex_init(&hub->lsm6dso.lock);
	mutex_init(&hub->lsm6dso.config_lock);
	hub->lsm6dso.hub = hub;
	hub->lsm6dso.period_ms = BCM4773_DEFAULT_ACCEL_PERIOD_MS;
	hub->lsm6dso.latency_ms = BCM4773_DEFAULT_ACCEL_LATENCY_MS;
	INIT_WORK(&hub->irq_work, bcm4773_irq_work_func);
	INIT_DELAYED_WORK(&hub->poll_work, bcm4773_poll_work_func);
	INIT_DELAYED_WORK(&hub->reset_work, bcm4773_reset_work_func);

	ret = bcm4773_alloc_buffers(hub);
	if (ret)
		return ret;
	ret = request_firmware(&fw, BCM4773_FIRMWARE_NAME, &spi->dev);
	if (ret) {
		dev_err_probe(&spi->dev, ret, "failed to request %s\n",
			      BCM4773_FIRMWARE_NAME);
		goto err_buffers;
	}
	bcm4773_request_irqs(hub);
	mutex_lock(&hub->command_lock);
	ret = bcm4773_hub_boot(hub, fw->data, fw->size);
	if (!ret)
		ret = bcm4773_hub_init_sensors(hub);
	mutex_unlock(&hub->command_lock);
	release_firmware(fw);
	if (ret)
		goto err_shutdown;
	if (!(hub->sensor_mask & BIT(BCM4773_SENSOR_ACCELEROMETER))) {
		ret = -ENODEV;
		goto err_shutdown;
	}
	ret = bcm4773_lsm6dso_register(hub);
	if (ret)
		goto err_shutdown;
	hub->ready = true;
	dev_info(&spi->dev, "bcm4773: sensor hub and LSM6DSO ready\n");
	return 0;

err_shutdown:
	hub->stopping = true;
	mutex_lock(&hub->command_lock);
	bcm4773_hub_shutdown(hub);
	mutex_unlock(&hub->command_lock);
	bcm4773_free_irqs(hub);
	cancel_work_sync(&hub->irq_work);
	cancel_delayed_work_sync(&hub->poll_work);
	cancel_delayed_work_sync(&hub->reset_work);
err_buffers:
	return ret;
}

static void bcm4773_remove(struct spi_device *spi)
{
	struct bcm4773_hub *hub = spi_get_drvdata(spi);

	hub->stopping = true;
	hub->ready = false;
	cancel_delayed_work_sync(&hub->reset_work);
	mutex_lock(&hub->lsm6dso.config_lock);
	mutex_lock(&hub->command_lock);
	cancel_work_sync(&hub->irq_work);
	cancel_delayed_work_sync(&hub->poll_work);
	bcm4773_free_irqs(hub);
	mutex_lock(&hub->lsm6dso.lock);
	hub->lsm6dso.active = false;
	hub->lsm6dso.buffer_enabled = false;
	mutex_unlock(&hub->lsm6dso.lock);
	bcm4773_hub_shutdown(hub);
	mutex_unlock(&hub->command_lock);
	mutex_unlock(&hub->lsm6dso.config_lock);
}

static int bcm4773_suspend(struct device *dev)
{
	struct bcm4773_hub *hub = dev_get_drvdata(dev);

	if (!hub->booted)
		return 0;
	hub->ready = false;
	bcm4773_ssp_command(hub, BCM4773_SSP_AP_STATUS_SUSPEND, 0);
	hub->suspended = true;
	cancel_work_sync(&hub->irq_work);
	cancel_delayed_work_sync(&hub->poll_work);
	cancel_delayed_work_sync(&hub->reset_work);
	if (hub->host_irq_requested)
		disable_irq(hub->host_irq);
	if (hub->hub_irq_requested)
		disable_irq(hub->hub_irq);
	gpiod_set_value_cansleep(hub->ap_sleep, 0);
	gpiod_set_value_cansleep(hub->mcu_req, 0);
	return 0;
}

static int bcm4773_resume(struct device *dev)
{
	struct bcm4773_hub *hub = dev_get_drvdata(dev);

	if (!hub->booted)
		return 0;
	gpiod_set_value_cansleep(hub->ap_sleep, 1);
	gpiod_set_value_cansleep(hub->mcu_req, 1);
	usleep_range(10000, 12000);
	hub->suspended = false;
	if (hub->host_irq_requested)
		enable_irq(hub->host_irq);
	if (hub->hub_irq_requested)
		enable_irq(hub->hub_irq);
	hub->ready = false;
	bcm4773_ssp_command(hub, BCM4773_SSP_AP_STATUS_RESUME, 0);
	hub->ready = true;
	if (hub->lsm6dso.buffer_enabled && hub->lsm6dso.enabled &&
	    hub->lsm6dso.active)
		schedule_delayed_work(&hub->poll_work,
				      msecs_to_jiffies(hub->lsm6dso.period_ms));
	return 0;
}

static DEFINE_SIMPLE_DEV_PM_OPS(bcm4773_pm_ops, bcm4773_suspend,
				bcm4773_resume);

static const struct of_device_id bcm4773_of_match[] = {
	{ .compatible = "broadcom,bcm4773-sensorhub" },
	{ }
};
MODULE_DEVICE_TABLE(of, bcm4773_of_match);

static struct spi_driver bcm4773_driver = {
	.probe = bcm4773_probe,
	.remove = bcm4773_remove,
	.driver = {
		.name = "bcm4773-sensorhub",
		.of_match_table = bcm4773_of_match,
		.pm = pm_sleep_ptr(&bcm4773_pm_ops),
	},
};
module_spi_driver(bcm4773_driver);

MODULE_DESCRIPTION("Broadcom BCM4773 sensor hub driver");
MODULE_LICENSE("GPL");
