# SPDX-License-Identifier: GPL-2.0-only
import hashlib, json, pathlib, shutil, struct, subprocess, sys
base=pathlib.Path(sys.argv[1]);out=pathlib.Path(sys.argv[2]);root=out.parent
sha=lambda p: hashlib.sha256(p.read_bytes()).hexdigest()
def parse(p):
    data=p.read_bytes()
    magic,total,off,strings,_,_,_,_,strsize,ssize=struct.unpack_from('>10I',data)
    assert magic==0xd00dfeed and total<=len(data)
    stack=[]; tree={}
    align=lambda x:(x+3)&~3
    x=off
    while x<off+ssize:
        token=struct.unpack_from('>I',data,x)[0];x+=4
        if token==1:
            end=data.index(b'\0',x);stack.append(data[x:end].decode());x=align(end+1)
            tree['/'.join(stack) or '/']={}
        elif token==2:stack.pop()
        elif token==3:
            size,so=struct.unpack_from('>2I',data,x);x+=8
            end=data.index(b'\0',strings+so);name=data[strings+so:end].decode()
            tree['/'.join(stack) or '/'][name]=data[x:x+size];x=align(x+size)
        elif token==4:continue
        elif token==9:break
        else:raise ValueError(token)
    return tree
def matching(tree,tail):
    found=[k for k in tree if k.endswith(tail)]
    assert len(found)==1,(tail,found)
    return found[0]
def run(*a):subprocess.run(a,check=True)
def s(node,key,*values):run('fdtput','-t','s',str(out),node,key,*values)
def u(node,key,*values):run('fdtput','-t','x',str(out),node,key,*[format(v,'x') for v in values])
num=lambda v:int.from_bytes(v,'big')
before=sha(base)
assert before=='8bc093da4b3cc85420205954e7abd832ddaa69648f5b15023f85e746c0469b79'
original=parse(base)
assert b'samsung,beyond1lte\0' in original['/']['compatible']
pmic=matching(original,'/pmic-1')
codec=matching(original,'/codec@0')
assert original[pmic]['compatible']==b'samsung,s2mps19-pmic\0'
assert original[codec]['compatible']==b'cirrus,cs47l93\0'
assert 'clocks' not in original[codec] and 'clock-names' not in original[codec]
clock=pmic+'/clocks'
assert clock not in original
maxph=max(num(v['phandle']) for v in original.values() if 'phandle' in v)
assert maxph<0xffffff00
shutil.copyfile(base,out)
run('fdtput','-c',str(out),clock)
s(clock,'compatible','samsung,s2mps19-clk')
u(clock,'#clock-cells',1)
s(clock,'clock-output-names','s2mps19_ap','s2mps19_cp','s2mps19_bt')
u(clock,'phandle',maxph+1)
# exact upstream S2MPS11_CLK_BT constant; normal CCF provider reference only
u(codec,'clocks',maxph+1,2)
s(codec,'clock-names','mclk2')
after=parse(out)
assert set(after)-set(original)=={clock}
assert set(original)-set(after)==set()
for node in original:
    if node==codec:
        assert {k:v for k,v in after[node].items() if k not in ('clocks','clock-names')}==original[node]
        assert after[node]['clocks']==struct.pack('>II',maxph+1,2)
        assert after[node]['clock-names']==b'mclk2\0'
    else:assert after[node]==original[node],node
dts=root/'G973F-R3-MCLK2-REVIEW.dts'
roundtrip=root/'G973F-R3-MCLK2-REVIEW-roundtrip.dtb'
run('dtc','-q','-I','dtb','-O','dts','-o',str(dts),str(out))
run('dtc','-q','-I','dts','-O','dtb','-o',str(roundtrip),str(dts))
assert parse(roundtrip)==after
assert sha(base)==before
receipt={'pass':True,'exact_g973f':True,'baseline_sha256':before,'baseline_unchanged':True,'candidate_sha256':sha(out),'candidate_bytes':out.stat().st_size,'original_node_count':len(original),'retained_unchanged_nodes':len(original)-1,'new_provider_node_count':1,'changed_codec_properties':2,'roundtrip_tree_identical':True,'kernel_integration_verified_by_this_tool':False,'candidate_not_admitted':True,'hardwareReady':False}
(root/'mclk2-dtb-structural-proof.json').write_text(json.dumps(receipt,indent=2)+'\n')
dts.unlink();roundtrip.unlink()
print(json.dumps(receipt,indent=2))