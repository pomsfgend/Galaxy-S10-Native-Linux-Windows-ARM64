/* SPDX-License-Identifier: BSD-2-Clause */
#include "g973f_cold_link_wdk.h"
static int mapping(const struct g973_cold_wdk_binding *b){return b&&b->adapter&&b->assigned_hci&&b->mapped_bytes==0x200&&!((ULONG_PTR)b->assigned_hci&3)&&b->platform&&b->owns&&b->phase;}
static int owner(void *context,uint64_t epoch){struct g973_cold_wdk_binding *b=context;return mapping(b)&&epoch&&b->owns(b->platform,epoch)==1;}
static int phase(void *context,uint64_t epoch,enum g973_cold_phase stage){struct g973_cold_wdk_binding *b=context;if(!owner(b,epoch)||stage<G973_PRE_HCE||stage>G973_POST_LINK)return -1;return b->phase(b->platform,epoch,stage);}
static int valid_read(uint32_t off){switch(off){case 0x20:case 0x24:case 0x30:case 0x34:case 0x58:case 0x60:case 0x78:case 0x80:case 0x98:return 1;default:return 0;}}
static int read_hci(void *context,uint64_t epoch,uint32_t off,uint32_t *value){struct g973_cold_wdk_binding *b=context;if(!value||!owner(b,epoch)||!valid_read(off))return 0;*value=StorPortReadRegisterUlong(b->adapter,(PULONG)(b->assigned_hci+off));return 1;}
static int valid_write(uint32_t off,uint32_t value){switch(off){case 0x34:return value==1;case 0x20:return value==0x400;case 0x94:case 0x98:case 0x9c:return value==0;case 0x90:return value==0x16;default:return 0;}}
static int write_hci(void *context,uint64_t epoch,uint32_t off,uint32_t value){struct g973_cold_wdk_binding *b=context;if(!owner(b,epoch)||!valid_write(off,value))return 0;StorPortWriteRegisterUlong(b->adapter,(PULONG)(b->assigned_hci+off),value);return 1;}
BOOLEAN G973fMakeColdHciOps(struct g973_cold_wdk_binding *b,struct g973_cold_ops *out){if(!out||!mapping(b))return FALSE;struct g973_cold_ops result={b,owner,phase,read_hci,write_hci};*out=result;return TRUE;}
