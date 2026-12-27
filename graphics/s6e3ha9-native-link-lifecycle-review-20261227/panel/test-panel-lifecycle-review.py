# SPDX-License-Identifier: GPL-2.0-only
from pathlib import Path
import subprocess,tempfile
p=Path(__file__).parent
s=(p/"s10-panel-lifecycle-review.c").read_text()
a=s.index("static int s10_release_rails")
b=s.index("/* Future exact panel binding")
data=s[s.index("const struct s10_panel_mode_data s10_panel_modes"):s.index("/* OEM enum order")]
body=data+s[a:b]
head=r'''
#include <stdbool.h>
#include <stdio.h>
#include <stdint.h>
#include <assert.h>
#include <errno.h>
#define ARRAY_SIZE(x) (sizeof(x)/sizeof((x)[0]))
#define BIT(i) (1u<<(i))
struct s10_panel_mode_data { unsigned int width,height,refresh,hfp,hsa,hbp,vfp,vsa,vbp,slice_width,slice_height,slices,lanes; };
struct mutex{int locked;};
static void mutex_lock(struct mutex *m){assert(!m->locked);m->locked=1;}
static void mutex_unlock(struct mutex *m){assert(m->locked);m->locked=0;}
struct device{int unused;};
struct mipi_dsi_device{int unused;};
struct regulator_bulk_data{int consumer;};
struct s10_panel_link_ops {
 int (*claim)(void *ctx);int (*pre_power)(void *ctx);
 int (*cold_prepare)(void *ctx,struct mipi_dsi_device *dsi);
 int (*display_enable)(void *ctx);int (*display_disable)(void *ctx);
 int (*quiesce_verify)(void *ctx);void (*release)(void *ctx);
};
struct s10_panel_review {
 struct device *dev;struct mipi_dsi_device *dsi;
 const struct s10_panel_link_ops *ops;void *ctx;struct mutex lock;
 struct regulator_bulk_data supplies[3];unsigned enabled_mask;
 bool claimed,acquired,prepared,enabled,fault;
};
static int event[64],count,fail_enable=-1,fail_disable=-1;
static int fail_pre,fail_cold,fail_quiesce,fail_get,fail_enable_display,fail_disable_display;
static void record(int e){assert(count<64);event[count++]=e;}
static int regulator_bulk_get(struct device *d,unsigned n,struct regulator_bulk_data *r){
 (void)d;record(2);if(fail_get)return -EIO; for(unsigned i=0;i<n;i++)r[i].consumer=i;return 0;
}
static void regulator_bulk_free(unsigned n,struct regulator_bulk_data *r){(void)n;(void)r;record(10);}
static int regulator_enable(int x){record(20+x);return x==fail_enable?-EIO:0;}
static int regulator_disable(int x){record(30+x);return x==fail_disable?-EIO:0;}
static int claim(void *x){(void)x;record(1);return 0;}
static int pre(void *x){(void)x;record(3);return fail_pre?-EIO:0;}
static int cold(void *x,struct mipi_dsi_device*d){(void)x;(void)d;record(4);return fail_cold?-EIO:0;}
static int disp_on(void*x){(void)x;record(5);return fail_enable_display?-EIO:0;}
static int disp_off(void*x){(void)x;record(6);return fail_disable_display?-EIO:0;}
static int quiesce(void*x){(void)x;record(7);return fail_quiesce?-EIO:0;}
static void release(void*x){(void)x;record(11);}
static const struct s10_panel_link_ops ops={claim,pre,cold,disp_on,disp_off,quiesce,release};
static struct device dev;
static struct mipi_dsi_device dsi;
static struct s10_panel_review fixture(void){
 count=0;fail_enable=fail_disable=-1;
 fail_pre=fail_cold=fail_quiesce=fail_get=fail_enable_display=fail_disable_display=0;
 return(struct s10_panel_review){.dev=&dev,.dsi=&dsi,.ops=&ops};
}
static void check(const int *x,unsigned n){
 assert((unsigned)count==n);for(unsigned i=0;i<n;i++)assert(x[i]==event[i]);
}
'''
tail=r'''
int main(void){
 assert(s10_panel_modes[0].vbp==15 && s10_panel_modes[0].vfp==3 && s10_panel_modes[0].vsa==1);
 assert(s10_panel_modes[1].slice_width==540 && s10_panel_modes[1].slice_height==40);
 struct s10_panel_review p=fixture();
 p.ops=NULL;assert(s10_prepare(&p)==-EOPNOTSUPP);assert(!count);
 p=fixture();assert(!s10_prepare(&p));assert(p.prepared&&p.enabled_mask==7);
 assert(!s10_prepare(&p));assert(!s10_enable(&p));assert(s10_unprepare(&p)==-EBUSY);
 assert(!s10_disable(&p));assert(!s10_unprepare(&p));assert(!p.claimed&&!p.acquired);
 check((int[]){1,2,3,20,21,22,4,5,6,7,32,31,30,10,11},15);
 for(int i=0;i<3;i++){
  p=fixture();fail_enable=i;assert(s10_prepare(&p)==-EIO);
  assert(!p.claimed&&!p.acquired&&!p.enabled_mask&&!p.fault);
 }
 p=fixture();fail_get=1;assert(s10_prepare(&p)==-EIO);check((int[]){1,2,11},3);
 p=fixture();fail_pre=1;assert(s10_prepare(&p)==-EIO);assert(!p.claimed&&!p.acquired);
 p=fixture();fail_cold=1;assert(s10_prepare(&p)==-EIO);assert(!p.claimed&&!p.acquired);
 p=fixture();fail_cold=fail_quiesce=1;assert(s10_prepare(&p)==-EIO);
 assert(p.fault&&p.claimed&&p.acquired&&p.enabled_mask==7);
 p=fixture();fail_cold=1;fail_disable=1;assert(s10_prepare(&p)==-EIO);
 assert(p.fault&&p.claimed&&p.acquired&&p.enabled_mask==3);
 p=fixture();assert(!s10_prepare(&p));fail_enable_display=1;assert(s10_enable(&p)==-EIO);
 assert(p.fault&&p.enabled_mask==7&&p.claimed);
 p=fixture();assert(!s10_prepare(&p));assert(!s10_enable(&p));fail_disable_display=1;
 assert(s10_disable(&p)==-EIO);assert(p.fault&&p.enabled_mask==7&&p.claimed);
 puts("12 actual lifecycle fixture scenarios PASS (no hardware)");
}
'''
with tempfile.TemporaryDirectory() as d:
 f=Path(d)/"test.c"; f.write_text(head+body+tail)
 exe=Path(d)/"test"
 subprocess.run(["cc","-std=c17","-Wall","-Wextra","-Werror",str(f),"-o",str(exe)],check=True)
 subprocess.run([str(exe)],check=True)
