import tempfile,pathlib,json
from once import run
with tempfile.TemporaryDirectory() as td:
 p=pathlib.Path(td); config=p/'config'; config.mkdir(); state=p/'state'
 (config/'plasma-org.kde.plasma.desktop-appletsrc').write_text('fixture')
 (config/'plasmashellrc').write_text('panel fixture')
 inv={'screenCount':1,'panels':[{'id':9,'screen':0,'location':'bottom','widgetIds':[1,2]}]}
 calls=[]
 def ev(s): calls.append(s); return {'previous':{'id':9,'widgetIds':[1,2]},'topId':10}
 assert run(state,config,'apply',ev,lambda:inv)=='applied'
 assert run(state,config,'apply',ev,lambda:inv)=='already-attempted'
 assert calls==['apply'] and (state/'plasma-org.kde.plasma.desktop-appletsrc').read_text()=='fixture'
 assert json.loads((state/'result.json').read_text())['state']=='applied'
 def bad(s): calls.append(s); raise TimeoutError('uncertain')
 assert run(p/'failed',config,'apply',bad,lambda:inv)=='failed'
 assert run(p/'failed',config,'apply',bad,lambda:inv)=='already-attempted'
 assert calls==['apply','apply']
 assert run(p/'bad-layout',config,'apply',ev,lambda:{'screenCount':2})=='failed'
 assert calls==['apply','apply']
 print('PASS: backup, apply once, receipt, no retry after failure, wrong layout refused')
