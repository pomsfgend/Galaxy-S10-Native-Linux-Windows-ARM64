/* SPDX-License-Identifier: GPL-2.0-or-later */
#include <dm.h>
#include <dm/read.h>
#include <dm/ofnode.h>
#include <asm/io.h>
#include <asm/gic.h>
#include <asm/system.h>
#include <linux/errno.h>
#include "gic_observation_core.h"
/* Read-only adapter for the actual driver's already activated DM GIC device.
 * No auto-registration, no secure operation, no GIC writes, no Windows policy.
 * It is not safe to invoke until the ordinary platform driver owns the GIC. */
int g973_gic_read_dm(struct udevice *dev,struct g973_gic_observation *out)
{
    fdt_size_t size=0;
    fdt_addr_t addr;
    void *dist,*cpu;
    struct g973_gic_readback v={0};
    if(!dev||!out||!device_active(dev)||device_get_uclass_id(dev)!=UCLASS_IRQ||!device_is_compatible(dev,"arm,cortex-a15-gic")||!of_machine_is_compatible("samsung,beyond1lte"))return -ENODEV;
    addr=dev_read_addr_size_index(dev,0,&size);if(addr!=0x10101000||size!=0x1000)return -EINVAL;
    addr=dev_read_addr_size_index(dev,1,&size);if(addr!=0x10102000||size!=0x1000)return -EINVAL;
    dist=dev_remap_addr_index(dev,0);cpu=dev_remap_addr_index(dev,1);
    if(!dist||!cpu)return -ENXIO;
    v.affinity1=read_mpidr()&0xff00ffffffULL;
    v.iid1=readl(cpu+GICC_IIDR);
    if((v.iid1&0xff0fff)!=0x02043b)return -ENODEV;
    for(unsigned i=0;i<8;i++)v.bank1[i]=readl(dist+GICD_ITARGETSRn+4*i);
    for(unsigned i=0;i<8;i++)v.bank2[i]=readl(dist+GICD_ITARGETSRn+4*i);
    v.iid2=readl(cpu+GICC_IIDR);v.affinity2=read_mpidr()&0xff00ffffffULL;
    return g973_gic_decode(&v,out)?0:-EAGAIN;
}
