// SPDX-License-Identifier: GPL-2.0-only
#ifndef BCM4773_SENSORHUB_H
#define BCM4773_SENSORHUB_H

#include <linux/firmware.h>
#include <linux/gpio/consumer.h>
#include <linux/iio/iio.h>
#include <linux/mutex.h>
#include <linux/regulator/consumer.h>
#include <linux/spi/spi.h>
#include <linux/types.h>
#include <linux/workqueue.h>

#define BCM4773_FIRMWARE_NAME		"bcm_sensorhub_a1.bin"
#define BCM4773_PATCH_ADDRESS		0x00800161
#define BCM4773_ROM_CHIP_ID		0x55
#define BCM4773_PATCH_RECORD_TYPE	0xf1
#define BCM4773_FIRMWARE_MAX_DATA	912

#define BCM4773_SSI_FRAME_SIZE		8192
#define BCM4773_SSI_CTRL_WRITE		0x58
#define BCM4773_SSI_CTRL_READ		0x70
#define BCM4773_SSI_TX_CTRL_LEN		5
#define BCM4773_SSI_RX_CTRL_LEN		3
#define BCM4773_SSI_MAX_TX_PAYLOAD	(BCM4773_SSI_FRAME_SIZE - BCM4773_SSI_TX_CTRL_LEN)
#define BCM4773_SSI_MAX_RX_PAYLOAD	(BCM4773_SSI_FRAME_SIZE - BCM4773_SSI_RX_CTRL_LEN)
#define BCM4773_SSI_MIN_FRAME		254
#define BCM4773_SSI_TX_RETRIES		400

#define BCM4773_TP_ESC			0xb0
#define BCM4773_TP_SOP			0x00
#define BCM4773_TP_EOP			0x01
#define BCM4773_TP_ESC_ESC		0x03
#define BCM4773_TP_ESC_XON		0x04
#define BCM4773_TP_ESC_XOFF		0x05
#define BCM4773_TP_XON			0x11
#define BCM4773_TP_XOFF			0x13

#define BCM4773_TP_FLAG_PACKET_ACK	BIT(0)
#define BCM4773_TP_FLAG_RELIABLE	BIT(1)
#define BCM4773_TP_FLAG_RELIABLE_ACK	BIT(2)
#define BCM4773_TP_FLAG_RELIABLE_NACK	BIT(3)
#define BCM4773_TP_FLAG_MSG_LOST	BIT(4)
#define BCM4773_TP_FLAG_MSG_GARBAGE	BIT(5)
#define BCM4773_TP_FLAG_LEN_HI		BIT(6)
#define BCM4773_TP_FLAG_FLAGS_HI	BIT(7)
#define BCM4773_TP_FLAG_INTERNAL	BIT(8)
#define BCM4773_TP_FLAG_IGNORE_SEQID	BIT(9)
#define BCM4773_TP_TYPE_SYNC		(BCM4773_TP_FLAG_INTERNAL | \
					 BCM4773_TP_FLAG_IGNORE_SEQID)

#define BCM4773_MAX_PACKET_PAYLOAD	2048
#define BCM4773_MAX_FIELDS		16
#define BCM4773_TX_FRAME_SIZE		(2 * (BCM4773_MAX_PACKET_PAYLOAD + 64) + 4)
#define BCM4773_RX_FRAME_SIZE		(BCM4773_MAX_PACKET_PAYLOAD + 64)
#define BCM4773_RX_BUFFER_SIZE		65536
#define BCM4773_SSP_STREAM_SIZE		16384

#define BCM4773_SYNC_RETRIES		6
#define BCM4773_SYNC_TIMEOUT_MS		300
#define BCM4773_RPC_TIMEOUT_MS		1000
#define BCM4773_RPC_RETRIES		5
#define BCM4773_SSP_TIMEOUT_MS		1000

#define BCM4773_RPC_GET_VERSION		0x00
#define BCM4773_RPC_MEM_WRITE		0x05
#define BCM4773_RPC_SSP_REQUEST		0x20
#define BCM4773_RPC_SSP_RESPONSE	0x21
#define BCM4773_RPC_SERVICE_START	0x37
#define BCM4773_RPC_EXT			0x80

#define BCM4773_SSP_HEADER_SIZE		9
#define BCM4773_SSP_OP_READ		0
#define BCM4773_SSP_OP_WRITE		1
#define BCM4773_SSP_WHOAMI		0x0f
#define BCM4773_SSP_FIRMWARE_REV	0xf0
#define BCM4773_SSP_SENSOR_SCANNING	0xf4
#define BCM4773_SSP_AP_INFORMATION	0xb6
#define BCM4773_SSP_SENSOR_FORMATION	0xf1
#define BCM4773_SSP_GLASS_TYPE		0xec
#define BCM4773_SSP_GET_ACCEL_RANGE	0xe1
#define BCM4773_SSP_INST_SENSOR_ADD	0xa1
#define BCM4773_SSP_INST_SENSOR_REMOVE	0xa2
#define BCM4773_SSP_INST_CHANGE_DELAY	0xa4
#define BCM4773_SSP_AP_STATUS_SHUTDOWN	0xd0
#define BCM4773_SSP_AP_STATUS_RESUME	0xd3
#define BCM4773_SSP_AP_STATUS_SUSPEND	0xd4

#define BCM4773_SSP_FRAME_RESP		0
#define BCM4773_SSP_FRAME_REQ		1
#define BCM4773_SSP_FRAME_DATA		2

#define BCM4773_RECORD_LOG		0x03
#define BCM4773_RECORD_BYPASS_DATA	0x37
#define BCM4773_RECORD_VDIS_DATA	0x38
#define BCM4773_RECORD_TIMESTAMP_OFFSET	0xa8
#define BCM4773_RECORD_TIME_SYNC	0x06
#define BCM4773_RECORD_SENSOR_INIT_DONE	0x0a
#define BCM4773_RECORD_RESET		0x07

#define BCM4773_SENSOR_ACCELEROMETER	0
#define BCM4773_SENSOR_GYROSCOPE	1
#define BCM4773_SENSOR_MAX		51
#define BCM4773_DEFAULT_ACCEL_PERIOD_MS	200
#define BCM4773_DEFAULT_ACCEL_LATENCY_MS 0
#define BCM4773_SPI_MAX_SPEED_HZ	12000000

#define BCM4773_SSP_FRAME_QUEUE		16
#define BCM4773_RX_ACK_QUEUE		32
#define BCM4773_SSP_FRAME_MAX_BODY	1024
#define BCM4773_TIMESTAMP_RING_SIZE	1000

struct bcm4773_ssp_frame {
	u8 type;
	u16 options;
	u16 length;
	u8 body[BCM4773_SSP_FRAME_MAX_BODY];
};

struct bcm4773_hub;

struct bcm4773_lsm6dso {
	struct bcm4773_hub *hub;
	struct iio_dev *indio_dev;
	struct iio_mount_matrix mount_matrix;
	struct mutex lock;
	struct mutex config_lock;
	s16 axes[3];
	u32 period_ms;
	u32 latency_ms;
	bool present;
	bool enabled;
	bool active;
	bool buffer_enabled;
};

struct bcm4773_hub {
	struct spi_device *spi;
	struct device *dev;
	struct gpio_desc *power;
	struct gpio_desc *mcu_req;
	struct gpio_desc *mcu_resp;
	struct gpio_desc *ap_sleep;
	struct regulator *vdd;
	int host_irq;
	int hub_irq;
	bool host_irq_requested;
	bool hub_irq_requested;

	struct mutex command_lock;
	struct mutex tx_lock;
	struct mutex spi_lock;
	struct mutex pump_lock;
	struct mutex rx_lock;

	struct work_struct irq_work;
	struct delayed_work poll_work;
	struct delayed_work reset_work;
	bool stopping;
	bool suspended;
	bool booted;
	bool ready;
	unsigned int reset_count;

	u8 *ssi_tx;
	u8 *ssi_rx;
	u8 *tx_payload;
	u8 *tx_wrap;
	u8 *tx_frame;
	u8 *rx_frame;
	u8 *rx_chunk;
	u8 *rx_stream;
	size_t rx_stream_length;
	u8 *ssp_stream;
	size_t ssp_stream_length;

	u8 sequence;
	u8 rpc_sequence;
	bool rpc_ack_pending_valid;
	bool rpc_ack_done;
	bool rpc_ack_retry;
	u8 rpc_ack_id;
	u32 simple_ack_count;
	bool sync_active;
	bool sync_done;
	u8 sync_expected;
	u8 sync_sequence;
	u8 sync_rpc_sequence;
	u8 rx_reliable_id;
	u8 rx_reliable_crc;
	u16 rx_reliable_length;
	bool rx_reliable_valid;
	bool version_active;
	bool rom_version_valid;
	u32 rom_version;

	struct bcm4773_ssp_frame frames[BCM4773_SSP_FRAME_QUEUE];
	unsigned int frame_count;

	u64 sensor_mask;
	u32 firmware_revision;
	u8 chip_id;
	u32 ap_type;
	u32 ap_rev;
	u32 accel_position;
	u32 mag_position;
	u32 glass_type;
	u32 accel_range_g;

	s64 timestamp_offset;
	bool timestamp_offset_valid;
	u64 ts_index_buffer[BCM4773_TIMESTAMP_RING_SIZE];
	u8 ts_index_cnt[BCM4773_TIMESTAMP_RING_SIZE];
	u32 ts_stacked_cnt;
	u32 gyro_period_ms;

	struct bcm4773_lsm6dso lsm6dso;
};

int bcm4773_hub_pump(struct bcm4773_hub *hub);
void bcm4773_hub_timestamp_tick(struct bcm4773_hub *hub);
/* command_lock must be held by the caller. */
int bcm4773_hub_boot(struct bcm4773_hub *hub, const u8 *firmware,
		     size_t firmware_length);
void bcm4773_hub_shutdown(struct bcm4773_hub *hub);
int bcm4773_hub_init_sensors(struct bcm4773_hub *hub);

/* The _locked SSP variants require command_lock to be held. */
ssize_t bcm4773_ssp_read(struct bcm4773_hub *hub, u8 cmd, u16 length,
			 u8 *resp, size_t resp_len);
ssize_t bcm4773_ssp_read_locked(struct bcm4773_hub *hub, u8 cmd, u16 length,
				u8 *resp, size_t resp_len);
int bcm4773_ssp_write(struct bcm4773_hub *hub, u8 cmd,
		      const u8 *payload, size_t payload_length);
int bcm4773_ssp_write_locked(struct bcm4773_hub *hub, u8 cmd,
			     const u8 *payload, size_t payload_length);
int bcm4773_ssp_command(struct bcm4773_hub *hub, u8 cmd, u32 arg);
int bcm4773_ssp_command_locked(struct bcm4773_hub *hub, u8 cmd, u32 arg);

int bcm4773_lsm6dso_register(struct bcm4773_hub *hub);
/* config_lock and command_lock must be held by the caller. */
int bcm4773_lsm6dso_restore(struct bcm4773_lsm6dso *sensor);
void bcm4773_lsm6dso_sample(struct bcm4773_lsm6dso *sensor, const u8 *data,
			    size_t length, u64 timestamp);

#endif
