# SPDX-License-Identifier: GPL-2.0-only
from pathlib import Path
import difflib, re, subprocess, tempfile, sys
p=Path(__file__).parent
src=Path(sys.argv[1])/"drivers/mfd/sec-common.c"
old=src.read_text()
new=old
for name in ("suspend","resume"):
    pat=f"static int sec_pmic_{name}(struct device *dev)\n{{\n\tstruct sec_pmic_dev *sec_pmic = dev_get_drvdata(dev);\n"
    assert new.count(pat)==1
    new=new.replace(pat,pat+"\n\t/* S2DOS05 has no regmap IRQ chip (see sec_irq_init). */\n\tif (sec_pmic->device_type == S2DOS05)\n\t\treturn 0;\n")
patch="".join(difflib.unified_diff(old.splitlines(True),new.splitlines(True),fromfile="a/drivers/mfd/sec-common.c",tofile="b/drivers/mfd/sec-common.c"))
(p/"0001-s2dos05-no-irq-sleep-review.patch").write_text(patch)
# Compile the actual two patched function bodies against a small host fixture.
bodies=[]
for name in ("suspend","resume"):
    a=new.index(f"static int sec_pmic_{name}(")
    b=new.index("\n}",a)+2
    bodies.append(new[a:b])
h=r'''
#include <assert.h>
#include <stdio.h>
#define S2DOS05 1
struct sec_pmic_dev { int device_type, irq; };
struct device { struct sec_pmic_dev *data; int wake; };
static struct sec_pmic_dev *dev_get_drvdata(struct device *d) {return d->data;}
static int device_may_wakeup(struct device *d) {return d->wake;}
static int en_wake,dis_wake,en,dis;
static void enable_irq_wake(int x){assert(x==12);en_wake++;}
static void disable_irq_wake(int x){assert(x==12);dis_wake++;}
static void enable_irq(int x){assert(x==12);en++;}
static void disable_irq(int x){assert(x==12);dis++;}
'''
t=r'''
int main(void){
 struct sec_pmic_dev p={S2DOS05,0};struct device d={&p,0};
 assert(!sec_pmic_suspend(&d));assert(!sec_pmic_resume(&d));
 d.wake=1;assert(!sec_pmic_suspend(&d));assert(!sec_pmic_resume(&d));
 assert(!en_wake&&!dis_wake&&!en&&!dis);
 p.device_type=2;p.irq=12;d.wake=0;
 assert(!sec_pmic_suspend(&d));assert(!sec_pmic_resume(&d));
 assert(!en_wake&&!dis_wake&&en==1&&dis==1);
 d.wake=1;assert(!sec_pmic_suspend(&d));assert(!sec_pmic_resume(&d));
 assert(en_wake==1&&dis_wake==1&&en==2&&dis==2);
 puts("8 actual patched suspend/resume callback invocations PASS (host fixture)");
}
'''
with tempfile.TemporaryDirectory() as d:
    f=Path(d)/"test.c"; f.write_text(h+"\n".join(bodies)+t)
    exe=Path(d)/"test"
    subprocess.run(["cc","-Wall","-Wextra","-Werror","-std=c17",str(f),"-o",str(exe)],check=True)
    subprocess.run([str(exe)],check=True)
    # Verify patch applies exactly to isolated source, no original file changes.
    tree=Path(d)/"drivers/mfd";tree.mkdir(parents=True)
    (tree/"sec-common.c").write_text(old)
    subprocess.run(["patch","--dry-run","-p1","-i",str(p/"0001-s2dos05-no-irq-sleep-review.patch")],cwd=d,check=True)
    subprocess.run(["patch","-p1","-i",str(p/"0001-s2dos05-no-irq-sleep-review.patch")],cwd=d,check=True)
    assert (tree/"sec-common.c").read_text()==new
