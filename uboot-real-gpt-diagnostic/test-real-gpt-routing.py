# Host-only model checks: GPT command parser radices and diagnostic routing.
assert int('37',0)==37
assert int('25',16)==37
assert int('37',16)!=37
assert int('31',0)==31

def step(count,last_ocs,last_cmd,ocs,opcode,mux=True,console=True):
    changed=last_ocs!=ocs or last_cmd!=opcode
    count=min(0xffffffff,count+1)
    screen=(not mux) or (not console) or changed or not(count & (count-1))
    return count,ocs,opcode,screen
c=last=opcode=0; visible=[]
for i in range(1,65):
    c,last,opcode,screen=step(c,last,opcode,7,0x12)
    if screen: visible.append(c)
assert c==64 and visible==[1,2,4,8,16,32,64]
assert step(9,7,0x12,7,0x28)==(10,7,0x28,True)
assert step(9,7,0x12,5,0x12)==(10,5,0x12,True)
assert step(8,7,0x12,7,0x12,False,True)==(9,7,0x12,True)
assert step(8,7,0x12,7,0x12,True,False)==(9,7,0x12,True)
assert step(0xffffffff,7,0x12,7,0x12)==(0xffffffff,7,0x12,False)
print('PASS: 10 host-only radix/counter model assertions (not UFS hardware or filesystem proof).')
