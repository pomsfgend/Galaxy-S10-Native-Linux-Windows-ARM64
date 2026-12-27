# SPDX-License-Identifier: GPL-2.0-only
from pathlib import Path
import tempfile,subprocess
s=Path(__file__).with_name("s10-dsim-reset-review.c").read_text()
body=s[s.index("#define S10_DPU_PHY_CON"):s.index("static int s10_rc_assert")]
head=r'''
#include <stdbool.h>
#include <assert.h>
#include <stdio.h>
#include <errno.h>
#define BIT(i) (1u<<(i))
struct regmap {unsigned int v;int reads,writes,read_error,write_error,ignore_write;};
struct s10_dsim_reset_owner{int(*verify_transition)(void*,bool);int(*verify_status)(void*);};
struct s10_dsim_reset_review{struct regmap*map;const struct s10_dsim_reset_owner*owner;void*ctx;bool fault;};
static int regmap_read(struct regmap*m,unsigned int off,unsigned int*v){assert(off==0x1008);m->reads++;if(m->read_error)return -EIO;*v=m->v;return 0;}
static int regmap_update_bits(struct regmap*m,unsigned int off,unsigned int mask,unsigned int val){assert(off==0x1008&&mask==2);m->writes++;if(m->write_error)return -EIO;if(!m->ignore_write)m->v=(m->v&~mask)|(val&mask);return 0;}
struct fixture{struct regmap map;int error;};
static int verify(void*x,bool a){(void)a;return ((struct fixture*)x)->error;}
static int status(void*x){return ((struct fixture*)x)->error;}
static const struct s10_dsim_reset_owner ops={verify,status};
static struct s10_dsim_reset_review setup(struct fixture*f){*f=(struct fixture){.map={.v=0xdeadbef3}};return(struct s10_dsim_reset_review){.map=&f->map,.owner=&ops,.ctx=f};}
'''
tail=r'''
int main(void){
 struct fixture f;struct s10_dsim_reset_review r=setup(&f);
 unsigned int other=f.map.v&~2u;
 assert(s10_reset_status(&r)==0);
 assert(!s10_reset_change(&r,true)&&s10_reset_status(&r)==1&&(f.map.v&~2u)==other);
 assert(!s10_reset_change(&r,false)&&s10_reset_status(&r)==0&&(f.map.v&~2u)==other);
 r=setup(&f);r.owner=NULL;assert(s10_reset_change(&r,true)==-EOPNOTSUPP&&!f.map.writes);
 r=setup(&f);f.error=-EBUSY;assert(s10_reset_change(&r,true)==-EBUSY&&!f.map.writes);
 r=setup(&f);f.error=-EBUSY;assert(s10_reset_status(&r)==-EBUSY&&!f.map.reads);
 r=setup(&f);f.map.write_error=1;assert(s10_reset_change(&r,true)==-EIO&&r.fault);
 r=setup(&f);f.map.read_error=1;assert(s10_reset_change(&r,true)==-EIO&&r.fault);
 r=setup(&f);f.map.ignore_write=1;assert(s10_reset_change(&r,true)==-EIO&&r.fault);
 assert(s10_reset_change(&r,false)==-EIO&&f.map.writes==1);
 puts("8 bounded reset fixture scenarios PASS (mock syscon, no device)");
}
'''
with tempfile.TemporaryDirectory() as d:
 p=Path(d)/"test.c";p.write_text(head+body+tail);exe=Path(d)/"test"
 subprocess.run(["cc","-std=c17","-Wall","-Wextra","-Werror",str(p),"-o",str(exe)],check=True)
 subprocess.run([str(exe)],check=True)
