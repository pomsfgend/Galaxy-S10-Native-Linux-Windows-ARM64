/* SPDX-License-Identifier: BSD-2-Clause */
#include "g973f_native_start.h"
static int fail(struct g973_native_start *s){if(s)s->state=G973_NATIVE_FAILED;return -1;}
NTSTATUS G973fNativePrepare(struct g973_native_start *s,PVOID adapter,PPORT_CONFIGURATION_INFORMATION cfg,PUCHAR hci,ULONG bytes,const struct g973_native_platform *p,const struct g973f_dma_limits *l){
 NTSTATUS status;
 if(!s||s->state!=G973_NATIVE_NEW||!p||!p->ctx||!p->owns||!p->phase||!p->irq_ready||!g973f_limits_valid(l)||!cfg||KeGetCurrentIrql()!=PASSIVE_LEVEL)return STATUS_INVALID_PARAMETER;
 if(p->owns(p->ctx,l->owner_epoch)!=1)return STATUS_DEVICE_CONFIGURATION_ERROR;
 s->limits=*l;s->cold=(struct g973_cold_wdk_binding){adapter,hci,bytes,p->ctx,p->owns,p->phase};
 if(!G973fMakeColdHciOps(&s->cold,&s->cold_ops)){fail(s);return STATUS_DEVICE_CONFIGURATION_ERROR;}
 status=G973fObserveColdHci(adapter,hci,bytes,l->owner_epoch,&s->before);if(status!=STATUS_SUCCESS){fail(s);return status;}
 status=G973fPrepareOsOwnedWorkspace(adapter,cfg,l,&s->workspace);if(status!=STATUS_SUCCESS){fail(s);return status;}
 s->queue=(struct g973_queue_wdk_binding){.adapter=adapter,.assigned_hci=hci,.mapped_bytes=bytes,.platform=p->ctx,.owns=p->owns,.irq_ready=p->irq_ready,.workspace=&s->workspace,.limits=&s->limits,.link=&s->link};
 s->state=G973_NATIVE_PREPARED;return STATUS_SUCCESS;
}
int G973fNativeStartLink(struct g973_native_start *s,uint64_t now){if(!s||s->state!=G973_NATIVE_PREPARED)return -1;if(g973_cold_begin(&s->link,&s->cold_ops,s->limits.owner_epoch,now)<0)return fail(s);s->state=G973_NATIVE_LINK_START;return 0;}
int G973fNativePollLink(struct g973_native_start *s,uint64_t now){if(!s||s->state!=G973_NATIVE_LINK_START)return -1;int rc=g973_cold_step(&s->link,&s->cold_ops,now);if(rc<0)return fail(s);if(rc==1)s->state=G973_NATIVE_LINK_READY;return rc;}
NTSTATUS G973fNativePrepareQueues(struct g973_native_start *s){if(!s||s->state!=G973_NATIVE_LINK_READY)return STATUS_INVALID_PARAMETER;NTSTATUS rc=G973fPrepareIdleQueueBuffers(&s->queue);if(rc!=STATUS_SUCCESS){fail(s);return rc;}if(!G973fMakeQueueOps(&s->queue,&s->queue_ops)){fail(s);return STATUS_DEVICE_CONFIGURATION_ERROR;}s->state=G973_NATIVE_BUFFERS_READY;return STATUS_SUCCESS;}
int G973fNativeBindLists(struct g973_native_start *s){if(!s||s->state!=G973_NATIVE_BUFFERS_READY)return -1;if(!g973f_bind_queue_bases(&s->lists,&s->queue_ops,&s->queue.prepared))return fail(s);s->state=G973_NATIVE_BASES_READY;return 1;}
int G973fNativeStartLists(struct g973_native_start *s){if(!s||s->state!=G973_NATIVE_BASES_READY)return -1;if(g973f_start_idle_lists(&s->lists,&s->queue_ops)){s->state=G973_NATIVE_LISTS_RUNNING;return 1;}if(s->lists.state==G973_QUEUE_FAILED)return fail(s);return 0;}
