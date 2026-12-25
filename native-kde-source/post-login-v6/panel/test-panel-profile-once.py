import importlib.util,pathlib,tempfile,json
p=pathlib.Path(__file__).parent
spec=importlib.util.spec_from_file_location('once',p/'panel-profile-once.py');m=importlib.util.module_from_spec(spec);spec.loader.exec_module(m)
orig=m.ORIGINAL; created=[51,52,53,54]; desired=[51,23,24,52,25,53,26,27,37,38,54]
def do_case(audit_pass):
 with tempfile.TemporaryDirectory() as t:
  root=pathlib.Path(t); cfg=root/'config';cfg.mkdir();state=root/'state'
  for n in ('plasmashellrc','plasma-org.kde.plasma.desktop-appletsrc'):(cfg/n).write_text('baseline')
  current={'id':22,'screen':0,'location':'bottom','lengthMode':'fill','order':orig[:]};calls=[]
  receipt={'panel':22,'initialRotation':8,'before':{'order':orig},'created':created,'desired':desired}
  def evaluate(js):
   calls.append(js)
   if 'preflightS10PanelProfile(8)' in js:return {'preflightPass':True}
   if 'prepareS10PanelProfile(8)' in js:current['order']=orig+created;return receipt.copy()
   if 'commitS10PanelProfile(' in js:current['order']=desired;current['location']='top';return dict(receipt,initialEdge='top')
   if 'auditS10PanelProfile(' in js:return {'geometryOnlyPass':audit_pass}
   if 'rollbackS10PanelProfile(' in js:current['order']=orig;current['location']='bottom';return {'restored':True}
   return {'screenCount':1,'panels':[dict(current)]}
  status=m.run(state,cfg,'//mock',evaluate,lambda:{'rotation':8},lambda n:None)
  r=json.loads((state/'result.json').read_text())
  assert (status=='applied')==audit_pass,r
  assert (current['location']=='top')==audit_pass
  if not audit_pass:assert r['rollback']=='restored'
  assert m.run(state,cfg,'//mock',evaluate,lambda:{'rotation':8},lambda n:None)=='already-attempted'
for mode in (True,False):do_case(mode)
print('PASS one-shot apply and failed fit rollback; no repeat')
