#!/usr/bin/python3
"""One attempt at a normal per-user Plasma panel layout change. No root calls."""
import hashlib,json,os,pathlib,shutil,stat,subprocess,time
CONFIG_NAMES=('plasmashellrc','plasma-org.kde.plasma.desktop-appletsrc')
QDBUS='/usr/bin/qdbus6'
DBUS=(QDBUS,'org.kde.plasmashell','/PlasmaShell','org.kde.PlasmaShell.evaluateScript')
INVENTORY="print(JSON.stringify({screenCount:screenCount,panels:panels().map(p=>({id:p.id,screen:p.screen,location:p.location,widgetIds:Array.from(p.widgetIds)}))}));"

def sha(data): return hashlib.sha256(data).hexdigest()
def atomic_json(path, value):
    tmp=path.with_suffix('.tmp')
    with tmp.open('x',encoding='utf-8') as f:
        json.dump(value,f,indent=2);f.write('\n');f.flush();os.fsync(f.fileno())
    os.replace(tmp,path)
def read_config(root,state):
    result={}
    for name in CONFIG_NAMES:
        src=root/name
        try: st=src.lstat()
        except FileNotFoundError:
            if name==CONFIG_NAMES[1]: raise RuntimeError('Applet configuration missing')
            result[name]={'exists':False};continue
        if not stat.S_ISREG(st.st_mode) or st.st_uid!=os.getuid(): raise RuntimeError('Unexpected config type/owner')
        data=src.read_bytes()
        if len(data)>4*1024*1024: raise RuntimeError('Unexpected config size')
        dst=state/name
        with dst.open('xb') as f: f.write(data);f.flush();os.fsync(f.fileno())
        os.chmod(dst,stat.S_IMODE(st.st_mode)&0o700)
        result[name]={'exists':True,'sha256':sha(data),'bytes':len(data),'mode':stat.S_IMODE(st.st_mode),'uid':st.st_uid,'gid':st.st_gid}
    return result

def evaluate(script):
    result=subprocess.run((*DBUS,script),check=True,stdout=subprocess.PIPE,stderr=subprocess.PIPE,encoding='utf-8',timeout=10)
    return json.loads(result.stdout.strip())

def wait_inventory():
    for _ in range(20):
        try: return evaluate(INVENTORY)
        except (OSError,ValueError,subprocess.SubprocessError): time.sleep(2)
    raise RuntimeError('Plasma was unavailable; no change attempted')

def run(state,config,script,evaluator=evaluate,inventory=wait_inventory):
    # mkdir is the one-attempt marker. An interruption never triggers another write.
    state.parent.mkdir(parents=True,exist_ok=True)
    try: state.mkdir(mode=0o700)
    except FileExistsError: return 'already-attempted'
    try:
        inv=inventory()
        if inv.get('screenCount')!=1 or len(inv.get('panels',[]))!=1: raise RuntimeError('Unexpected panel layout')
        b=inv['panels'][0]
        if b.get('screen')!=0 or b.get('location')!='bottom': raise RuntimeError('Expected one bottom panel')
        atomic_json(state/'inventory.json',inv)
        atomic_json(state/'backup.json',read_config(config,state))
        # Exactly one mutating call; a timeout is not retried.
        receipt=evaluator(script)
        if receipt.get('previous',{}).get('id')!=b['id'] or receipt.get('previous',{}).get('widgetIds')!=b['widgetIds'] or receipt.get('topId')==b['id']:
            raise RuntimeError('Unexpected receipt; manual inspection required')
        atomic_json(state/'receipt.json',receipt)
        atomic_json(state/'result.json',{'state':'applied','runtime_visual_test':'pending'})
        return 'applied'
    except Exception as e:
        atomic_json(state/'result.json',{'state':'failed-do-not-retry','error':type(e).__name__+': '+str(e)[:250]})
        return 'failed'

if __name__=='__main__':
    if os.getuid()==0: raise SystemExit('Must run as Plasma session user')
    home=pathlib.Path.home(); config=pathlib.Path(os.environ.get('XDG_CONFIG_HOME',home/'.config'))
    state=pathlib.Path(os.environ.get('XDG_STATE_HOME',home/'.local/state'))/'s10-panel-insets-v1'
    script=pathlib.Path(__file__).with_name('apply-panel-insets.js').read_text(encoding='ascii')
    run(state,config,script)
