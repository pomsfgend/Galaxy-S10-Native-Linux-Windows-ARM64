# SPDX-License-Identifier: GPL-2.0-only
from pathlib import Path
import tempfile,subprocess
s=Path(__file__).with_name("s10-dsim-phy-review.c").read_text()
body=s[s.index("static int s10_dsim_unwind"):s.index("int s10_dsim_resources_init")]+s[s.index("int s10_dsim_resources_start"):]
head=r'''
#include <stdbool.h>
#include <assert.h>
#include <stdio.h>
#include <errno.h>
#define BIT(i) (1u<<(i))
#define S10_PHY_COUNT 2
struct mutex{int locked;};
static void mutex_lock(struct mutex*m){assert(!m->locked);m->locked=1;}
static void mutex_unlock(struct mutex*m){assert(m->locked);m->locked=0;}
struct clk_bulk_data {int unused;};
struct phy {int index;};
struct s10_dsim_clock_owner {int(*claim)(void*);int(*verify_quiescent)(void*);void(*release)(void*);};
struct s10_dsim_resources {struct mutex lock;const struct s10_dsim_clock_owner*owner;void*ctx;struct clk_bulk_data*clks;int nclks;struct phy*phys[S10_PHY_COUNT];unsigned inited_mask,powered_mask;bool clocks_on,claimed,fault;};
static int events[32],count,fail=-1,busy,claimed;
static void record(int e){assert(count<32);events[count++]=e;}
static int claim(void*ctx){(void)ctx;record(1);if(fail==1)return -EIO;claimed=1;return 0;}
static int quiesce(void*ctx){(void)ctx;record(2);return busy?-EBUSY:0;}
static void release(void*ctx){(void)ctx;record(9);claimed=0;}
static int clk_bulk_prepare_enable(int n,struct clk_bulk_data*c){(void)n;(void)c;record(3);return fail==3?-EIO:0;}
static void clk_bulk_disable_unprepare(int n,struct clk_bulk_data*c){(void)n;(void)c;record(8);}
static int phy_init(struct phy*p){int e=10+p->index;record(e);return fail==e?-EIO:0;}
static int phy_power_on(struct phy*p){int e=20+p->index;record(e);return fail==e?-EIO:0;}
static int phy_power_off(struct phy*p){int e=30+p->index;record(e);return fail==e?-EIO:0;}
static int phy_exit(struct phy*p){int e=40+p->index;record(e);return fail==e?-EIO:0;}
static const struct s10_dsim_clock_owner owner={claim,quiesce,release};
static struct phy p0={0},p1={1};
static struct clk_bulk_data clocks;
static struct s10_dsim_resources fixture(void){count=0;fail=-1;busy=0;claimed=0;return(struct s10_dsim_resources){.owner=&owner,.clks=&clocks,.nclks=1,.phys={&p0,&p1}};}
static void check(const int*x,unsigned n){assert((unsigned)count==n);for(unsigned i=0;i<n;i++)assert(x[i]==events[i]);}
'''
tail=r'''
int main(void){
 struct s10_dsim_resources r=fixture();
 assert(!s10_dsim_resources_start(&r));assert(r.claimed&&r.clocks_on&&r.inited_mask==3&&r.powered_mask==3);
 assert(s10_dsim_resources_start(&r)==-EBUSY);
 assert(!s10_dsim_resources_stop(&r));assert(!claimed&&!r.clocks_on&&!r.inited_mask&&!r.powered_mask);
 check((int[]){1,3,10,20,11,21,2,31,41,30,40,8,9},13);
 for(int i=0;i<6;i++){
  int fails[]={1,3,10,20,11,21};r=fixture();fail=fails[i];assert(s10_dsim_resources_start(&r)==-EIO);
  assert(!claimed&&!r.clocks_on&&!r.inited_mask&&!r.powered_mask&&!r.fault);
 }
 r=fixture();assert(!s10_dsim_resources_start(&r));busy=1;assert(s10_dsim_resources_stop(&r)==-EBUSY);
 assert(r.claimed&&r.clocks_on&&r.powered_mask==3);
 for(int i=0;i<4;i++){
  int fails[]={31,41,30,40};r=fixture();assert(!s10_dsim_resources_start(&r));fail=fails[i];
  assert(s10_dsim_resources_stop(&r)==-EIO&&r.fault&&r.claimed&&r.clocks_on);
 }
 puts("12 exact DSIM consumer fixture scenarios PASS (mock clocks and PHYs)");
}
'''
with tempfile.TemporaryDirectory() as d:
 p=Path(d)/"test.c";p.write_text(head+body+tail);exe=Path(d)/"test"
 subprocess.run(["cc","-std=c17","-Wall","-Wextra","-Werror",str(p),"-o",str(exe)],check=True)
 subprocess.run([str(exe)],check=True)
