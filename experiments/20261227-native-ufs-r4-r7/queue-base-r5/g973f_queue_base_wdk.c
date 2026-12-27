/* SPDX-License-Identifier: BSD-2-Clause */
#include "g973f_queue_base_wdk.h"
static int mapping(const struct g973_queue_wdk_binding *b){return b&&b->adapter&&b->assigned_hci&&b->mapped_bytes==0x200&&!((ULONG_PTR)b->assigned_hci&3)&&b->platform&&b->owns&&b->irq_ready&&b->workspace&&b->limits&&b->link;}
static int same_plan(const struct g973_queue_plan *a,const struct g973_queue_plan *b){return a->epoch==b->epoch&&a->utr_low==b->utr_low&&a->utmr_low==b->utmr_low&&a->ucd_low==b->ucd_low;}
static int verify_workspace(struct g973_queue_wdk_binding *b,struct g973_queue_plan *plan){
 struct g973f_layout layout={0};
 if(!mapping(b)||!b->workspace->allocation||!b->workspace->owner_epoch||b->workspace->owner_epoch!=b->limits->owner_epoch||b->owns(b->platform,b->workspace->owner_epoch)!=1)return 0;
 if(!g973f_workspace_layout((uint64_t)(ULONG_PTR)b->workspace->allocation,G973F_WORKSPACE_BYTES,&layout))return 0;
 for(unsigned i=0;i<G973F_REGION_COUNT;i++)if(layout.region[i].address!=b->workspace->va.region[i].address||layout.region[i].bytes!=b->workspace->va.region[i].bytes)return 0;
 return g973f_make_queue_plan(b->limits,&b->workspace->dma,b->link,plan);
}
NTSTATUS G973fPrepareIdleQueueBuffers(struct g973_queue_wdk_binding *b){
 struct g973_queue_plan q={0};
 if(!b||b->prepared_valid||KeGetCurrentIrql()!=PASSIVE_LEVEL||!verify_workspace(b,&q))return STATUS_INVALID_PARAMETER;
 /* UFSHCI regular UTRD 32B, UTMRD 80B, OCS invalid=0xF. Exynos byte granular
  * response/PRDT offsets based on the verified existing miniport layout. No
  * transfer command or payload; only aligned ordinary RAM stores. */
 for(unsigned i=0;i<G973F_REGION_COUNT;i++){volatile ULONG *a=(volatile ULONG *)(ULONG_PTR)b->workspace->va.region[i].address;for(uint64_t j=0;j<b->workspace->va.region[i].bytes/4;j++)a[j]=0;}
 volatile ULONG *utr=(volatile ULONG *)(ULONG_PTR)b->workspace->va.region[0].address;volatile ULONG *utmr=(volatile ULONG *)(ULONG_PTR)b->workspace->va.region[G973F_UTMR_REGION].address;
 for(unsigned i=0;i<32;i++)utr[8*i+2]=0xf;
 for(unsigned i=0;i<G973F_UTMR_MAX_SLOTS;i++)utmr[20*i+2]=0xf;
 utr[4]=q.ucd_low;utr[5]=0;utr[6]=0x04000400;utr[7]=0x08000000;
 KeMemoryBarrier();b->prepared=q;b->prepared_valid=TRUE;return STATUS_SUCCESS;
}
static int owns(void *context,uint64_t epoch){struct g973_queue_wdk_binding *b=context;struct g973_queue_plan plan={0};return b&&b->prepared_valid&&epoch==b->prepared.epoch&&verify_workspace(b,&plan)&&same_plan(&plan,&b->prepared);}
static int irq(void *context,uint64_t epoch){struct g973_queue_wdk_binding *b=context;return owns(b,epoch)&&b->irq_ready(b->platform,epoch)==1;}
static int readable(uint32_t off){switch(off){case 0x34:case 0x30:case 0x20:case 0x24:case 0x50:case 0x54:case 0x58:case 0x60:case 0x70:case 0x74:case 0x78:case 0x80:return 1;default:return 0;}}
static int read_hci(void *context,uint64_t epoch,uint32_t off,uint32_t *value){struct g973_queue_wdk_binding *b=context;if(!value||!readable(off)||!owns(b,epoch))return 0;*value=StorPortReadRegisterUlong(b->adapter,(PULONG)(b->assigned_hci+off));return 1;}
static int write_hci(void *context,uint64_t epoch,uint32_t off,uint32_t v){struct g973_queue_wdk_binding *b=context;if(!owns(b,epoch))return 0;switch(off){case 0x50:if(v!=b->prepared.utr_low)return 0;break;case 0x70:if(v!=b->prepared.utmr_low)return 0;break;case 0x54:case 0x74:if(v)return 0;break;case 0x60:case 0x80:if(v!=1||!irq(b,epoch))return 0;break;default:return 0;}StorPortWriteRegisterUlong(b->adapter,(PULONG)(b->assigned_hci+off),v);return 1;}
BOOLEAN G973fMakeQueueOps(struct g973_queue_wdk_binding *b,struct g973_queue_ops *out){if(!b||!out||!owns(b,b->prepared.epoch))return FALSE;struct g973_queue_ops o={b,owns,irq,read_hci,write_hci};*out=o;return TRUE;}
