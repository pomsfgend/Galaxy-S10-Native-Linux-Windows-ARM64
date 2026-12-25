from pathlib import Path
# Pure diagnostic counter model (not UFS hardware or compiled firmware).
def step(count,last,ocs,mux=True,console=True):
    changed=last!=ocs
    count=min(0xffffffff,count+1)
    screen=(not mux) or (not console) or changed or not(count & (count-1))
    return count,ocs,screen
c=last=0; visible=[]
for i in range(1,65):
    c,last,screen=step(c,last,7)
    if screen: visible.append(c)
assert c==64 and visible==[1,2,4,8,16,32,64]
assert step(9,7,5)==(10,5,True)
assert step(8,7,7,False,True)==(9,7,True)
assert step(8,7,7,True,False)==(9,7,True)
assert step(0xfffffffe,7,7)==(0xffffffff,7,False)
assert step(0xffffffff,7,7)==(0xffffffff,7,False)
print('PASS: 6 host-only diagnostic routing/counter cases, exact error semantics retained by source review; no firmware compile or hardware test.')
