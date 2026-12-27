/* SPDX-License-Identifier: GPL-2.0-or-later */
#include <dm.h>
#include <dm/read.h>
#include <efi_loader.h>
#include <g973_ebs.h>
#include "gic_observation_core.h"
#include "gic_timer_witness.h"
int g973_gic_read_dm(struct udevice *dev,struct g973_gic_observation *out);
int g973_timer_read_witness(struct g973_timer_sample *out);
static struct udevice *g973_owned_gic;
static efi_status_t g973_collect_from_owned_gic(struct udevice *dev,struct g973_observation *out)
{
    static const u64 bases[4]={0x10101000,0x10102000,0x10104000,0x10106000};
    static const u64 lengths[4]={0x1000,0x1000,0x2000,0x2000};
    struct g973_gic_observation a={0},b={0};struct g973_timer_sample t={0};
    struct g973_observation result={0};
    if(!dev||!out||!device_active(dev))return EFI_NOT_READY;
    for(int i=0;i<4;i++){fdt_size_t size=0;fdt_addr_t addr=dev_read_addr_size_index(dev,i,&size);if(addr!=bases[i]||size!=lengths[i])return EFI_UNSUPPORTED;}
    if(g973_gic_read_dm(dev,&a)||g973_timer_read_witness(&t)||g973_gic_read_dm(dev,&b))return EFI_NOT_READY;
    if(a.affinity!=b.affinity||a.interface!=b.interface||a.banked_word!=b.banked_word)return EFI_DEVICE_ERROR;
    result.affinity=a.affinity;result.gicd=bases[0];result.gicc=bases[1];result.gich=bases[2];result.gicv=bases[3];result.timer_hz=(u32)t.cntfrq_before;result.banked_targets=a.banked_word;
    *out=result;return EFI_SUCCESS;
}
static efi_status_t g973_observe_from_owner(struct g973_observation *out)
{
    return g973_collect_from_owned_gic(g973_owned_gic,out);
}
/* Called by the actual, ordinary platform GIC owner AFTER it establishes
 * control of the current GIC interface. Device activation alone is not proof
 * of owner; no automatic registration, no Windows policy, no device writes. */
efi_status_t g973_register_observer_from_owned_gic(struct udevice *dev)
{
    struct g973_observation check={0};efi_status_t rc;
    if(g973_owned_gic)return EFI_ALREADY_STARTED;
    rc=g973_collect_from_owned_gic(dev,&check);if(rc!=EFI_SUCCESS)return rc;
    g973_owned_gic=dev;rc=g973_install_observer(g973_observe_from_owner);
    if(rc!=EFI_SUCCESS)g973_owned_gic=NULL;
    return rc;
}
