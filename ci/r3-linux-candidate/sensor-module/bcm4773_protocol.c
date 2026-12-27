// SPDX-License-Identifier: GPL-2.0-only
#include <linux/delay.h>
#include <linux/jiffies.h>
#include <linux/kernel.h>
#include <linux/ktime.h>
#include <linux/slab.h>
#include <linux/unaligned.h>

#include "bcm4773_sensorhub.h"

#define BCM4773_DBG(hub, fmt, ...) \
	dev_dbg((hub)->dev, "bcm4773: " fmt, ##__VA_ARGS__)
#define BCM4773_ERR(hub, fmt, ...) \
	dev_err((hub)->dev, "bcm4773: " fmt, ##__VA_ARGS__)

static u8 bcm4773_crc8_update(u8 crc, const u8 *data, size_t len)
{
	while (len--) {
		int bit;

		crc ^= *data++;
		for (bit = 0; bit < 8; bit++)
			crc = (crc & 0x80) ? (u8)((crc << 1) ^ 0x4d) :
					     (u8)(crc << 1);
	}
	return crc;
}

static u8 bcm4773_crc8_swap(u8 crc)
{
	return ((crc >> 4) & 0x0f) | ((crc << 4) & 0xf0);
}

static int bcm4773_spi_xfer(struct bcm4773_hub *hub, u8 *tx, u8 *rx,
			    size_t len)
{
	struct spi_transfer xfer = {
		.tx_buf = tx,
		.rx_buf = rx,
		.len = len,
	};
	struct spi_message msg;

	spi_message_init(&msg);
	spi_message_add_tail(&xfer, &msg);
	return spi_sync(hub->spi, &msg);
}

static int bcm4773_rx_append(struct bcm4773_hub *hub, const u8 *data,
			     size_t len)
{
	int ret = 0;

	if (!len)
		return 0;

	mutex_lock(&hub->rx_lock);
	if (hub->rx_stream_length + len > BCM4773_RX_BUFFER_SIZE) {
		hub->rx_stream_length = 0;
		ret = -ENOSPC;
	} else {
		memcpy(hub->rx_stream + hub->rx_stream_length, data, len);
		hub->rx_stream_length += len;
	}
	mutex_unlock(&hub->rx_lock);

	if (ret)
		BCM4773_ERR(hub, "RX stream overflow\n");
	return ret;
}

static int bcm4773_ssi_read_one(struct bcm4773_hub *hub, u8 *buf, size_t max);

static int bcm4773_ssi_write_all(struct bcm4773_hub *hub, const u8 *data,
				 size_t len)
{
	u8 *tx = hub->ssi_tx;
	u8 *rx = hub->ssi_rx;
	size_t off = 0;
	size_t remaining = len;
	int retries = 0;
	int ret = 0;

	if (len > BCM4773_SSI_MAX_TX_PAYLOAD)
		return -E2BIG;

	mutex_lock(&hub->spi_lock);
	while (remaining) {
		size_t transfer_len = remaining;
		size_t consume;
		u16 written;
		u16 rx_len;

		memset(tx, 0, transfer_len + BCM4773_SSI_TX_CTRL_LEN);
		tx[0] = BCM4773_SSI_CTRL_WRITE;
		put_unaligned_le16(remaining, tx + 1);
		memcpy(tx + 3, data + off, remaining);
		put_unaligned_le16(0, tx + 3 + transfer_len);

		ret = bcm4773_spi_xfer(hub, tx, rx,
				       transfer_len + BCM4773_SSI_TX_CTRL_LEN);
		if (ret)
			break;

		rx_len = get_unaligned_le16(rx + 1);
		if (rx_len > BCM4773_SSI_MAX_RX_PAYLOAD) {
			ret = -EPROTO;
			break;
		}
		consume = min_t(size_t, rx_len, transfer_len);
		if (consume) {
			ret = bcm4773_rx_append(hub, rx + 3, consume);
			if (ret)
				break;
		}

		written = get_unaligned_le16(rx + 3 + remaining);
		if (written > remaining) {
			ret = -EPROTO;
			break;
		}
		off += written;
		remaining -= written;
		if (!written) {
			if (++retries > BCM4773_SSI_TX_RETRIES) {
				ret = -ETIMEDOUT;
				break;
			}
			usleep_range(3000, 5000);
		} else {
			retries = 0;
		}

		if (rx_len > transfer_len) {
			int drain;

			for (drain = 0; drain < 64; drain++) {
				int n = bcm4773_ssi_read_one(hub, hub->rx_chunk,
							     BCM4773_SSI_MAX_RX_PAYLOAD);

				if (n < 0) {
					ret = n;
					break;
				}
				if (!n)
					break;
				ret = bcm4773_rx_append(hub, hub->rx_chunk, n);
				if (ret)
					break;
			}
			if (ret)
				break;
		}
	}
	mutex_unlock(&hub->spi_lock);

	if (ret)
		BCM4773_ERR(hub, "SSI write failed: %d\n", ret);
	return ret;
}

static int bcm4773_ssi_read_one(struct bcm4773_hub *hub, u8 *buf, size_t max)
{
	u8 *tx = hub->ssi_tx;
	u8 *rx = hub->ssi_rx;
	u16 reported, len;
	size_t read_len;
	int ret;

	tx[0] = BCM4773_SSI_CTRL_READ;
	tx[1] = 0;
	tx[2] = 0;
	ret = bcm4773_spi_xfer(hub, tx, rx, BCM4773_SSI_RX_CTRL_LEN);
	if (ret)
		return ret;

	reported = get_unaligned_le16(rx + 1);
	if (reported > BCM4773_SSI_MAX_RX_PAYLOAD)
		return -EPROTO;
	if (!reported && max < BCM4773_SSI_MIN_FRAME)
		return 0;
	read_len = reported ? reported : BCM4773_SSI_MIN_FRAME;

	tx[0] = BCM4773_SSI_CTRL_READ;
	tx[1] = 0;
	tx[2] = 0;
	memset(tx + 3, 0, read_len);
	ret = bcm4773_spi_xfer(hub, tx, rx, read_len + BCM4773_SSI_RX_CTRL_LEN);
	if (ret)
		return ret;

	len = get_unaligned_le16(rx + 1);
	len = min_t(u16, len, read_len);
	if (len > max)
		len = max;
	if (len)
		memcpy(buf, rx + 3, len);
	return len;
}

static int bcm4773_ssi_read(struct bcm4773_hub *hub, u8 *buf, size_t max)
{
	int ret;

	mutex_lock(&hub->spi_lock);
	ret = bcm4773_ssi_read_one(hub, buf, max);
	mutex_unlock(&hub->spi_lock);
	return ret;
}

static size_t bcm4773_stuff(u8 *dst, u8 byte)
{
	switch (byte) {
	case BCM4773_TP_ESC:
		dst[0] = BCM4773_TP_ESC;
		dst[1] = BCM4773_TP_ESC_ESC;
		return 2;
	case BCM4773_TP_XON:
		dst[0] = BCM4773_TP_ESC;
		dst[1] = BCM4773_TP_ESC_XON;
		return 2;
	case BCM4773_TP_XOFF:
		dst[0] = BCM4773_TP_ESC;
		dst[1] = BCM4773_TP_ESC_XOFF;
		return 2;
	default:
		dst[0] = byte;
		return 1;
	}
}

static int bcm4773_transport_send_fields_locked(struct bcm4773_hub *hub,
						u16 flags, const u8 *fields,
						size_t fields_len,
						const u8 *payload, size_t len)
{
	u8 out_fields[BCM4773_MAX_FIELDS];
	u8 hdr[2];
	u8 crc = 0;
	u8 *frame = hub->tx_frame;
	size_t in_pos = 0, out_pos = 0, off = 0, i;
	int bit, ret;

	if (len > BCM4773_MAX_PACKET_PAYLOAD || fields_len > BCM4773_MAX_FIELDS)
		return -E2BIG;
	if (len >> 8)
		flags |= BCM4773_TP_FLAG_LEN_HI;
	if (flags >= 0x100)
		flags |= BCM4773_TP_FLAG_FLAGS_HI;

	for (bit = 0; bit < 16; bit++) {
		if (!(flags & BIT(bit)))
			continue;
		if (bit == 6) {
			out_fields[out_pos++] = len >> 8;
		} else if (bit == 7) {
			out_fields[out_pos++] = flags >> 8;
		} else {
			if (in_pos >= fields_len || out_pos >= BCM4773_MAX_FIELDS)
				return -EINVAL;
			out_fields[out_pos++] = fields[in_pos++];
		}
	}
	if (in_pos != fields_len || out_pos > BCM4773_MAX_FIELDS)
		return -EINVAL;

	hdr[0] = len & 0xff;
	hdr[1] = flags & 0xff;
	crc = bcm4773_crc8_update(crc, hdr, sizeof(hdr));
	crc = bcm4773_crc8_update(crc, out_fields, out_pos);
	if (len)
		crc = bcm4773_crc8_update(crc, payload, len);
	crc = bcm4773_crc8_swap(crc);

	frame[off++] = BCM4773_TP_ESC;
	frame[off++] = BCM4773_TP_SOP;
	off += bcm4773_stuff(frame + off, hub->sequence);
	off += bcm4773_stuff(frame + off, hdr[0]);
	off += bcm4773_stuff(frame + off, hdr[1]);
	for (i = 0; i < out_pos; i++)
		off += bcm4773_stuff(frame + off, out_fields[i]);
	for (i = 0; i < len; i++)
		off += bcm4773_stuff(frame + off, payload[i]);
	off += bcm4773_stuff(frame + off, crc);
	frame[off++] = BCM4773_TP_ESC;
	frame[off++] = BCM4773_TP_EOP;

	ret = bcm4773_ssi_write_all(hub, frame, off);
	if (!ret)
		hub->sequence = (hub->sequence + 1) & 0xff;
	return ret;
}

static int bcm4773_transport_send_fields(struct bcm4773_hub *hub, u16 flags,
					 const u8 *fields, size_t fields_len,
					 const u8 *payload, size_t len)
{
	int ret;

	mutex_lock(&hub->tx_lock);
	ret = bcm4773_transport_send_fields_locked(hub, flags, fields,
						   fields_len, payload, len);
	mutex_unlock(&hub->tx_lock);
	return ret;
}

static int bcm4773_transport_send(struct bcm4773_hub *hub, u16 flags,
				  const u8 *payload, size_t len, u8 reliable_id)
{
	u8 fields[BCM4773_MAX_FIELDS] = { };
	size_t fields_len = 0;
	int bit;

	for (bit = 0; bit < 16; bit++) {
		if (bit == 6 || bit == 7 || !(flags & BIT(bit)))
			continue;
		fields[fields_len++] = bit == 1 ? reliable_id : 0;
	}
	return bcm4773_transport_send_fields(hub, flags, fields, fields_len,
					     payload, len);
}

static int bcm4773_transport_send_ack(struct bcm4773_hub *hub, u8 seq,
				      u8 reliable_id)
{
	u8 fields[2] = { seq, reliable_id };

	return bcm4773_transport_send_fields(hub,
			BCM4773_TP_FLAG_PACKET_ACK |
			BCM4773_TP_FLAG_RELIABLE_ACK,
			fields, sizeof(fields), NULL, 0);
}

static int bcm4773_rpc_call_locked(struct bcm4773_hub *hub, u16 id,
				   const u8 *body, size_t len, bool reliable,
				   unsigned int timeout_ms)
{
	u8 *payload = hub->tx_payload;
	size_t off = 0, total;
	u8 rid;
	int attempt, ret = 0;

	mutex_lock(&hub->tx_lock);
	rid = hub->rpc_sequence;
	mutex_unlock(&hub->tx_lock);
	if (len > BCM4773_MAX_PACKET_PAYLOAD - 4)
		return -E2BIG;
	if (id < BCM4773_RPC_EXT) {
		payload[off++] = id;
	} else {
		payload[off++] = (id >> 8) | BCM4773_RPC_EXT;
		payload[off++] = id & 0xff;
	}
	if (len < BCM4773_RPC_EXT) {
		payload[off++] = len;
	} else {
		payload[off++] = (len >> 8) | BCM4773_RPC_EXT;
		payload[off++] = len & 0xff;
	}
	if (len)
		memcpy(payload + off, body, len);
	total = off + len;

	if (!reliable)
		return bcm4773_transport_send(hub, 0, payload, total, 0);

	for (attempt = 0; attempt < BCM4773_RPC_RETRIES; attempt++) {
		unsigned long deadline;
		bool done = false;
		bool retry = false;

		mutex_lock(&hub->rx_lock);
		hub->rpc_ack_pending_valid = true;
		hub->rpc_ack_id = rid;
		hub->rpc_ack_done = false;
		hub->rpc_ack_retry = false;
		mutex_unlock(&hub->rx_lock);

		ret = bcm4773_transport_send(hub, BCM4773_TP_FLAG_RELIABLE,
					     payload, total, rid);
		if (ret)
			break;

		deadline = jiffies + msecs_to_jiffies(timeout_ms);
		while (!done && !retry && time_before(jiffies, deadline)) {
			bcm4773_hub_pump(hub);
			mutex_lock(&hub->rx_lock);
			done = hub->rpc_ack_done;
			retry = hub->rpc_ack_retry;
			mutex_unlock(&hub->rx_lock);
			if (!done && !retry)
				msleep(5);
		}
		if (done) {
			ret = 0;
			break;
		}
		if (retry) {
			ret = -EAGAIN;
			continue;
		}
		ret = -ETIMEDOUT;
	}

	mutex_lock(&hub->rx_lock);
	hub->rpc_ack_pending_valid = false;
	hub->rpc_ack_done = false;
	hub->rpc_ack_retry = false;
	mutex_unlock(&hub->rx_lock);
	if (!ret) {
		mutex_lock(&hub->tx_lock);
		hub->rpc_sequence = (rid + 1) & 0xff;
		mutex_unlock(&hub->tx_lock);
	}
	return ret;
}

static int bcm4773_transport_sync_locked(struct bcm4773_hub *hub, u8 base)
{
	int attempt;

	for (attempt = 0; attempt < BCM4773_SYNC_RETRIES; attempt++) {
		u8 n = base + attempt;
		u8 payload[2] = { 0, n };
		unsigned long deadline;
		bool done = false;
		int ret;

		mutex_lock(&hub->rx_lock);
		hub->sync_active = true;
		hub->sync_expected = n;
		hub->sync_done = false;
		hub->frame_count = 0;
		hub->ssp_stream_length = 0;
		hub->rpc_ack_pending_valid = false;
		hub->rpc_ack_retry = false;
		hub->rx_reliable_valid = false;
		hub->simple_ack_count = 0;
		mutex_unlock(&hub->rx_lock);

		ret = bcm4773_transport_send(hub, BCM4773_TP_TYPE_SYNC,
					     payload, sizeof(payload), 0);
		if (ret) {
			mutex_lock(&hub->rx_lock);
			hub->sync_active = false;
			mutex_unlock(&hub->rx_lock);
			return ret;
		}

		deadline = jiffies + msecs_to_jiffies(BCM4773_SYNC_TIMEOUT_MS);
		while (!done && time_before(jiffies, deadline)) {
			bcm4773_hub_pump(hub);
			mutex_lock(&hub->rx_lock);
			done = hub->sync_done;
			mutex_unlock(&hub->rx_lock);
			if (!done)
				msleep(5);
		}

		mutex_lock(&hub->rx_lock);
		hub->sync_active = false;
		if (done) {
			hub->frame_count = 0;
			hub->ssp_stream_length = 0;
		}
		mutex_unlock(&hub->rx_lock);
		if (done) {
			mutex_lock(&hub->tx_lock);
			hub->sequence = hub->sync_sequence;
			hub->rpc_sequence = hub->sync_rpc_sequence;
			mutex_unlock(&hub->tx_lock);
			return 0;
		}
	}

	BCM4773_ERR(hub, "transport synchronization failed\n");
	return -ETIMEDOUT;
}

static void bcm4773_ssp_header(u8 *hdr, u8 cmd, u16 length, u16 options,
			       u32 data)
{
	hdr[0] = cmd;
	put_unaligned_le16(length, hdr + 1);
	put_unaligned_le16(options, hdr + 3);
	put_unaligned_le32(data, hdr + 5);
}

static int bcm4773_ssp_tx_locked(struct bcm4773_hub *hub, const u8 *data,
				 size_t len)
{
	if (len > BCM4773_MAX_PACKET_PAYLOAD - 6)
		return -E2BIG;
	put_unaligned_le16(len, hub->tx_wrap);
	if (len)
		memcpy(hub->tx_wrap + 2, data, len);
	return bcm4773_rpc_call_locked(hub, BCM4773_RPC_SSP_REQUEST,
				       hub->tx_wrap, len + 2, true,
				       BCM4773_RPC_TIMEOUT_MS);
}

static void bcm4773_ssp_flush_frames(struct bcm4773_hub *hub)
{
	mutex_lock(&hub->rx_lock);
	hub->frame_count = 0;
	mutex_unlock(&hub->rx_lock);
}

static int bcm4773_ssp_wait_frame(struct bcm4773_hub *hub, u16 options,
				  u8 *body, size_t max, size_t *body_len,
				  unsigned int timeout_ms)
{
	unsigned long deadline = jiffies + msecs_to_jiffies(timeout_ms);

	for (;;) {
		unsigned int i;

		bcm4773_hub_pump(hub);
		mutex_lock(&hub->rx_lock);
		for (i = 0; i < hub->frame_count; i++) {
			struct bcm4773_ssp_frame *f = &hub->frames[i];

			if (f->options != options)
				continue;
			if (f->length > max) {
				mutex_unlock(&hub->rx_lock);
				return -E2BIG;
			}
			*body_len = f->length;
			if (*body_len)
				memcpy(body, f->body, *body_len);
			if (hub->frame_count - i > 1)
				memmove(f, f + 1,
					(hub->frame_count - i - 1) * sizeof(*f));
			hub->frame_count--;
			mutex_unlock(&hub->rx_lock);
			return 0;
		}
		mutex_unlock(&hub->rx_lock);
		if (time_after(jiffies, deadline))
			return -ETIMEDOUT;
		msleep(5);
	}
}

ssize_t bcm4773_ssp_read_locked(struct bcm4773_hub *hub, u8 cmd, u16 length,
				u8 *resp, size_t resp_len)
{
	u8 hdr[BCM4773_SSP_HEADER_SIZE];
	u8 body[BCM4773_SSP_FRAME_MAX_BODY];
	size_t body_len = 0;
	int ret;

	if (length > sizeof(body) || resp_len < length)
		return -E2BIG;
	if (resp)
		memset(resp, 0, resp_len);

	bcm4773_ssp_flush_frames(hub);
	bcm4773_ssp_header(hdr, cmd, length, BCM4773_SSP_OP_READ, 0);
	ret = bcm4773_ssp_tx_locked(hub, hdr, sizeof(hdr));
	if (ret)
		goto out;
	ret = bcm4773_ssp_wait_frame(hub, BCM4773_SSP_FRAME_RESP,
				     body, sizeof(body), &body_len,
				     BCM4773_SSP_TIMEOUT_MS);
	if (ret)
		goto out;
	if (body_len != length) {
		ret = -EPROTO;
		goto out;
	}
	if (resp)
		memcpy(resp, body, length);
	ret = length;
out:
	return ret;
}

ssize_t bcm4773_ssp_read(struct bcm4773_hub *hub, u8 cmd, u16 length,
			 u8 *resp, size_t resp_len)
{
	ssize_t ret;

	mutex_lock(&hub->command_lock);
	ret = bcm4773_ssp_read_locked(hub, cmd, length, resp, resp_len);
	mutex_unlock(&hub->command_lock);
	return ret;
}

int bcm4773_ssp_write_locked(struct bcm4773_hub *hub, u8 cmd,
			     const u8 *payload, size_t payload_length)
{
	u8 hdr[BCM4773_SSP_HEADER_SIZE];
	u8 body[BCM4773_SSP_FRAME_MAX_BODY];
	size_t body_len = 0;
	int ret;

	if (payload_length > sizeof(body))
		return -E2BIG;

	bcm4773_ssp_flush_frames(hub);
	bcm4773_ssp_header(hdr, cmd, payload_length, BCM4773_SSP_OP_WRITE, 0);
	ret = bcm4773_ssp_tx_locked(hub, hdr, sizeof(hdr));
	if (ret)
		goto out;
	ret = bcm4773_ssp_wait_frame(hub, BCM4773_SSP_FRAME_REQ,
				     body, sizeof(body), &body_len,
				     BCM4773_SSP_TIMEOUT_MS);
	if (ret)
		goto out;
	if (payload_length)
		ret = bcm4773_ssp_tx_locked(hub, payload, payload_length);
out:
	return ret;
}

int bcm4773_ssp_write(struct bcm4773_hub *hub, u8 cmd,
		      const u8 *payload, size_t payload_length)
{
	int ret;

	mutex_lock(&hub->command_lock);
	ret = bcm4773_ssp_write_locked(hub, cmd, payload, payload_length);
	mutex_unlock(&hub->command_lock);
	return ret;
}

int bcm4773_ssp_command_locked(struct bcm4773_hub *hub, u8 cmd, u32 arg)
{
	u8 hdr[BCM4773_SSP_HEADER_SIZE];

	bcm4773_ssp_header(hdr, cmd, 0, BCM4773_SSP_OP_WRITE, arg);
	return bcm4773_ssp_tx_locked(hub, hdr, sizeof(hdr));
}

int bcm4773_ssp_command(struct bcm4773_hub *hub, u8 cmd, u32 arg)
{
	int ret;

	mutex_lock(&hub->command_lock);
	ret = bcm4773_ssp_command_locked(hub, cmd, arg);
	mutex_unlock(&hub->command_lock);
	return ret;
}

static size_t bcm4773_sensor_size(u8 sid)
{
	switch (sid) {
	case 0:
		return 6;
	case 1:
		return 12;
	case 2:
		return 13;
	case 3:
		return 6;
	case 4:
		return 8;
	case 5:
		return 6;
	case 6:
		return 1;
	case 7:
		return 7;
	case 8:
		return 5;
	case 9:
		return 21;
	case 10:
		return 2;
	case 13:
	case 14:
	case 23:
	case 42:
	case 48:
	case 50:
		return 1;
	case 15:
		return 24;
	case 16:
	case 17:
		return 17;
	case 18:
		return 4;
	case 19:
		return 8;
	case 20:
		return 36;
	case 21:
		return 8;
	case 33:
		return 12;
	case 34:
		return 3;
	case 39:
		return 6;
	case 40:
		return 18;
	case 41:
		return 26;
	default:
		return 0;
	}
}

void bcm4773_hub_timestamp_tick(struct bcm4773_hub *hub)
{
	u64 now = ktime_get_boottime_ns();

	mutex_lock(&hub->rx_lock);
	hub->ts_stacked_cnt = (hub->ts_stacked_cnt + 1) %
			      BCM4773_TIMESTAMP_RING_SIZE;
	hub->ts_index_buffer[hub->ts_stacked_cnt] = now;
	mutex_unlock(&hub->rx_lock);
}

static u64 bcm4773_vdis_timestamp(struct bcm4773_hub *hub, const u8 *desc)
{
	u32 index = get_unaligned_le32(desc);
	u16 flag = get_unaligned_le16(desc + 4);
	u16 count = get_unaligned_le16(desc + 6);
	u64 now = ktime_get_boottime_ns();
	u32 prev;

	if (index >= BCM4773_TIMESTAMP_RING_SIZE || !count)
		return get_unaligned_le64(desc);
	prev = (index + BCM4773_TIMESTAMP_RING_SIZE - 1) %
	       BCM4773_TIMESTAMP_RING_SIZE;
	if (!hub->ts_index_cnt[index])
		hub->ts_index_cnt[prev] = 0;

	if (flag == 0xeeee) {
		u64 interval, ts;

		if (hub->ts_index_buffer[index] < hub->ts_index_buffer[prev])
			return now;
		interval = (hub->ts_index_buffer[index] -
			    hub->ts_index_buffer[prev]) / count;
		ts = hub->ts_index_buffer[prev] + interval *
		     (hub->ts_index_cnt[index] + 1);
		hub->ts_index_cnt[index]++;
		return min_t(u64, ts, now);
	}
	if (flag == 0xffff) {
		u32 next = hub->ts_stacked_cnt;
		u32 n;

		if (hub->ts_index_buffer[index] < hub->ts_index_buffer[prev]) {
			u64 period;

			if (!hub->gyro_period_ms)
				return get_unaligned_le64(desc);
			period = hub->gyro_period_ms * 1000000ULL;
			for (n = 0; n < BCM4773_TIMESTAMP_RING_SIZE &&
			     next != index; n++) {
				u32 following = (next + 1) %
						BCM4773_TIMESTAMP_RING_SIZE;

				hub->ts_index_buffer[following] =
					hub->ts_index_buffer[next] + period;
				next = following;
			}
		}
		return hub->ts_index_buffer[index];
	}
	return get_unaligned_le64(desc);
}

static void bcm4773_ssp_parse_data(struct bcm4773_hub *hub,
				   const u8 *body, size_t len)
{
	size_t i = 0;

	while (i < len) {
		u8 type = body[i++];

		switch (type) {
		case BCM4773_RECORD_LOG: {
			u16 n;

			if (len - i < 2)
				return;
			n = get_unaligned_le16(body + i);
			i += 2;
			if (!n || n > len - i)
				return;
			BCM4773_DBG(hub, "hub log: %.*s\n", (int)n, body + i);
			i += n;
			break;
		}
		case BCM4773_RECORD_BYPASS_DATA:
		case BCM4773_RECORD_VDIS_DATA: {
			u8 sid;
			size_t n, ts_offset;
			const u8 *sample;
			u64 ts;

			if (i >= len)
				return;
			sid = body[i++];
			n = bcm4773_sensor_size(sid);
			if (!n) {
				BCM4773_DBG(hub, "unsupported sensor record %u\n",
					    sid);
				return;
			}
			ts_offset = n + 8;
			if (ts_offset > len - i)
				return;
			sample = body + i;
			if (type == BCM4773_RECORD_VDIS_DATA) {
				ts = bcm4773_vdis_timestamp(hub, sample + n);
			} else {
				ts = get_unaligned_le64(sample + n);
			}
			if (sid == BCM4773_SENSOR_ACCELEROMETER)
				bcm4773_lsm6dso_sample(&hub->lsm6dso, sample, n,
						       ts);
			i += ts_offset;
			break;
		}
		case BCM4773_RECORD_TIMESTAMP_OFFSET: {
			u64 mcu_ts;

			if (len - i < 8)
				return;
			mcu_ts = get_unaligned_le64(body + i);
			hub->timestamp_offset = (s64)(ktime_get_boottime_ns() -
						       mcu_ts);
			hub->timestamp_offset_valid = true;
			i += 8;
			break;
		}
		case BCM4773_RECORD_TIME_SYNC:
			break;
		case BCM4773_RECORD_SENSOR_INIT_DONE:
			break;
		case BCM4773_RECORD_RESET:
			if (!hub->stopping && !hub->suspended)
				schedule_delayed_work(&hub->reset_work,
						      msecs_to_jiffies(100));
			break;
		case 0x05:
			if (len - i < 2)
				return;
			i += 2;
			break;
		default:
			BCM4773_DBG(hub, "unknown SSP record %#x\n", type);
			return;
		}
	}
}

static void bcm4773_queue_ssp_frame(struct bcm4773_hub *hub, u8 type,
				    u16 options, const u8 *body, u16 len)
{
	struct bcm4773_ssp_frame *f;

	if (len > BCM4773_SSP_FRAME_MAX_BODY) {
		BCM4773_ERR(hub, "SSP response too large: %u\n", len);
		return;
	}
	if (hub->frame_count >= BCM4773_SSP_FRAME_QUEUE) {
		if (hub->frame_count > 1)
			memmove(hub->frames, hub->frames + 1,
				(hub->frame_count - 1) * sizeof(*f));
		hub->frame_count--;
	}
	f = &hub->frames[hub->frame_count++];
	f->type = type;
	f->options = options;
	f->length = len;
	if (len)
		memcpy(f->body, body, len);
}

static void bcm4773_ssp_parse_frames(struct bcm4773_hub *hub)
{
	while (hub->ssp_stream_length >= 4) {
		u8 *s = hub->ssp_stream;
		u16 options = get_unaligned_le16(s);
		u16 len = get_unaligned_le16(s + 2);
		u8 type = options & 3;
		size_t consume;

		if (type == BCM4773_SSP_FRAME_RESP ||
		    type == BCM4773_SSP_FRAME_DATA) {
			if (len > BCM4773_SSP_STREAM_SIZE - 4) {
				hub->ssp_stream_length = 0;
				return;
			}
			if (hub->ssp_stream_length < 4 + len)
				return;
			if (type == BCM4773_SSP_FRAME_DATA)
				bcm4773_ssp_parse_data(hub, s + 4, len);
			else
				bcm4773_queue_ssp_frame(hub, BCM4773_SSP_FRAME_RESP,
							options, s + 4, len);
			consume = 4 + len;
		} else if (type == BCM4773_SSP_FRAME_REQ) {
			bcm4773_queue_ssp_frame(hub, BCM4773_SSP_FRAME_REQ,
						options, NULL, 0);
			consume = 4;
		} else {
			hub->ssp_stream_length = 0;
			return;
		}
		hub->ssp_stream_length -= consume;
		if (hub->ssp_stream_length)
			memmove(hub->ssp_stream, hub->ssp_stream + consume,
				hub->ssp_stream_length);
	}
}

static void bcm4773_ssp_stream_append(struct bcm4773_hub *hub,
				      const u8 *data, size_t len)
{
	if (hub->ssp_stream_length + len > BCM4773_SSP_STREAM_SIZE) {
		hub->ssp_stream_length = 0;
		BCM4773_ERR(hub, "SSP stream overflow\n");
		return;
	}
	if (len)
		memcpy(hub->ssp_stream + hub->ssp_stream_length, data, len);
	hub->ssp_stream_length += len;
	bcm4773_ssp_parse_frames(hub);
}

static int bcm4773_rpc_header(const u8 *data, size_t len, size_t *used,
			      u16 *id, u32 *record_len)
{
	size_t off = 0;
	u8 value;

	if (!len)
		return -EPROTO;
	value = data[off++];
	if (value & BCM4773_RPC_EXT) {
		if (off >= len)
			return -EPROTO;
		*id = ((value & ~BCM4773_RPC_EXT) << 8) | data[off++];
	} else {
		*id = value;
	}
	if (off >= len)
		return -EPROTO;
	value = data[off++];
	if (value & BCM4773_RPC_EXT) {
		if (off >= len)
			return -EPROTO;
		*record_len = ((value & ~BCM4773_RPC_EXT) << 8) | data[off++];
	} else {
		*record_len = value;
	}
	if (*record_len > len - off)
		return -EPROTO;
	*used = off + *record_len;
	return 0;
}

static void bcm4773_rpc_feed(struct bcm4773_hub *hub, const u8 *payload,
			     size_t len)
{
	while (len) {
		size_t used, off;
		u16 id;
		u32 record_len;

		if (bcm4773_rpc_header(payload, len, &used, &id, &record_len))
			return;
		off = used - record_len;
		if (id == BCM4773_RPC_SSP_RESPONSE && record_len >= 2) {
			u16 n = get_unaligned_le16(payload + off);

			if (n > record_len - 2)
				return;
			bcm4773_ssp_stream_append(hub, payload + off + 2, n);
		} else if (id == BCM4773_RPC_GET_VERSION && hub->version_active &&
			   record_len >= 6 && payload[off] == 0x03) {
			hub->rom_version = get_unaligned_le32(payload + off + 2);
			hub->rom_version_valid = true;
		}
		payload += used;
		len -= used;
	}
}

struct bcm4773_rx_ack {
	bool pending;
	bool nack;
	bool simple;
	u8 seq;
	u8 reliable_id;
};

static void bcm4773_queue_rx_ack(struct bcm4773_rx_ack *acks,
				 unsigned int *count, u8 seq, u8 reliable_id,
				 bool nack, bool simple)
{
	struct bcm4773_rx_ack *ack;

	if (*count >= BCM4773_RX_ACK_QUEUE)
		return;
	ack = &acks[(*count)++];
	ack->pending = true;
	ack->nack = nack;
	ack->simple = simple;
	ack->seq = seq;
	ack->reliable_id = reliable_id;
}

static void bcm4773_dispatch_packet(struct bcm4773_hub *hub, u8 seq,
				    u16 flags, bool reliable_ack, u8 ack_id,
				    bool reliable_nack, u8 nack_id,
				    bool reliable_packet, u8 reliable_id,
				    const u8 *payload, u16 len, u8 crc,
				    struct bcm4773_rx_ack *acks,
				    unsigned int *ack_count)
{
	bool process = true;

	if (reliable_ack && hub->rpc_ack_pending_valid &&
	    ack_id == hub->rpc_ack_id)
		hub->rpc_ack_done = true;
	if (reliable_nack && hub->rpc_ack_pending_valid &&
	    nack_id == hub->rpc_ack_id)
		hub->rpc_ack_retry = true;

	if (reliable_packet) {
		bool duplicate = hub->rx_reliable_valid &&
				 reliable_id == hub->rx_reliable_id &&
				 crc == hub->rx_reliable_crc &&
				 len == hub->rx_reliable_length;
		bool next = !hub->rx_reliable_valid && reliable_id == 1;

		if (hub->rx_reliable_valid)
			next = reliable_id == (u8)(hub->rx_reliable_id + 1);
		if (duplicate || next) {
			if (!duplicate) {
				hub->rx_reliable_id = reliable_id;
				hub->rx_reliable_crc = crc;
				hub->rx_reliable_length = len;
				hub->rx_reliable_valid = true;
			}
			bcm4773_queue_rx_ack(acks, ack_count, seq, reliable_id,
					     false, false);
			process = !duplicate;
		} else {
			bcm4773_queue_rx_ack(acks, ack_count, seq,
					     hub->rx_reliable_id, true, false);
			process = false;
		}
	}
	if (!process)
		return;

	if (!reliable_packet && len) {
		if (++hub->simple_ack_count > 200) {
			bcm4773_queue_rx_ack(acks, ack_count, seq, 0, false, true);
			hub->simple_ack_count = 0;
		}
	}

	if (hub->sync_active && len >= 7 && payload[0] == 1 &&
	    payload[1] == hub->sync_expected) {
		hub->sync_sequence = payload[2] + 1;
		hub->sync_rpc_sequence = payload[4] + 1;
		hub->sync_done = true;
	}
	if (hub->version_active && len >= 14 && payload[0] == 0x03) {
		hub->rom_version = get_unaligned_le32(payload + 2);
		hub->rom_version_valid = true;
	}
	if (!(flags & BCM4773_TP_FLAG_INTERNAL))
		bcm4773_rpc_feed(hub, payload, len);
}

static void bcm4773_parse_frame(struct bcm4773_hub *hub, const u8 *d,
				size_t len, struct bcm4773_rx_ack *acks,
				unsigned int *ack_count)
{
	u16 payload_len, flags, f;
	bool reliable_ack = false, reliable_nack = false, reliable_packet = false;
	u8 ack_id = 0, nack_id = 0, reliable_id = 0, crc;
	size_t p = 3;
	int bit;

	if (len < 4)
		return;
	payload_len = d[1];
	flags = d[2];
	f = flags;

	for (bit = 0; bit < 16 && f; bit++) {
		u8 b;

		if (!(f & BIT(bit)))
			continue;
		if (p >= len - 1)
			return;
		b = d[p++];
		switch (bit) {
		case 0:
			break;
		case 1:
			reliable_packet = true;
			reliable_id = b;
			break;
		case 2:
			reliable_ack = true;
			ack_id = b;
			break;
		case 3:
			reliable_nack = true;
			nack_id = b;
			break;
		case 4:
		case 5:
		case 8:
		case 9:
			break;
		case 6:
			payload_len |= b << 8;
			break;
		case 7:
			flags = (flags & ~0x80) | (b << 8);
			f |= b << 8;
			break;
		default:
			return;
		}
		f &= ~BIT(bit);
	}
	if (f || payload_len > BCM4773_MAX_PACKET_PAYLOAD ||
	    p + payload_len + 1 != len)
		return;

	crc = bcm4773_crc8_update(0, d + 1, p + payload_len - 1);
	if (bcm4773_crc8_swap(crc) != d[p + payload_len])
		return;
	bcm4773_dispatch_packet(hub, d[0], flags, reliable_ack, ack_id,
				reliable_nack, nack_id, reliable_packet, reliable_id, d + p,
				payload_len, bcm4773_crc8_swap(crc), acks,
				ack_count);
}

static size_t bcm4773_unstuff(struct bcm4773_hub *hub, const u8 *src,
			      size_t len)
{
	size_t in = 0, out = 0;

	while (in < len) {
		u8 b = src[in++];

		if (b == BCM4773_TP_ESC) {
			if (in >= len)
				return 0;
			switch (src[in++]) {
			case BCM4773_TP_ESC_ESC:
				b = BCM4773_TP_ESC;
				break;
			case BCM4773_TP_ESC_XON:
				b = BCM4773_TP_XON;
				break;
			case BCM4773_TP_ESC_XOFF:
				b = BCM4773_TP_XOFF;
				break;
			default:
				return 0;
			}
		}
		if (out >= BCM4773_RX_FRAME_SIZE)
			return 0;
		hub->rx_frame[out++] = b;
	}
	return out;
}

static void bcm4773_parse_stream(struct bcm4773_hub *hub,
				 struct bcm4773_rx_ack *acks,
				 unsigned int *ack_count)
{
	while (hub->rx_stream_length >= 4) {
		size_t start = 0, end, seg_len, frame_len;

		while (start + 1 < hub->rx_stream_length &&
		       !(hub->rx_stream[start] == BCM4773_TP_ESC &&
			 hub->rx_stream[start + 1] == BCM4773_TP_SOP))
			start++;
		if (start + 1 >= hub->rx_stream_length) {
			if (hub->rx_stream_length &&
			    hub->rx_stream[hub->rx_stream_length - 1] == BCM4773_TP_ESC) {
				hub->rx_stream[0] = BCM4773_TP_ESC;
				hub->rx_stream_length = 1;
			} else {
				hub->rx_stream_length = 0;
			}
			return;
		}
		if (start) {
			hub->rx_stream_length -= start;
			memmove(hub->rx_stream, hub->rx_stream + start,
				hub->rx_stream_length);
		}

		for (end = 2; end + 1 < hub->rx_stream_length; end++) {
			if (hub->rx_stream[end] == BCM4773_TP_ESC &&
			    hub->rx_stream[end + 1] == BCM4773_TP_EOP)
				break;
		}
		if (end + 1 >= hub->rx_stream_length)
			return;
		seg_len = end + 2;
		frame_len = bcm4773_unstuff(hub, hub->rx_stream + 2, end - 2);
		if (frame_len)
			bcm4773_parse_frame(hub, hub->rx_frame, frame_len, acks,
					    ack_count);
		hub->rx_stream_length -= seg_len;
		if (hub->rx_stream_length)
			memmove(hub->rx_stream, hub->rx_stream + seg_len,
				hub->rx_stream_length);
	}
}

int bcm4773_hub_pump(struct bcm4773_hub *hub)
{
	struct bcm4773_rx_ack acks[BCM4773_RX_ACK_QUEUE] = { };
	unsigned int ack_count = 0;
	unsigned int i;
	int reads = 0, ret = 0;

	if (hub->stopping || hub->suspended)
		return 0;
	mutex_lock(&hub->pump_lock);
	while (reads++ < 64) {
		int n = bcm4773_ssi_read(hub, hub->rx_chunk,
					 BCM4773_SSI_MAX_RX_PAYLOAD);

		if (n < 0) {
			ret = n;
			break;
		}
		if (!n)
			break;
		ret = bcm4773_rx_append(hub, hub->rx_chunk, n);
		if (ret)
			break;
	}

	mutex_lock(&hub->rx_lock);
	bcm4773_parse_stream(hub, acks, &ack_count);
	mutex_unlock(&hub->rx_lock);
	for (i = 0; i < ack_count; i++) {
		if (!acks[i].pending)
			continue;
		if (acks[i].simple) {
			u8 field = acks[i].seq;

			bcm4773_transport_send_fields(hub,
				BCM4773_TP_FLAG_PACKET_ACK, &field, 1, NULL, 0);
		} else if (acks[i].nack) {
			u8 fields[2] = { acks[i].seq, acks[i].reliable_id };

			bcm4773_transport_send_fields(hub,
				BCM4773_TP_FLAG_PACKET_ACK |
				BCM4773_TP_FLAG_RELIABLE_NACK,
				fields, sizeof(fields), NULL, 0);
		} else {
			bcm4773_transport_send_ack(hub, acks[i].seq,
						   acks[i].reliable_id);
		}
	}
	mutex_unlock(&hub->pump_lock);
	return ret;
}

static int bcm4773_hub_hello(struct bcm4773_hub *hub)
{
	int count = 0;
	int ret;

	gpiod_set_value_cansleep(hub->mcu_req, 1);
	while ((ret = gpiod_get_value_cansleep(hub->mcu_resp)) == 0) {
		if (count++ > 100) {
			gpiod_set_value_cansleep(hub->mcu_req, 0);
			return -ETIMEDOUT;
		}
		if (count <= 100)
			udelay(1000);
		else
			msleep(1);
		if (count % 20 == 0) {
			gpiod_set_value_cansleep(hub->mcu_req, 0);
			udelay(1000);
			gpiod_set_value_cansleep(hub->mcu_req, 1);
			udelay(1000);
		}
	}
	if (ret < 0) {
		gpiod_set_value_cansleep(hub->mcu_req, 0);
		return ret;
	}
	return 0;
}

static int bcm4773_hub_autobaud(struct bcm4773_hub *hub)
{
	int ret;

	memset(hub->ssi_tx, 0x80, 32);
	memset(hub->ssi_rx, 0, 32);
	mutex_lock(&hub->spi_lock);
	ret = bcm4773_spi_xfer(hub, hub->ssi_tx, hub->ssi_rx, 32);
	mutex_unlock(&hub->spi_lock);
	return ret;
}

static int bcm4773_hub_power_cycle(struct bcm4773_hub *hub)
{
	int ret;

	gpiod_set_value_cansleep(hub->mcu_req, 0);
	gpiod_set_value_cansleep(hub->power, 0);
	msleep(1000);
	if (hub->vdd) {
		ret = regulator_is_enabled(hub->vdd);
		if (ret < 0)
			return ret;
		if (!ret) {
			ret = regulator_enable(hub->vdd);
			if (ret)
				return ret;
		}
	}
	gpiod_set_value_cansleep(hub->power, 1);
	msleep(300);
	gpiod_set_value_cansleep(hub->mcu_req, 1);
	usleep_range(10000, 12000);

	ret = bcm4773_hub_hello(hub);
	if (ret) {
		dev_warn(hub->dev, "bcm4773: MCU hello failed; trying raw autobaud\n");
		gpiod_set_value_cansleep(hub->mcu_req, 1);
		ret = bcm4773_hub_autobaud(hub);
		if (ret)
			return ret;
	}

	mutex_lock(&hub->spi_lock);
	memset(hub->ssi_tx, 0, 8);
	memset(hub->ssi_rx, 0, 8);
	ret = bcm4773_spi_xfer(hub, hub->ssi_tx, hub->ssi_rx, 8);
	mutex_unlock(&hub->spi_lock);
	return ret;
}

static void bcm4773_reset_protocol(struct bcm4773_hub *hub)
{
	mutex_lock(&hub->tx_lock);
	hub->sequence = 1;
	hub->rpc_sequence = 0;
	mutex_unlock(&hub->tx_lock);
	mutex_lock(&hub->rx_lock);
	hub->rx_stream_length = 0;
	hub->ssp_stream_length = 0;
	hub->frame_count = 0;
	hub->rpc_ack_pending_valid = false;
	hub->rpc_ack_done = false;
	hub->rpc_ack_retry = false;
	hub->simple_ack_count = 0;
	hub->sync_active = false;
	hub->sync_done = false;
	hub->rx_reliable_valid = false;
	hub->rx_reliable_id = 0;
	hub->rx_reliable_crc = 0;
	hub->rx_reliable_length = 0;
	hub->version_active = false;
	hub->rom_version_valid = false;
	hub->timestamp_offset = 0;
	hub->timestamp_offset_valid = false;
	hub->ts_stacked_cnt = 0;
	memset(hub->ts_index_buffer, 0, sizeof(hub->ts_index_buffer));
	memset(hub->ts_index_cnt, 0, sizeof(hub->ts_index_cnt));
	mutex_unlock(&hub->rx_lock);
}

static int bcm4773_validate_firmware(const u8 *fw, size_t len)
{
	size_t off = 0, records = 0;

	if (!fw || len < 3)
		return -EINVAL;
	while (off < len) {
		u8 type;
		u16 record_len;

		if (len - off < 3)
			return -EPROTO;
		type = fw[off];
		record_len = get_unaligned_le16(fw + off + 1);
		if (type != BCM4773_PATCH_RECORD_TYPE || record_len < 5 ||
		    record_len > len - off - 3)
			return -EPROTO;
		if (record_len - 4 > BCM4773_FIRMWARE_MAX_DATA)
			return -EPROTO;
		off += 3 + record_len;
		records++;
	}
	return records ? 0 : -EINVAL;
}

static int bcm4773_download_patch_locked(struct bcm4773_hub *hub,
					 const u8 *fw, size_t fw_len)
{
	size_t off = 0;
	int ret;

	ret = bcm4773_validate_firmware(fw, fw_len);
	if (ret)
		return ret;
	while (off < fw_len) {
		u16 record_len = get_unaligned_le16(fw + off + 1);
		u32 address = get_unaligned_le32(fw + off + 3);
		const u8 *data = fw + off + 7;
		size_t data_len = record_len - 4;

		if (data_len > BCM4773_MAX_PACKET_PAYLOAD - 10)
			return -E2BIG;
		put_unaligned_le32(address, hub->tx_wrap);
		put_unaligned_le16(data_len, hub->tx_wrap + 4);
		memcpy(hub->tx_wrap + 6, data, data_len);
		ret = bcm4773_rpc_call_locked(hub, BCM4773_RPC_MEM_WRITE,
					      hub->tx_wrap, 6 + data_len, true,
					      BCM4773_RPC_TIMEOUT_MS);
		if (ret) {
			BCM4773_ERR(hub, "patch write to %#x failed: %d\n",
				    address, ret);
			return ret;
		}
		off += 3 + record_len;
	}
	return 0;
}

int bcm4773_hub_boot(struct bcm4773_hub *hub, const u8 *firmware,
		     size_t firmware_length)
{
	u8 kick[0x24];
	u8 start_body[20] = { };
	unsigned long deadline;
	int ret;

	hub->ready = false;
	ret = bcm4773_validate_firmware(firmware, firmware_length);
	if (ret) {
		BCM4773_ERR(hub, "invalid firmware blob: %d\n", ret);
		return ret;
	}
	mutex_lock(&hub->pump_lock);
	ret = bcm4773_hub_power_cycle(hub);
	if (!ret)
		bcm4773_reset_protocol(hub);
	mutex_unlock(&hub->pump_lock);
	if (ret)
		return ret;

	memset(kick, 0x80, sizeof(kick));
	ret = bcm4773_ssi_write_all(hub, kick, sizeof(kick));
	if (ret)
		return ret;
	msleep(100);
	ret = bcm4773_transport_sync_locked(hub, 1);
	if (ret)
		return ret;

	mutex_lock(&hub->rx_lock);
	hub->version_active = true;
	hub->rom_version_valid = false;
	mutex_unlock(&hub->rx_lock);
	ret = bcm4773_rpc_call_locked(hub, BCM4773_RPC_GET_VERSION,
				      NULL, 0, true, BCM4773_RPC_TIMEOUT_MS);
	if (ret)
		goto out;
	deadline = jiffies + msecs_to_jiffies(300);
	while (time_before(jiffies, deadline)) {
		bool valid;

		bcm4773_hub_pump(hub);
		mutex_lock(&hub->rx_lock);
		valid = hub->rom_version_valid;
		mutex_unlock(&hub->rx_lock);
		if (valid)
			break;
		msleep(10);
	}
	mutex_lock(&hub->rx_lock);
	hub->version_active = false;
	if (hub->rom_version_valid)
		dev_info(hub->dev, "bcm4773: ROM ASIC version %#x\n",
			 hub->rom_version);
	else
		dev_warn(hub->dev, "bcm4773: no ROM version packet\n");
	mutex_unlock(&hub->rx_lock);

	ret = bcm4773_download_patch_locked(hub, firmware, firmware_length);
	if (ret)
		goto out;
	dev_info(hub->dev, "bcm4773: patch downloaded\n");
	put_unaligned_le32(BCM4773_PATCH_ADDRESS, start_body);
	ret = bcm4773_rpc_call_locked(hub, BCM4773_RPC_SERVICE_START,
				      start_body, sizeof(start_body), false, 0);
	if (ret)
		goto out;
	msleep(1500);
	deadline = jiffies + msecs_to_jiffies(500);
	while (time_before(jiffies, deadline)) {
		bcm4773_hub_pump(hub);
		msleep(10);
	}
out:
	if (ret)
		return ret;
	ret = bcm4773_transport_sync_locked(hub, 2);
	if (ret)
		return ret;
	hub->booted = true;
	dev_info(hub->dev, "bcm4773: hub booted\n");
	return 0;
}

void bcm4773_hub_shutdown(struct bcm4773_hub *hub)
{
	bool operational = hub->ready;

	hub->ready = false;
	if (hub->booted && operational && !hub->stopping && !hub->suspended)
		bcm4773_ssp_command_locked(hub, BCM4773_SSP_AP_STATUS_SHUTDOWN, 0);
	hub->booted = false;
	gpiod_set_value_cansleep(hub->mcu_req, 0);
	gpiod_set_value_cansleep(hub->power, 0);
}
