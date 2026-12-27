# SPDX-License-Identifier: GPL-2.0-only
from pathlib import Path
import tempfile,subprocess
s=Path(__file__).with_name("s10-dsim-phy-review.c").read_text()
body=s[s.index("#define S10_PHY_ACTIVE"):s.index("static int s10_phy_init")]
head=r'''
#include <stdbool.h>
#include <assert.h>
#include <stdio.h>
#include <errno.h>
#define BIT(i) (1u<<(i))
enum s10_phy_role {S10_PHY_M4S0,S10_PHY_M4S4_TOP,S10_PHY_COUNT};
struct regmap {unsigned int v[2];int read_error,write_error,ignore_write,reads,writes;};
struct s10_phy_gate_owner{int(*claim_cold)(void*,enum s10_phy_role);int(*verify_quiescent)(void*,enum s10_phy_role);void(*release)(void*,enum s10_phy_role);};
struct s10_phy_gate {struct regmap*pmu;const struct s10_phy_gate_owner*owner;void*ctx;enum s10_phy_role role;bool claimed,powered,fault;};
struct fixture{struct regmap map;int claim_error,busy,claims,releases;};
static int ix(unsigned int reg){assert(reg==0x0710||reg==0x070c);return reg==0x070c;}
static int regmap_read(struct regmap*m,unsigned int reg,unsigned int*v){m->reads++;if(m->read_error)return -EIO;*v=m->v[ix(reg)];return 0;}
static int regmap_update_bits(struct regmap*m,unsigned int reg,unsigned int mask,unsigned int val){m->writes++;assert(mask==1);if(m->write_error)return -EIO;if(!m->ignore_write)m->v[ix(reg)]=(m->v[ix(reg)]&~mask)|(val&mask);return 0;}
static int claim(void*ctx,enum s10_phy_role r){struct fixture*f=ctx;(void)r;f->claims++;return f->claim_error;}
static int quiesce(void*ctx,enum s10_phy_role r){struct fixture*f=ctx;(void)r;return f->busy?-EBUSY:0;}
static void release(void*ctx,enum s10_phy_role r){struct fixture*f=ctx;(void)r;f->releases++;}
static const struct s10_phy_gate_owner owner={claim,quiesce,release};
static struct s10_phy_gate setup(struct fixture*f,enum s10_phy_role role){*f=(struct fixture){0};return(struct s10_phy_gate){.pmu=&f->map,.owner=&owner,.ctx=f,.role=role};}
'''
tail=r'''
int main(void){
 struct fixture f;struct s10_phy_gate g=setup(&f,S10_PHY_M4S0);
 g.owner=NULL;assert(s10_gate_claim(&g)==-EOPNOTSUPP&&!f.map.writes);
 for(int i=0;i<2;i++){
  g=setup(&f,i);f.map.v[i]=2;
  assert(!s10_gate_claim(&g));assert(!s10_gate_on(&g));assert(f.map.v[i]==3&&f.map.v[1-i]==0);
  assert(!s10_gate_on(&g)&&f.map.writes==1);
  assert(s10_gate_release(&g)==-EBUSY);
  f.busy=1;assert(s10_gate_off(&g)==-EBUSY&&g.powered&&f.map.writes==1);
  f.busy=0;assert(!s10_gate_off(&g)&&f.map.v[i]==2);
  assert(!s10_gate_release(&g)&&f.releases==1);
 }
 g=setup(&f,0);f.map.v[0]=1;assert(s10_gate_claim(&g)==-EBUSY&&!f.map.writes&&f.releases==1);
 g=setup(&f,0);f.claim_error=-EBUSY;assert(s10_gate_claim(&g)==-EBUSY&&!f.map.reads);
 g=setup(&f,0);f.map.read_error=1;assert(s10_gate_claim(&g)==-EIO&&!f.map.writes&&f.releases==1);
 g=setup(&f,0);assert(!s10_gate_claim(&g));f.map.write_error=1;assert(s10_gate_on(&g)==-EIO&&g.fault&&g.claimed);
 assert(s10_gate_release(&g)==-EIO);
 g=setup(&f,1);assert(!s10_gate_claim(&g));f.map.ignore_write=1;assert(s10_gate_on(&g)==-EIO&&g.fault);
 g=setup(&f,1);assert(!s10_gate_claim(&g));assert(!s10_gate_on(&g));f.map.write_error=1;
 assert(s10_gate_off(&g)==-EIO&&g.fault&&g.powered&&g.claimed);
 puts("9 exact gate fixture scenarios PASS (mock regmap only)");
}
'''
with tempfile.TemporaryDirectory() as d:
 p=Path(d)/"test.c";p.write_text(head+body+tail);exe=Path(d)/"test"
 subprocess.run(["cc","-std=c17","-Wall","-Wextra","-Werror",str(p),"-o",str(exe)],check=True)
 subprocess.run([str(exe)],check=True)
