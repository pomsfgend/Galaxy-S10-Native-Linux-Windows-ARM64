/* SPDX-License-Identifier: GPL-2.0-or-later; host-only doubles */
#include <dm.h>
#include <dm/read.h>
#include <efi_loader.h>
#include <g973_ebs.h>
#include "gic_observation_core.h"
#include "gic_timer_witness.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
efi_status_t g973_register_observer_from_owned_gic(struct udevice *dev);
static unsigned bad_reg,fail_gic,fail_timer,change,reads,installs,fail_install;
static g973_observer observer;
fdt_addr_t dev_read_addr_size_index(struct udevice *d,int i,fdt_size_t *size){static const u64 bases[]={0x10101000,0x10102000,0x10104000,0x10106000};assert(d&&i>=0&&i<4);*size=i<2?0x1000:0x2000;return bases[i]+(bad_reg==(unsigned)i+1?4:0);}
int g973_gic_read_dm(struct udevice *d,struct g973_gic_observation *out){assert(d&&d->active);if(fail_gic)return -1;reads++;*out=(struct g973_gic_observation){change&&!(reads%2)?1:0,2,4};return 0;}
int g973_timer_read_witness(struct g973_timer_sample *out){if(fail_timer)return -1;*out=(struct g973_timer_sample){26000000,26000000,26000000,26000000,1,2};return 0;}
efi_status_t g973_install_observer(g973_observer cb){assert(cb);installs++;if(fail_install)return EFI_DEVICE_ERROR;observer=cb;return EFI_SUCCESS;}
int main(void){
 struct udevice d={0};struct g973_observation o={0};unsigned n=0;
#define T(c) do{assert(c);n++;}while(0)
 T(g973_register_observer_from_owned_gic(NULL)==EFI_NOT_READY&&installs==0);
 T(g973_register_observer_from_owned_gic(&d)==EFI_NOT_READY&&installs==0);d.active=1;
 for(bad_reg=1;bad_reg<=4;bad_reg++){T(g973_register_observer_from_owned_gic(&d)==EFI_UNSUPPORTED&&installs==0);}bad_reg=0;
 fail_gic=1;T(g973_register_observer_from_owned_gic(&d)==EFI_NOT_READY&&installs==0);fail_gic=0;
 fail_timer=1;T(g973_register_observer_from_owned_gic(&d)==EFI_NOT_READY&&installs==0);fail_timer=0;
 change=1;T(g973_register_observer_from_owned_gic(&d)==EFI_DEVICE_ERROR&&installs==0);change=0;
 fail_install=1;T(g973_register_observer_from_owned_gic(&d)==EFI_DEVICE_ERROR&&installs==1&&!observer);fail_install=0;
 T(g973_register_observer_from_owned_gic(&d)==EFI_SUCCESS&&installs==2&&observer);T(g973_register_observer_from_owned_gic(&d)==EFI_ALREADY_STARTED&&installs==2);
 T(observer(&o)==EFI_SUCCESS&&o.affinity==0&&o.timer_hz==26000000&&o.banked_targets==4&&o.gicd==0x10101000&&o.gicv==0x10106000);
 struct g973_observation old=o;fail_timer=1;T(observer(&o)==EFI_NOT_READY&&memcmp(&old,&o,sizeof o)==0);fail_timer=0;
 change=1;T(observer(&o)==EFI_DEVICE_ERROR&&memcmp(&old,&o,sizeof o)==0);change=0;d.active=0;T(observer(&o)==EFI_NOT_READY);printf("%u actual GIC/timer provider-adapter fixture tests PASS\n",n);return 0;}
