from dataclasses import replace
from contract_model import Facts,Region,Phase,validate
r=('assigned-controller','assigned-phy','assigned-power','assigned-interrupt','assigned-resource')
a=Facts(1,Phase.OS_ACTIVE,r,(),True,True,True,True,True,True)
def yes(f): assert validate(f,r,1)
def no(f): assert not validate(f,r,1)
yes(a)
for k,v in [('epoch',2),('queue_drained',False),('dma_stopped',False),('firmware_released',False),('os_queues_fresh',False),('owner_verified',False),('resource_provider_verified',False),('assigned_resources',r[:-1]),('assigned_resources',r+(r[0],)),('firmware_regions',(Region('firmware-owned',4096,True),))]:
    no(replace(a,**{k:v}))
q=replace(a,phase=Phase.FIRMWARE_QUIESCENT,firmware_regions=(Region('firmware-reserved',4096,True),),firmware_released=False,os_queues_fresh=False,owner_verified=False)
yes(q)
no(replace(q,firmware_regions=(Region('firmware-reserved',4096,False),)))
no(replace(q,firmware_regions=(Region('firmware-reserved',4096,True),Region('firmware-reserved',4096,True))))
no(replace(q,dma_stopped=False))
yes(replace(a,phase=Phase.OS_DISCOVERY,os_queues_fresh=False,owner_verified=False))
no(replace(a,phase=Phase.OS_DISCOVERY))
yes(replace(a,phase=Phase.RELEASED,os_queues_fresh=False,owner_verified=False))
print('PASS: 18 abstract observations; no physical owner evidence')
