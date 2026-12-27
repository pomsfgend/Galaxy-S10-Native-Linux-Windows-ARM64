// SPDX-License-Identifier: GPL-2.0-only
#include <linux/iio/buffer.h>
#include <linux/iio/kfifo_buf.h>
#include <linux/iio/iio.h>
#include <linux/kernel.h>
#include <linux/ktime.h>
#include <linux/module.h>
#include <linux/unaligned.h>

#include "bcm4773_sensorhub.h"

#define BCM4773_LSM6DSO_MIN_PERIOD_MS	1
#define BCM4773_LSM6DSO_MAX_PERIOD_MS	10000

static struct bcm4773_lsm6dso *bcm4773_lsm6dso_from_iio(const struct iio_dev *indio_dev)
{
	struct bcm4773_hub *hub = dev_get_drvdata(indio_dev->dev.parent);

	return &hub->lsm6dso;
}

static const struct iio_mount_matrix *
bcm4773_lsm6dso_get_mount_matrix(const struct iio_dev *indio_dev,
				 const struct iio_chan_spec *chan)
{
	struct bcm4773_lsm6dso *sensor = bcm4773_lsm6dso_from_iio(indio_dev);

	return &sensor->mount_matrix;
}

static const struct iio_chan_spec_ext_info bcm4773_lsm6dso_ext_info[] = {
	IIO_MOUNT_MATRIX(IIO_SHARED_BY_TYPE, bcm4773_lsm6dso_get_mount_matrix),
	{ }
};

#define BCM4773_LSM6DSO_CHANNEL(_axis, _index) {				\
	.type = IIO_ACCEL,						\
	.modified = 1,							\
	.channel2 = IIO_MOD_##_axis,					\
	.info_mask_separate = BIT(IIO_CHAN_INFO_RAW),			\
	.info_mask_shared_by_type = BIT(IIO_CHAN_INFO_SCALE) |		\
				    BIT(IIO_CHAN_INFO_SAMP_FREQ),	\
	.scan_index = _index,						\
	.scan_type = {							\
		.sign = 's',						\
		.realbits = 16,						\
		.storagebits = 16,					\
		.endianness = IIO_LE,					\
	},								\
	.ext_info = bcm4773_lsm6dso_ext_info,				\
}

static const struct iio_chan_spec bcm4773_lsm6dso_channels[] = {
	BCM4773_LSM6DSO_CHANNEL(X, 0),
	BCM4773_LSM6DSO_CHANNEL(Y, 1),
	BCM4773_LSM6DSO_CHANNEL(Z, 2),
	IIO_CHAN_SOFT_TIMESTAMP(3),
};

static const unsigned long bcm4773_lsm6dso_scan_masks[] = { 0x07, 0 };

static int bcm4773_lsm6dso_read_raw(struct iio_dev *indio_dev,
				    const struct iio_chan_spec *chan,
				    int *val, int *val2, long mask)
{
	struct bcm4773_lsm6dso *sensor = bcm4773_lsm6dso_from_iio(indio_dev);
	u32 period;

	switch (mask) {
	case IIO_CHAN_INFO_RAW:
		if (!sensor->present || chan->scan_index < 0 ||
		    chan->scan_index > 2)
			return -ENODEV;
		mutex_lock(&sensor->lock);
		*val = sensor->axes[chan->scan_index];
		mutex_unlock(&sensor->lock);
		return IIO_VAL_INT;
	case IIO_CHAN_INFO_SCALE:
		*val = 0;
		*val2 = DIV_ROUND_CLOSEST_ULL(9806650ULL *
					       sensor->hub->accel_range_g, 32768);
		return IIO_VAL_INT_PLUS_MICRO;
	case IIO_CHAN_INFO_SAMP_FREQ: {
		u64 frequency;

		mutex_lock(&sensor->lock);
		period = sensor->period_ms;
		mutex_unlock(&sensor->lock);
		if (!period)
			return -EINVAL;
		frequency = 1000000000ULL / period;
		*val = frequency / 1000000;
		*val2 = frequency % 1000000;
		return IIO_VAL_INT_PLUS_MICRO;
	}
	default:
		return -EINVAL;
	}
}

static int bcm4773_lsm6dso_send_config(struct bcm4773_lsm6dso *sensor, u8 cmd,
				       bool remove)
{
	u8 payload[10] = { BCM4773_SENSOR_ACCELEROMETER };
	u32 period, latency;
	size_t length;

	mutex_lock(&sensor->lock);
	period = sensor->period_ms;
	latency = sensor->latency_ms;
	mutex_unlock(&sensor->lock);
	put_unaligned_le32(period, payload + 1);
	if (remove) {
		length = 5;
	} else {
		put_unaligned_le32(latency, payload + 5);
		payload[9] = 0;
		length = sizeof(payload);
	}
	return bcm4773_ssp_write_locked(sensor->hub, cmd, payload, length);
}

static int bcm4773_lsm6dso_enable(struct bcm4773_lsm6dso *sensor, bool enable)
{
	struct bcm4773_hub *hub = sensor->hub;
	bool active;
	u8 cmd;
	int ret = 0;

	mutex_lock(&sensor->config_lock);
	mutex_lock(&sensor->hub->command_lock);
	mutex_lock(&sensor->lock);
	active = sensor->active;
	if (enable == sensor->enabled && enable == active)
		goto out_unlock;
	if (hub->stopping || hub->suspended) {
		if (enable) {
			ret = -ENODEV;
		} else {
			sensor->enabled = false;
			sensor->active = false;
		}
		goto out_unlock;
	}
	if (!enable && !active) {
		sensor->enabled = false;
		goto out_unlock;
	}
	mutex_unlock(&sensor->lock);

	if (enable)
		cmd = active ? BCM4773_SSP_INST_CHANGE_DELAY :
			       BCM4773_SSP_INST_SENSOR_ADD;
	else
		cmd = BCM4773_SSP_INST_SENSOR_REMOVE;
	ret = bcm4773_lsm6dso_send_config(sensor, cmd, !enable);

	mutex_lock(&sensor->lock);
	if (!ret) {
		sensor->active = enable;
		sensor->enabled = enable;
	}
out_unlock:
	mutex_unlock(&sensor->lock);
	mutex_unlock(&sensor->hub->command_lock);
	mutex_unlock(&sensor->config_lock);
	return ret;
}

static int bcm4773_lsm6dso_set_period(struct bcm4773_lsm6dso *sensor,
				      u32 period_ms, u32 latency_ms)
{
	u32 old_period, old_latency;
	bool active;
	int ret = 0;

	mutex_lock(&sensor->config_lock);
	mutex_lock(&sensor->hub->command_lock);
	mutex_lock(&sensor->lock);
	old_period = sensor->period_ms;
	old_latency = sensor->latency_ms;
	active = sensor->active;
	sensor->period_ms = period_ms;
	sensor->latency_ms = latency_ms;
	mutex_unlock(&sensor->lock);
	if (active) {
		ret = bcm4773_lsm6dso_send_config(sensor,
						  BCM4773_SSP_INST_CHANGE_DELAY,
						  false);
		if (ret) {
			mutex_lock(&sensor->lock);
			sensor->period_ms = old_period;
			sensor->latency_ms = old_latency;
			mutex_unlock(&sensor->lock);
		}
	}
	mutex_unlock(&sensor->hub->command_lock);
	mutex_unlock(&sensor->config_lock);
	return ret;
}

int bcm4773_lsm6dso_restore(struct bcm4773_lsm6dso *sensor)
{
	bool restore;
	int ret = 0;

	mutex_lock(&sensor->lock);
	restore = sensor->enabled;
	sensor->active = false;
	mutex_unlock(&sensor->lock);
	if (restore) {
		ret = bcm4773_lsm6dso_send_config(sensor,
						  BCM4773_SSP_INST_SENSOR_ADD,
						  false);
		if (!ret) {
			mutex_lock(&sensor->lock);
			sensor->active = true;
			mutex_unlock(&sensor->lock);
		}
	}
	return ret;
}

static int bcm4773_lsm6dso_write_raw(struct iio_dev *indio_dev,
				     const struct iio_chan_spec *chan,
				     int val, int val2, long mask)
{
	struct bcm4773_lsm6dso *sensor = bcm4773_lsm6dso_from_iio(indio_dev);
	u64 frequency;
	u32 period;

	if (mask != IIO_CHAN_INFO_SAMP_FREQ || val < 0 || val2 < 0)
		return -EINVAL;
	frequency = (u64)val * 1000000 + val2;
	if (!frequency)
		return -EINVAL;
	period = DIV_ROUND_CLOSEST_ULL(1000000000ULL, frequency);
	period = clamp_t(u32, period, BCM4773_LSM6DSO_MIN_PERIOD_MS,
			 BCM4773_LSM6DSO_MAX_PERIOD_MS);
	return bcm4773_lsm6dso_set_period(sensor, period,
					  sensor->latency_ms);
}

static const struct iio_info bcm4773_lsm6dso_info = {
	.read_raw = bcm4773_lsm6dso_read_raw,
	.write_raw = bcm4773_lsm6dso_write_raw,
};

static int bcm4773_lsm6dso_buffer_postenable(struct iio_dev *indio_dev)
{
	struct bcm4773_lsm6dso *sensor = bcm4773_lsm6dso_from_iio(indio_dev);
	u32 period;
	bool active;
	int ret;

	mutex_lock(&sensor->lock);
	sensor->buffer_enabled = true;
	mutex_unlock(&sensor->lock);
	ret = bcm4773_lsm6dso_enable(sensor, true);
	if (ret) {
		mutex_lock(&sensor->lock);
		sensor->buffer_enabled = false;
		mutex_unlock(&sensor->lock);
		return ret;
	}
	mutex_lock(&sensor->lock);
	period = sensor->period_ms;
	active = sensor->active && sensor->enabled;
	mutex_unlock(&sensor->lock);
	if (active && sensor->hub->ready)
		schedule_delayed_work(&sensor->hub->poll_work,
				      msecs_to_jiffies(period));
	return 0;
}

static int bcm4773_lsm6dso_buffer_predisable(struct iio_dev *indio_dev)
{
	struct bcm4773_lsm6dso *sensor = bcm4773_lsm6dso_from_iio(indio_dev);

	mutex_lock(&sensor->lock);
	sensor->buffer_enabled = false;
	mutex_unlock(&sensor->lock);
	cancel_delayed_work_sync(&sensor->hub->poll_work);
	return 0;
}

static int bcm4773_lsm6dso_buffer_postdisable(struct iio_dev *indio_dev)
{
	struct bcm4773_lsm6dso *sensor = bcm4773_lsm6dso_from_iio(indio_dev);

	return bcm4773_lsm6dso_enable(sensor, false);
}

static const struct iio_buffer_setup_ops bcm4773_lsm6dso_buffer_ops = {
	.postenable = bcm4773_lsm6dso_buffer_postenable,
	.predisable = bcm4773_lsm6dso_buffer_predisable,
	.postdisable = bcm4773_lsm6dso_buffer_postdisable,
};

void bcm4773_lsm6dso_sample(struct bcm4773_lsm6dso *sensor, const u8 *data,
			    size_t length, u64 timestamp)
{
	IIO_DECLARE_BUFFER_WITH_TS(s16, channels, 3) = { };
	struct iio_dev *indio_dev;
	struct bcm4773_hub *hub = sensor->hub;
	s64 ts;
	int i;

	if (length < 6)
		return;
	for (i = 0; i < 3; i++)
		channels[i] = (s16)get_unaligned_le16(data + i * 2);

	mutex_lock(&sensor->lock);
	for (i = 0; i < 3; i++)
		sensor->axes[i] = channels[i];
	indio_dev = sensor->indio_dev;
	if (!indio_dev || !sensor->buffer_enabled || !sensor->enabled ||
	    !sensor->active || !hub->ready || hub->stopping || hub->suspended) {
		mutex_unlock(&sensor->lock);
		return;
	}

	if (hub->timestamp_offset_valid)
		ts = (s64)timestamp + hub->timestamp_offset;
	else
		ts = ktime_get_boottime_ns();
	if (ts <= 0)
		ts = ktime_get_boottime_ns();
	iio_push_to_buffers_with_ts(indio_dev, channels, sizeof(channels), ts);
	mutex_unlock(&sensor->lock);
}

int bcm4773_lsm6dso_register(struct bcm4773_hub *hub)
{
	struct bcm4773_lsm6dso *sensor = &hub->lsm6dso;
	struct iio_dev *indio_dev;
	int ret;

	indio_dev = devm_iio_device_alloc(&hub->spi->dev, 0);
	if (!indio_dev)
		return -ENOMEM;
	ret = iio_read_mount_matrix(&hub->spi->dev, &sensor->mount_matrix);
	if (ret)
		return ret;
	indio_dev->name = "bcm4773-lsm6dso";
	indio_dev->info = &bcm4773_lsm6dso_info;
	indio_dev->channels = bcm4773_lsm6dso_channels;
	indio_dev->num_channels = ARRAY_SIZE(bcm4773_lsm6dso_channels);
	indio_dev->available_scan_masks = bcm4773_lsm6dso_scan_masks;
	indio_dev->modes = INDIO_BUFFER_SOFTWARE;
	sensor->indio_dev = indio_dev;

	ret = devm_iio_kfifo_buffer_setup(&hub->spi->dev, indio_dev,
					  &bcm4773_lsm6dso_buffer_ops);
	if (ret)
		goto error;
	ret = devm_iio_device_register(&hub->spi->dev, indio_dev);
	if (ret)
		goto error;
	sensor->present = true;
	return 0;
error:
	sensor->indio_dev = NULL;
	return ret;
}
