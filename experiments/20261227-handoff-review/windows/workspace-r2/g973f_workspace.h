/* SPDX-License-Identifier: BSD-2-Clause */
#ifndef G973F_WORKSPACE_H
#define G973F_WORKSPACE_H
#include <stdint.h>
#include <stddef.h>
#define G973F_WORKSPACE_BYTES UINT64_C(0x24000)
#define G973F_REGION_COUNT 4u
#define G973F_UTMR_REGION 3u
/* UFSHCI UTMRD DW0..19: 80 bytes. NUTMRS is a 3-bit slots-minus-one
 * field, at most eight entries. Reserve a separate 1 KiB aligned list. */
#define G973F_UTMR_DESCRIPTOR_BYTES 80u
#define G973F_UTMR_MAX_SLOTS 8u
#define G973F_UTMR_LIST_BYTES 1024u
_Static_assert(G973F_UTMR_DESCRIPTOR_BYTES*G973F_UTMR_MAX_SLOTS<=G973F_UTMR_LIST_BYTES, "UTMR list size");
/* This component neither supplies nor attests a hardware owner. These limits
 * must come from an independently established ordinary platform DMA contract. */
struct g973f_dma_limits { uint64_t first, end, owner_epoch; };
struct g973f_span { uint64_t address, bytes; };
struct g973f_layout { struct g973f_span region[G973F_REGION_COUNT]; };
int g973f_limits_valid(const struct g973f_dma_limits *limits);
int g973f_workspace_layout(uint64_t base, uint64_t bytes, struct g973f_layout *out);
int g973f_workspace_dma_valid(const struct g973f_dma_limits *limits, const struct g973f_layout *physical);
#endif
