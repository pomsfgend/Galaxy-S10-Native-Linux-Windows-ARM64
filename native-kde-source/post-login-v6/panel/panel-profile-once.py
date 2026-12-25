#!/usr/bin/python3
"""One user-approved S10 landscape panel test, no loop or new panel."""
import hashlib,json,os,pathlib,stat,subprocess,time
ORIGINAL=[23,24,25,26,27,37,38]
SOURCE_SHA='f61945c1bde95d8e9ce57583459f24c3851ec46bec2bbd3c07fc00cad81b81a6'
QDBUS=('/usr/bin/qdbus6','org.kde.plasmashell','/PlasmaShell','org.kde.PlasmaShell.evaluateScript')
INVENTORY="print(JSON.stringify({screenCount:screenCount,panels:panels().map(p=>({id:Number(p.id),screen:Number(p.screen),location:p.location,lengthMode:p.lengthMode,order:Array.from(p.widgets()).sort((a,b)=>a.index-b.index).map(w=>Number(w.id))}))}));"

def sha(b):return hashlib.sha256(b).hexdigest()
def save(p,x):
 tmp=p.with_suffix('.tmp');
 with tmp.open('x',encoding='utf-8') as f:json.dump(x,f,indent=2);f.write('\n');f.flush();os.fsync(f.fileno())
 os.replace(tmp,p)
def eval_js(js):
 x=subprocess.run((*QDBUS,js),check=True,capture_output=True,text=True,timeout=10)
 return json.loads(x.stdout.strip())
def observe():
 x=subprocess.run(['/usr/bin/kscreen-doctor','-j'],check=True,capture_output=True,text=True,timeout=5)
 d=json.loads(x.stdout);o=[o for o in d['outputs'] if o.get('connected') is True]
 if len(o)!=1:raise ValueError('Expected one connected output')
 o=o[0];m=[m for m in o['modes'] if m['id']==o['currentModeId']]
 if o.get('name')!='Unknown-1' or o.get('rotation')!=8 or float(o.get('scale',0))!=2.25 or o.get('enabled',True) is not True or len(m)!=1 or m[0]['size']!={'width':1440,'height':3040}:raise ValueError('Current output/orientation does not match approved landscape profile')
 return {'output':'Unknown-1','rotation':8,'scale':2.25,'mode':[1440,3040]}
def backup(config,state):
 proof={}
 for n in ('plasmashellrc','plasma-org.kde.plasma.desktop-appletsrc'):
  p=config/n;s=p.lstat()
  if not stat.S_ISREG(s.st_mode) or s.st_uid!=os.getuid() or s.st_size>4*1024*1024:raise ValueError('Unexpected config identity')
  b=p.read_bytes();dest=state/n
  with dest.open('xb') as f:f.write(b);f.flush();os.fsync(f.fileno())
  os.chmod(dest,0o600);assert sha(dest.read_bytes())==sha(b)
  proof[n]={'sha256':sha(b),'bytes':len(b),'mode':stat.S_IMODE(s.st_mode),'uid':s.st_uid,'gid':s.st_gid}
 return proof
def check_receipt(r):
 if r.get('panel')!=22 or r.get('initialRotation')!=8 or r.get('before',{}).get('order')!=ORIGINAL or len(r.get('created',[]))!=4 or len(set(r['created']))!=4 or set(r['created'])&set(ORIGINAL) or set(r.get('desired',[]))!=set(ORIGINAL+r['created']) or len(r['desired'])!=11:raise ValueError('Invalid exact prepared receipt')
def run(state,config,source,evaluate=eval_js,observe_fn=observe,sleep=time.sleep):
 state.parent.mkdir(parents=True,exist_ok=True)
 try:state.mkdir(mode=0o700)
 except FileExistsError:return 'already-attempted'
 stage='preflight';receipt=None
 try:
  # Bounded readiness reads only. Never retry a mutating call.
  for i in range(12):
   try: out=observe_fn(); inv=evaluate(INVENTORY);break
   except (OSError,ValueError,subprocess.SubprocessError):
    if i==11:raise
    sleep(2)
  if inv.get('screenCount')!=1 or inv.get('panels')!=[{'id':22,'screen':0,'location':'bottom','lengthMode':'fill','order':ORIGINAL}]:raise ValueError('Original exact panel changed')
  save(state/'output.json',out);save(state/'inventory.json',inv)
  a=evaluate(source+'\npreflightS10PanelProfile(8);');save(state/'preflight.json',a)
  if a.get('preflightPass') is not True:raise ValueError('Actual applet fit planning rejected')
  save(state/'backup.json',backup(config,state))
  stage='preparing';receipt=evaluate(source+'\nprepareS10PanelProfile(8);');check_receipt(receipt);save(state/'prepared.json',receipt)
  stage='prepared';sleep(2);observe_fn()
  arg=json.dumps(receipt,separators=(',',':'))
  stage='committing';final=evaluate(source+'\ncommitS10PanelProfile('+arg+',8);');check_receipt(final)
  if final.get('initialEdge')!='top':raise ValueError('Unexpected commit receipt')
  receipt=final;save(state/'receipt.json',receipt);stage='committed';arg=json.dumps(receipt,separators=(',',':'))
  sleep(2);a=evaluate(source+'\nauditS10PanelProfile('+arg+',8);');save(state/'audit-first.json',a)
  if a.get('geometryOnlyPass') is not True:
   sleep(2);a=evaluate(source+'\nauditS10PanelProfile('+arg+',8);');save(state/'audit-final.json',a)
  if a.get('geometryOnlyPass') is not True:raise ValueError('Actual layout did not fit')
  save(state/'result.json',{'state':'applied','geometry_pass':True,'visual_test_pending':True});return 'applied'
 except Exception as e:
  result={'state':'failed-no-retry','stage':stage,'error':str(e)[:250]}
  # If an exact receipt exists, use only source-provided bounded rollback/abort.
  # If mutation timed out before receipt or layout diverged, preserve backup and do not guess.
  if receipt is not None:
   try:
    check_receipt(receipt);arg=json.dumps(receipt,separators=(',',':'));inv=evaluate(INVENTORY);panels=inv.get('panels',[])
    if len(panels)!=1 or panels[0].get('id')!=22:raise ValueError('Unexpected current panel')
    p=panels[0];order=p.get('order')
    if order==ORIGINAL and p.get('location')=='bottom':result['rollback']='already-original'
    elif order==receipt['desired']:
     rr=evaluate(source+'\nrollbackS10PanelProfile('+arg+');');result['rollback']='restored' if rr.get('restored') is True else 'unconfirmed'
    elif p.get('location')=='bottom' and sorted(order)==sorted(receipt['desired']) and [i for i in order if i in ORIGINAL]==ORIGINAL:
     rr=evaluate(source+'\nabortPreparedS10PanelProfile('+arg+');');result['rollback']='aborted' if rr.get('aborted') is True else 'unconfirmed'
    else:raise ValueError('Panel changed; use saved scoped backup')
   except Exception as exc:result['rollback']='manual-review';result['rollback_error']=str(exc)[:250]
  save(state/'result.json',result);return 'failed'
if __name__=='__main__':
 if os.getuid()==0 or not os.environ.get('WAYLAND_DISPLAY') or not os.environ.get('DBUS_SESSION_BUS_ADDRESS'):raise SystemExit('Only active owning Plasma Wayland user')
 p=pathlib.Path(__file__).with_name('panel-profile-candidate.js');b=p.read_bytes()
 if sha(b)!=SOURCE_SHA:raise SystemExit('Source identity changed')
 home=pathlib.Path.home();config=pathlib.Path(os.environ.get('XDG_CONFIG_HOME',home/'.config'));state=pathlib.Path(os.environ.get('XDG_STATE_HOME',home/'.local/state'))/'s10-panel-profile-v2-once'
 run(state,config,b.decode('utf-8-sig'))
