#!/usr/bin/env python3
"""Scoped reversible KDE performance preset, active user's session only."""
import argparse, datetime, hashlib, json, os, pathlib, re, shutil, stat, subprocess, sys, tempfile, time

TARGETS={'animation':('kdeglobals','KDE','AnimationDurationFactor','1','0.5'),'blur':('kwinrc','Plugins','blurEnabled','true','false')}

def check(ok,msg):
    if not ok: raise RuntimeError(msg)

def digest(p):
    p=pathlib.Path(p);check(not p.is_symlink() and p.is_file(),'config is not an ordinary file');return hashlib.sha256(p.read_bytes()).hexdigest()

def state(p):
    if not p.exists() and not p.is_symlink():return {'present':False,'sha256':None}
    return {'present':True,'sha256':digest(p),'mode':stat.S_IMODE(p.stat().st_mode)}

def atomic_json(path,obj):
    fd,tmp=tempfile.mkstemp(prefix='.receipt-',dir=path.parent);os.close(fd);tmp=pathlib.Path(tmp)
    with tmp.open('w') as f:json.dump(obj,f,indent=2);f.write('\n');f.flush();os.fsync(f.fileno())
    os.chmod(tmp,0o600);os.replace(tmp,path)

class Session:
    def run(self,args,timeout=8):
        r=subprocess.run(args,capture_output=True,text=True,timeout=timeout,check=True);return r.stdout.strip()
    def read(self,t):
        file,group,key,default,_=t
        return self.run(['kreadconfig6','--file',file,'--group',group,'--key',key,'--default',default])
    def write(self,t):
        file,group,key,_,value=t
        args=['kwriteconfig6','--notify','--file',file,'--group',group,'--key',key]
        if key=='blurEnabled':args+=['--type','bool']
        self.run(args+[value])
    def effects(self):
        loaded=self.run(['qdbus6','org.kde.KWin','/Effects','org.kde.kwin.Effects.isEffectLoaded','blur']).lower()
        check(loaded in ('true','false'),'unexpected KWin effect state')
        active=self.run(['qdbus6','org.kde.KWin','/Effects','org.kde.kwin.Effects.activeEffects']).splitlines()
        return {'blurLoaded':loaded=='true','blurActive':'blur' in [x.strip() for x in active]}
    def reload(self):
        self.run(['qdbus6','org.kde.KWin','/KWin','org.kde.KWin.reconfigure'])
    def support(self):
        text=self.run(['qdbus6','org.kde.KWin','/KWin','org.kde.KWin.supportInformation'])
        wanted=re.compile(r'^\s*(KWin version|Compositing Type|OpenGL vendor string|OpenGL renderer string|OpenGL version string|OpenGL platform interface|OpenGL shading language version string|Graphics driver|Direct rendering|Driver version|GPU class|EGL version|Platform):',re.I)
        return [x.strip() for x in text.splitlines() if wanted.match(x)]
    def screens(self):
        if shutil.which('kscreen-doctor') is None:return ['kscreen-doctor unavailable']
        text=self.run(['kscreen-doctor','-o']);wanted=re.compile(r'^\s*(Modes:|Custom modes:|Geometry:|Scale:|Rotation:|Vrr:|HDR:)')
        return [x.strip() for x in text.splitlines() if wanted.match(x)]

def cpu_sample(path=pathlib.Path('/proc/stat')):
    line=path.read_text().splitlines()[0].split();check(line[0]=='cpu' and len(line)>=9,'invalid CPU counters')
    vals=[int(x) for x in line[1:9]];return {'total':sum(vals),'idle':vals[3],'iowait':vals[4]}

def cpu_delta(a,b):
    dt=b['total']-a['total'];idle=b['idle']-a['idle'];io=b['iowait']-a['iowait']
    if dt<=0 or idle<0 or io<0 or idle+io>dt:return None
    return {'busyPercent':round(100*(dt-idle-io)/dt,1),'iowaitPercent':round(100*io/dt,1)}

def read_text(path):
    try:return path.read_text().strip()[:256]
    except (OSError,ValueError):return None

def frequency_snapshot():
    result={'cpuPolicies':{},'devfreq':{}}
    for p in sorted(pathlib.Path('/sys/devices/system/cpu/cpufreq').glob('policy*')):
        result['cpuPolicies'][p.name]={name:read_text(p/name) for name in ('scaling_cur_freq','scaling_driver','scaling_governor')}
    for p in sorted(pathlib.Path('/sys/class/devfreq').glob('*')):
        result['devfreq'][p.name]={name:read_text(p/name) for name in ('name','cur_freq','governor','available_frequencies')}
    return result

def measure(session,seconds=3):
    start=cpu_sample();freq_start=frequency_snapshot();time.sleep(seconds);end=cpu_sample();freq_end=frequency_snapshot()
    mem={}
    for line in pathlib.Path('/proc/meminfo').read_text().splitlines():
        key,_,value=line.partition(':')
        if key in ('MemTotal','MemAvailable','SwapTotal','SwapFree'):mem[key]=value.strip()
    return {'intervalSeconds':seconds,'cpu':cpu_delta(start,end),'frequencyStart':freq_start,'frequencyEnd':freq_end,'memory':mem,'loadavg':read_text(pathlib.Path('/proc/loadavg')),'renderer':session.support(),'outputs':session.screens(),'effects':session.effects(),'configuration':{k:session.read(t) for k,t in TARGETS.items()},'fps':'not measured; no stress workload'}

def snapshot(config,backup,session):
    config=pathlib.Path(config);backup=pathlib.Path(backup);check(config.is_dir() and not config.is_symlink(),'invalid user config directory');check(not backup.exists() and not backup.is_symlink(),'new backup directory required');backup.mkdir(parents=True,mode=0o700);os.chmod(backup,0o700)
    effect=session.effects();values={k:session.read(t) for k,t in TARGETS.items()}
    try: current=float(values['animation'])
    except ValueError: raise RuntimeError('invalid current animation factor')
    check(current>=0,'invalid animation factor')
    changes=[]
    if current>0.5:changes.append('animation')
    # Only disable if KWin confirms both loaded and active. Blur is active
    # in the exact source when valid and the screen is unlocked.
    if effect['blurLoaded'] and effect['blurActive'] and values['blur'].lower() not in ('false','0'):changes.append('blur')
    rec={'schema':1,'stage':'prepared','originalValues':values,'effectsBefore':effect,'changes':{},'scope':'only named KDE keys; no scale, mode, input, service, thermal or clock writes'}
    for key in changes:
        name=TARGETS[key][0];p=config/name;original=state(p)
        if original['present']:shutil.copyfile(p,backup/(name+'.original'));os.chmod(backup/(name+'.original'),0o600);check(digest(backup/(name+'.original'))==original['sha256'],'backup mismatch')
        rec['changes'][key]={'file':name,'original':original,'after':None}
    atomic_json(backup/'receipt.json',rec);return rec

def apply(config,backup,session):
    config=pathlib.Path(config);backup=pathlib.Path(backup);rec=snapshot(config,backup,session)
    rec['stage']='applying';atomic_json(backup/'receipt.json',rec)
    try:
        for key,entry in rec['changes'].items():
            t=TARGETS[key];p=config/entry['file'];check(state(p)==entry['original'],'config changed concurrently before apply')
            session.write(t);value=session.read(t);check(value.lower()==t[-1].lower(),'written key readback mismatch')
            entry['after']=state(p);entry['valueReadback']=value;atomic_json(backup/'receipt.json',rec)
        if rec['changes']:
            session.reload();time.sleep(1)
        rec['effectsAfter']=session.effects();rec['finalValues']={k:session.read(t) for k,t in TARGETS.items()}
    except Exception:
        rec['stage']='apply-failed';atomic_json(backup/'receipt.json',rec);raise
    rec['runtimeBlurDisabled']=('blur' not in rec['changes'] or not rec['effectsAfter']['blurLoaded'])
    rec['stage']='applied' if rec['runtimeBlurDisabled'] else 'configured-runtime-not-confirmed'
    atomic_json(backup/'receipt.json',rec);return rec

def rollback(config,backup,session):
    config=pathlib.Path(config);backup=pathlib.Path(backup);check(backup.is_dir() and not backup.is_symlink(),'invalid backup directory')
    rec=json.loads((backup/'receipt.json').read_text());check(rec.get('schema')==1 and rec.get('stage') in ('applied','configured-runtime-not-confirmed','apply-failed'),'no applicable receipt')
    for key,e in rec['changes'].items():
        check(key in TARGETS and e['file']==TARGETS[key][0],'invalid rollback target')
        p=config/e['file']
        if e['after'] is None:
            check(state(p)==e['original'],'unverified partial change; manual review required');continue
        check(state(p)==e['after'],'config modified after preset; do not overwrite unrelated changes')
        if e['original']['present']:check(digest(backup/(e['file']+'.original'))==e['original']['sha256'],'backup damaged')
    for key,e in rec['changes'].items():
        if e['after'] is None:continue
        p=config/e['file']
        if e['original']['present']:
            fd,tmp=tempfile.mkstemp(prefix='.g973f-rollback-',dir=config);os.close(fd);tmp=pathlib.Path(tmp)
            shutil.copyfile(backup/(e['file']+'.original'),tmp);os.chmod(tmp,e['original']['mode']);os.replace(tmp,p)
        else:
            # Exact file created by our preset only; state checked above.
            p.unlink()
        check(state(p)==e['original'],'rollback readback mismatch')
    if rec['changes']:session.reload()
    rec['stage']='rolled-back';atomic_json(backup/'receipt.json',rec);return rec

def main():
    p=argparse.ArgumentParser(description=__doc__);mode=p.add_mutually_exclusive_group();mode.add_argument('--apply',action='store_true');mode.add_argument('--rollback',type=pathlib.Path);a=p.parse_args()
    check(os.geteuid()!=0,'run as the logged-in non-root Plasma user, never root');check(all(shutil.which(x) for x in ('qdbus6','kreadconfig6','kwriteconfig6')),'normal KDE CLI tools unavailable')
    session=Session();check(session.support(),'active KWin session unavailable; do not guess session')
    config=pathlib.Path(os.environ.get('XDG_CONFIG_HOME',str(pathlib.Path.home()/'.config')))
    base=pathlib.Path(os.environ.get('XDG_STATE_HOME',str(pathlib.Path.home()/'.local/state')))/'g973f-kde-performance'
    if a.apply:
        stamp=datetime.datetime.now().strftime('%Y%m%d-%H%M%S-%f');backup=base/stamp
        before=measure(session);rec=apply(config,backup,session);after=measure(session);atomic_json(backup/'baseline-before.json',before);atomic_json(backup/'baseline-after.json',after)
        print(json.dumps({'stage':rec['stage'],'changes':list(rec['changes']),'originalValues':rec['originalValues'],'finalValues':rec['finalValues'],'effectsBefore':rec['effectsBefore'],'effectsAfter':rec['effectsAfter'],'backup':str(backup),'before':before,'after':after},indent=2))
    elif a.rollback:
        check(a.rollback.resolve().is_relative_to(base.resolve()),'rollback directory outside preset state');rec=rollback(config,a.rollback,session);print(json.dumps({'stage':rec['stage'],'changes':list(rec['changes'])},indent=2))
    else:print(json.dumps(measure(session),indent=2))

if __name__=='__main__':
    try:main()
    except (RuntimeError,OSError,subprocess.CalledProcessError,subprocess.TimeoutExpired,ValueError) as e:print(f'STOP: {e}',file=sys.stderr);sys.exit(1)

