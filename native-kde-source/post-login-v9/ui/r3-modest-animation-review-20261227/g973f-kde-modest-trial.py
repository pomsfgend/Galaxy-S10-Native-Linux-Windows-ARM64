#!/usr/bin/env python3
"""Modest optional KDE preference change, exact-device ordinary user only.
No input, scale, mode, service, thermal, power, or frequency changes.
"""
import argparse, datetime, hashlib, json, math, os, pathlib, re, shutil, stat, subprocess, sys, tempfile
P=pathlib.Path
TARGETS={"animation":("kdeglobals","KDE","AnimationDurationFactor","1","0.75"),"blur":("kwinrc","Plugins","blurEnabled","true","false")}
def require(ok,msg):
 if not ok:raise RuntimeError(msg)
def sha(b):return hashlib.sha256(b).hexdigest()
def owned_dir(p):
 require(p.is_absolute() and p.is_dir() and not p.is_symlink() and p.resolve()==p and p.stat().st_uid==os.geteuid(),"unverified directory owner/path")
def file_state(p):
 require(p.is_file() and not p.is_symlink() and p.stat().st_uid==os.geteuid(),"target must be an existing ordinary owned config")
 b=p.read_bytes()
 return {"sha256":sha(b),"mode":stat.S_IMODE(p.stat().st_mode),"size":len(b)}
def without_key(blob,group,key):
 """Strict diff admission; leave every unrelated byte unchanged."""
 rows=blob.splitlines(keepends=True); groups=[]; dropped=[]; out=[]; active=False
 heading=b"["+group.encode()+b"]"
 prefix=key.encode()+b"="
 for line in rows:
  stripped=line.strip()
  if stripped.startswith(b"["):
   active=(stripped==heading)
   if active:groups.append(line)
  if active and line.startswith(prefix):
   dropped.append(line)
  else:out.append(line)
 require(len(groups)==1 and len(dropped)<=1,"target group absent/ambiguous or duplicate key")
 return b"".join(out),dropped
def scoped_diff(before,after,group,key,value):
 a,old=without_key(before,group,key);b,new=without_key(after,group,key)
 require(a==b,"native writer would alter unrelated bytes")
 require(len(new)==1 and new[0].strip()==key.encode()+b"="+value.encode(),"unexpected target value")
 return bool(old!=new)
def eligible(kind,value,effects):
 if kind=="animation":
  try:f=float(value)
  except (TypeError,ValueError):raise RuntimeError("invalid animation factor")
  require(math.isfinite(f) and f>=0,"invalid animation factor")
  return f>0.75
 require(value.lower() in ("true","false","0","1"),"invalid blur boolean")
 return value.lower() in ("true","1") and effects.get("loaded") is True and effects.get("active") is True
class Session:
 def run(self,args,env=None):
  result=subprocess.run(args,env=env,capture_output=True,text=True,timeout=8,check=True)
  return result.stdout.strip()
 def read(self,t,env=None):
  f,g,k,d,_=t
  return self.run(["kreadconfig6","--file",f,"--group",g,"--key",k,"--default",d],env)
 def write(self,t,notify,env=None):
  f,g,k,_,v=t
  args=["kwriteconfig6"]+(["--notify"] if notify else [])+["--file",f,"--group",g,"--key",k]
  if k=="blurEnabled":args+=["--type","bool"]
  self.run(args+[v],env)
 def effects(self):
  loaded=self.run(["qdbus6","org.kde.KWin","/Effects","org.kde.kwin.Effects.isEffectLoaded","blur"]).lower()
  require(loaded in ("true","false"),"unknown effect-state response")
  active=self.run(["qdbus6","org.kde.KWin","/Effects","org.kde.kwin.Effects.activeEffects"]).splitlines()
  return {"loaded":loaded=="true","active":"blur" in [x.strip() for x in active]}
 def support(self):
  s=self.run(["qdbus6","org.kde.KWin","/KWin","org.kde.KWin.supportInformation"])
  vals=[l.strip() for l in s.splitlines() if re.match(r"^\s*(KWin version|Compositing Type|OpenGL renderer string|OpenGL version string|Platform):",l,re.I)]
  require(any(re.fullmatch(r"KWin version:\s*6\.8\.4",v,re.I) for v in vals),"expected KWin 6.8.4 not confirmed")
  return vals
 def reload(self):self.run(["qdbus6","org.kde.KWin","/KWin","org.kde.KWin.reconfigure"])
 def output_mode(self):
  if not shutil.which("kscreen-doctor"):return []
  s=self.run(["kscreen-doctor","-o"])
  s=re.sub(r"\x1b\[[0-9;]*m","",s)
  return [l.strip() for l in s.splitlines() if re.match(r"^\s*(Modes:|Scale:|Geometry:|Rotation:|Vrr:|HDR:)",l)]
def admitted():
 if sys.platform!="linux" or os.geteuid()==0 or os.environ.get("XDG_SESSION_TYPE")!="wayland":return False
 try:c=P("/sys/firmware/devicetree/base/compatible").read_bytes().split(b"\0")
 except OSError:return False
 return b"samsung,beyond1lte" in c and b"samsung,exynos9820" in c
def runtime_info(config,session):
 owned_dir(config)
 values={k:session.read(t) for k,t in TARGETS.items()}
 effects=session.effects()
 files={k:file_state(config/t[0]) for k,t in TARGETS.items()}
 return {"scope":"per-user KDE settings, no frame pacing/FPS measurement","runtime":session.support(),"mode_not_fps":session.output_mode(),
  "values":values,"blur_state":effects,"files":files,
  "eligible":{"animation":eligible("animation",values["animation"],effects),"blur_optional":eligible("blur",values["blur"],effects)}}
def record(path,obj):
 tmp=path.with_suffix(".tmp")
 with tmp.open("x",encoding="utf-8") as f:json.dump(obj,f,indent=2);f.write("\n");f.flush();os.fsync(f.fileno())
 os.chmod(tmp,0o600);os.replace(tmp,path)
def pilot(kind,config,base,session):
 owned_dir(config);owned_dir(base)
 t=TARGETS[kind];f,g,k,d,v=t;p=config/f
 values=runtime_info(config,session)
 if not eligible(kind,values["values"][kind],values["blur_state"]):
  return {"stage":"unchanged","reason":"already faster/effect inactive or disabled","before":values}
 before=p.read_bytes();original=file_state(p)
 require(original["sha256"]==sha(before),"concurrent preflight change")
 with tempfile.TemporaryDirectory(prefix=".preview-",dir=base) as tmp:
  tmp=P(tmp);preview=tmp/f;preview.write_bytes(before);os.chmod(preview,original["mode"])
  env={**os.environ,"XDG_CONFIG_HOME":str(tmp)}
  session.write(t,False,env)
  predicted=preview.read_bytes()
  require(scoped_diff(before,predicted,g,k,v),"no predicted change")
  require(session.read(t,env).lower()==v.lower(),"preview native readback mismatch")
 # Real live operation only after isolated native writer proves unrelated bytes unchanged.
 if kind=="blur":
  require(eligible(kind,session.read(t),session.effects()),"effect state changed before apply")
 require(file_state(p)==original and session.read(t)==values["values"][kind],"config changed before apply")
 backup=base/("trial-"+datetime.datetime.now().strftime("%Y%m%d-%H%M%S-%f"))
 backup.mkdir(mode=0o700)
 original_file=backup/(f+".original");original_file.write_bytes(before);os.chmod(original_file,0o600)
 require(sha(original_file.read_bytes())==original["sha256"],"backup verification failed")
 receipt={"schema":2,"stage":"prepared","kind":kind,"file":f,"original":original,
  "predicted_sha256":sha(predicted),"before_values":values["values"],"after":None}
 record(backup/"receipt.json",receipt)
 require(file_state(p)==original,"config changed immediately before write")
 try:
  session.write(t,True)
  actual=file_state(p)
  if actual["sha256"]!=receipt["predicted_sha256"] or actual["mode"]!=original["mode"]:
   receipt["stage"]="unverified-write-stop";record(backup/"receipt.json",receipt)
   raise RuntimeError("live write differed from isolated native preview; preserve files for review")
  receipt["after"]=actual;receipt["stage"]="configured";record(backup/"receipt.json",receipt)
  require(session.read(t).lower()==v.lower(),"effective key readback mismatch")
  session.reload()
  receipt["effective_after"]=session.read(t)
  receipt["blur_after"]=session.effects()
  require(receipt["effective_after"].lower()==v.lower(),"effective readback changed after reconfigure")
  require(file_state(p)==actual,"config changed during reconfigure; do not assume normal rollback")
  if kind=="blur" and receipt["blur_after"]["loaded"]:
   receipt["stage"]="configured-runtime-not-confirmed"
  else:receipt["stage"]="applied-config-only"
  record(backup/"receipt.json",receipt)
 except Exception:
  # Only an exact verified post-state makes normal rollback eligible.
  raise
 return {"stage":receipt["stage"],"kind":kind,"backup":str(backup),"before":values["values"],
  "after":receipt["effective_after"],"effect_state":receipt["blur_after"],"fps":"not measured"}
def rollback(config,base,backup,session):
 owned_dir(config);owned_dir(base);owned_dir(backup)
 require(backup.parent==base and backup.name.startswith("trial-"),"invalid rollback location")
 recp=backup/"receipt.json"
 require(recp.is_file() and not recp.is_symlink() and recp.stat().st_uid==os.geteuid(),"receipt not owned")
 r=json.loads(recp.read_text())
 kind=r.get("kind");require(kind in TARGETS and r.get("schema")==2,"invalid rollback receipt")
 require(r.get("stage") in ("configured","configured-runtime-not-confirmed","applied-config-only"),"post-state not verified for rollback")
 f=TARGETS[kind][0];require(r.get("file")==f,"invalid target")
 p=config/f;require(file_state(p)==r.get("after"),"concurrent config edit; do not overwrite")
 old=backup/(f+".original")
 require(old.is_file() and not old.is_symlink() and old.stat().st_uid==os.geteuid(),"invalid backup")
 data=old.read_bytes();require(sha(data)==r["original"]["sha256"],"original backup hash differs")
 fd,name=tempfile.mkstemp(prefix=".s10-kde-rollback-",dir=config)
 with os.fdopen(fd,"wb") as w:w.write(data);w.flush();os.fsync(w.fileno())
 os.chmod(name,r["original"]["mode"])
 require(file_state(p)==r["after"],"concurrent edit before rollback")
 os.replace(name,p);require(file_state(p)==r["original"],"rollback readback mismatch")
 session.reload();r["stage"]="rolled-back";record(recp,r)
 return {"stage":"rolled-back","kind":kind}
def main(argv=None):
 p=argparse.ArgumentParser(description=__doc__);g=p.add_mutually_exclusive_group()
 g.add_argument("--apply-animation",action="store_true");g.add_argument("--apply-blur",action="store_true");g.add_argument("--rollback",type=P)
 a=p.parse_args(argv);require(admitted(),"exact G973F active ordinary Wayland session required")
 require(all(shutil.which(x) for x in ("qdbus6","kreadconfig6","kwriteconfig6")),"native KDE tools unavailable")
 config=P(os.environ.get("XDG_CONFIG_HOME",str(P.home()/".config")))
 state=P(os.environ.get("XDG_STATE_HOME",str(P.home()/".local/state")))
 s=Session()
 if not (a.apply_animation or a.apply_blur or a.rollback):
  print(json.dumps(runtime_info(config,s),indent=2));return 0
 os.umask(0o077);owned_dir(state);base=state/"g973f-kde-modest-trials"
 if not base.exists():base.mkdir(mode=0o700)
 owned_dir(base)
 if a.rollback:out=rollback(config,base,a.rollback,s)
 else:out=pilot("blur" if a.apply_blur else "animation",config,base,s)
 print(json.dumps(out,indent=2));return 0
if __name__=="__main__":
 try:sys.exit(main())
 except (RuntimeError,ValueError,OSError,subprocess.SubprocessError) as e:
  print("STOP:",str(e),file=sys.stderr);sys.exit(1)
