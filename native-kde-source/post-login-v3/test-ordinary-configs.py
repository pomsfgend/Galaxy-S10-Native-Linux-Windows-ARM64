#!/usr/bin/env python3
"""Offline mocks for bounded ordinary ALSA/KDE configuration only."""
import os,pathlib,subprocess,tempfile,json
p=pathlib.Path(__file__).parent
mock_audio='''#!/usr/bin/env python3
import sys,os,json,pathlib
state=pathlib.Path(os.environ["MOCK_AUDIO"]);s=json.loads(state.read_text())
card=sys.argv[2];mode=sys.argv[3];name=sys.argv[4][5:]
keys={"Bottom Analog PCM Volume":"B","Receiver Analog PCM Volume":"R","Bottom Digital PCM Volume":"BD","Receiver Digital PCM Volume":"RD","AIF1TX1 Input 1":"X","AIF1TX2 Input 1":"Y"}
k=keys[name]
if mode=="cget":
 print("  ; type="+("ENUMERATED,access=rw------,values=1,items=148" if k in "XY" else "INTEGER,access=rw---R--,values=1,min=0,max="+("913" if k in ("BD","RD") else "20")+",step=0"))
 if k in "XY":print("  ; Item #0 'None'\\n  ; Item #12 'IN3L'\\n  ; Item #14 'IN4L'")
 print("  : values="+str(s[k]))
 if k in ("B","R"):print("  | dBscale-min=0.50dB,step=1.00dB,mute=0")
 elif k in ("BD","RD"):print("  | digital")
elif mode=="cset":
 assert k not in ("R","BD","RD")
 val=int(sys.argv[5])
 if k=="B" and val==14 and os.environ.get("MOCK_FAIL")=="1":sys.exit(1)
 s[k]=val;state.write_text(json.dumps(s))
else:sys.exit(2)
'''
mock_kde='''#!/usr/bin/env python3
import sys,pathlib,re
name=pathlib.Path(sys.argv[0]).name
if name=="pacman":print("powerdevil "+__import__("os").environ.get("MOCK_POWER_VERSION","6.8.4-1"));sys.exit(0)
a=sys.argv[1:];p=pathlib.Path(a[a.index("--file")+1]);profile=a[a.index("--group")+1];key=a[a.index("--key")+1]
text=p.read_text();pat=r"(\\["+profile+r"\\]\\[SuspendAndShutdown\\]\\n"+key+r"=)([0-9]+)"
if name=="kreadconfig6":
 m=re.search(pat,text);print(m.group(2) if m else "__unset__")
else:
 v=a[-1];assert re.search(pat,text);p.write_text(re.sub(pat,lambda m:m.group(1)+v,text))
'''
with tempfile.TemporaryDirectory() as d:
 d=pathlib.Path(d);b=d/"bin";b.mkdir()
 for name,src in (("amixer",mock_audio),("pacman",mock_kde),("kreadconfig6",mock_kde),("kwriteconfig6",mock_kde)):
  f=b/name;f.write_text(src);f.chmod(0o755)
 e=os.environ.copy();e["PATH"]=str(b)+":"+e["PATH"];f=d/"audio.json";e["MOCK_AUDIO"]=str(f)
 baseline={"B":0,"R":0,"BD":817,"RD":817,"X":0,"Y":0};f.write_text(json.dumps(baseline))
 def run(script,*args,ok=True,extra={}):
  r=subprocess.run(["sh",str(p/script),*map(str,args)],env={**e,**extra},capture_output=True,text=True)
  assert (r.returncode==0)==ok,(r.returncode,r.stdout,r.stderr)
  return r
 run("exact-audio-route.sh");assert json.loads(f.read_text())==baseline
 run("exact-audio-route.sh","--apply");assert json.loads(f.read_text())=={**baseline,"B":14,"X":12,"Y":14}
 run("exact-audio-route.sh","--apply")
 run("exact-audio-route.sh","--restore");assert json.loads(f.read_text())==baseline
 run("exact-audio-route.sh","--apply",ok=False,extra={"MOCK_FAIL":"1"});assert json.loads(f.read_text())==baseline
 f.write_text(json.dumps({**baseline,"R":2}));run("exact-audio-route.sh","--apply",ok=False);assert json.loads(f.read_text())["R"]==2
 print("ALSA mock PASS check/apply/idempotent/restore/failure rollback/unknown baseline refusal")
 conf=d/"powerdevilrc";backup=d/"backup";before="".join("["+i+"][SuspendAndShutdown]\\nPowerButtonAction=16\\nAutoSuspendAction=1\\n" for i in ("AC","Battery","LowBattery"))
 # The literal escaped line breaks above are normalized to the actual fixture.
 before=before.replace("\\n","\n")
 conf.write_text(before);run("power-key-config.sh","--check",conf)
 run("power-key-config.sh","--apply-toggle",conf,backup)
 assert conf.read_text()==before.replace("PowerButtonAction=16","PowerButtonAction=128")
 run("power-key-config.sh","--restore",conf,backup);assert conf.read_text()==before
 run("power-key-config.sh","--apply-toggle",conf,d/"badbackup",ok=False,extra={"MOCK_POWER_VERSION":"6.7.0-1"})
 run("power-key-config.sh","--apply-toggle",conf,d/"backup2")
 conf.write_text(conf.read_text()+"# new unrelated edit\n")
 run("power-key-config.sh","--restore",conf,d/"backup2",ok=False)
 assert "# new unrelated edit" in conf.read_text()
 print("PowerDevil mock PASS check/apply exact3 keys/restore/version reject/changed config restore refusal")
