#!/usr/bin/env python3
"""S10 passive short interactive latency audit. No device/config changes."""
import argparse, os, pathlib, re, json, time, subprocess, shutil, tempfile, math
P=pathlib.Path
NAMES={"kwin_wayland","kwin_x11","plasmashell","dolphin","konsole","systemsettings","plasma-keyboard","kded6","Xwayland","pipewire","wireplumber"}
APP={"dolphin","systemsettings","konsole"}
MEM={"MemTotal","MemAvailable","SwapTotal","SwapFree","Dirty","Writeback"}
COUNTER_KEYS=("read_ios","read_merges","read_sectors","read_ticks_ms","write_ios","write_merges","write_sectors","write_ticks_ms","in_flight","io_ticks_ms","weighted_io_ticks_ms")
def read(p):
 try: return P(p).read_text(errors="replace").strip()
 except (OSError,ValueError): return None
def nums(s): return [int(x) for x in s.split()] if s and all(x.isdigit() for x in s.split()) else None
def intread(p):
 s=read(p)
 return int(s) if s and s.isdigit() else None
def cpu():
 out={}
 for line in (read("/proc/stat") or "").splitlines():
  f=line.split()
  if len(f)>=9 and re.fullmatch(r"cpu[0-9]*",f[0]):
   v=nums(" ".join(f[1:9]))
   if v: out[f[0]]=v
 return out
def cpu_interval(a,b):
 out={}
 for k in a.keys() & b.keys():
  d=[y-x for x,y in zip(a[k],b[k])]
  if min(d)<0 or not sum(d): continue
  t=sum(d); out[k]={"busy_pct":round(100*(t-d[3]-d[4])/t,2),"iowait_pct":round(100*d[4]/t,2)}
 return out
def mem():
 out={}
 for line in (read("/proc/meminfo") or "").splitlines():
  m=re.fullmatch(r"([A-Za-z_]+):\s+(\d+) kB",line)
  if m and m[1] in MEM:out[m[1]+"_KiB"]=int(m[2])
 return out
def psi():
 out={}
 for k in ("cpu","memory","io"):
  out[k]={}
  for line in (read("/proc/pressure/"+k) or "").splitlines():
   m=re.fullmatch(r"(some|full) avg10=([\d.]+) avg60=([\d.]+) avg300=([\d.]+) total=(\d+)",line)
   if m:out[k][m[1]]={"avg10_pct":float(m[2]),"total_us":int(m[5])}
 return out
def frequencies():
 cp={}
 for p in sorted(P("/sys/devices/system/cpu/cpufreq").glob("policy*")):
  if re.fullmatch(r"policy\d+",p.name):
   cp[p.name]={k:intread(p/k) for k in ("scaling_cur_freq","scaling_min_freq","scaling_max_freq","cpuinfo_max_freq")}
 gpu=P("/sys/class/devfreq/18500000.gpu")
 g={k:intread(gpu/k) for k in ("cur_freq","min_freq","max_freq","polling_interval")}
 g["governor"]=read(gpu/"governor")
 g["available_hz"]=nums(read(gpu/"available_frequencies"))
 return {"cpu_kHz":cp,"gpu_Hz":g}
def transitions(s):
 out={}
 for line in (s or "").splitlines():
  m=re.fullmatch(r"\s*\*?\s*(\d+):\s+([\d\s]+)",line)
  if m:
   v=nums(m[2]); 
   if v:out[m[1]]=v[-1]
 return out
def trans_interval(a,b):
 return {k:b[k]-a[k] for k in a.keys() & b.keys() if b[k]>=a[k]}
def root_disk_keys():
 st=os.stat("/");part=(os.major(st.st_dev),os.minor(st.st_dev)); result={"root":part}
 try:
  path=P("/sys/dev/block/%d:%d"%part).resolve(strict=True)
  if (path/"partition").exists():
   dev=read(path.parent/"dev")
   if dev and re.fullmatch(r"\d+:\d+",dev):result["physical"]=tuple(map(int,dev.split(":")))
 except OSError:pass
 return result
def disk(keys):
 lines={}
 for line in (read("/proc/diskstats") or "").splitlines():
  f=line.split()
  if len(f)<14:continue
  try:ident=(int(f[0]),int(f[1])); vals=list(map(int,f[3:14]))
  except ValueError:continue
  for k,key in keys.items():
   if ident==key:lines[k]=dict(zip(COUNTER_KEYS,vals))
 return lines
def disk_interval(a,b):
 out={}
 for k in a.keys() & b.keys():
  d={n:b[k][n]-a[k][n] for n in COUNTER_KEYS if n!="in_flight"}
  if min(d.values())<0:continue
  d["in_flight_start"]=a[k]["in_flight"];d["in_flight_end"]=b[k]["in_flight"]
  d["read_bytes"]=d["read_sectors"]*512;d["write_bytes"]=d["write_sectors"]*512
  for x in ("read","write"):
   d[x+"_completion_avg_ms"]=round(d[x+"_ticks_ms"]/d[x+"_ios"],2) if d[x+"_ios"] else None
  out[k]=d
 return out
def processes():
 out={}
 for p in P("/proc").iterdir():
  if not p.name.isdigit():continue
  comm=read(p/"comm")
  if comm not in NAMES:continue
  stat=read(p/"stat")
  if not stat:continue
  f=stat[stat.rfind(")")+2:].split()
  try: key=(comm,p.name,int(f[19]));ticks=int(f[11])+int(f[12])
  except (ValueError,IndexError):continue
  out[key]=ticks
 return out
def proc_interval(a,b,elapsed):
 hz=os.sysconf("SC_CLK_TCK"); out={}
 for k in a.keys()&b.keys():
  if b[k]<a[k]:continue
  out[k[0]]=out.get(k[0],0)+(b[k]-a[k])*100/(hz*elapsed)
 return {k:round(v,2) for k,v in out.items()}
def drm_fdinfo(procs):
 # Existing compositor fds only; no GPU handle open, no profile enable.
 seen=set();rows=[]
 for name,pid,start in procs:
  if name not in ("kwin_wayland","kwin_x11"):continue
  try: fs=list(P("/proc",pid,"fdinfo").iterdir())
  except OSError:continue
  for f in fs[:256]:
   s=read(f)
   if not s or not re.search(r"^drm-driver:\s*panfrost$",s,re.M):continue
   cid=re.search(r"^drm-client-id:\s*(\d+)$",s,re.M)
   if not cid or (pid,cid[1]) in seen:continue
   seen.add((pid,cid[1]));values={}
   for line in s.splitlines():
    m=re.fullmatch(r"(drm-(?:engine|cycles|maxfreq|curfreq)-[A-Za-z0-9_-]+):\s*(\d+)(?:\s+(?:ns|Hz))?",line)
    if m:values[m[1]]=int(m[2])
   if values:rows.append(values)
 return rows
def renderer():
 if not shutil.which("qdbus6"):return []
 try:
  r=subprocess.run(["qdbus6","org.kde.KWin","/KWin","supportInformation"],capture_output=True,text=True,timeout=4,check=True)
  prefixes=("KWin version:","Compositing Type:","OpenGL vendor string:","OpenGL renderer string:","OpenGL version string:","OpenGL platform interface:","GPU class:")
  return [x.strip()[:160] for x in r.stdout.splitlines() if x.strip().startswith(prefixes)]
 except (OSError,subprocess.SubprocessError):return []
def stage(t):
 return "idle" if t<4 else "menu" if t<9 else "app" if t<14 else "scroll_keyboard"
def marker(t):
 return {"idle":"0–4 с: не трогайте экран.","menu":"4–9 с: откройте и закройте меню KDE.","app":"9–14 с: откройте Dolphin или настройки, либо переключитесь в уже открытое окно.","scroll_keyboard":"14–20 с: прокрутите обычное окно или нажмите клавиши в пустом поле."}[stage(t)]
def run():
 if os.geteuid()==0:raise SystemExit("Run as normal logged-in KDE user.")
 d=P.home()/".s10-diagnostics";r=d/"reports"
 if not d.is_dir() or d.is_symlink() or not r.is_dir() or r.is_symlink():raise SystemExit("Diagnostics reports directory missing; stop.")
 dst=r/"latency-audit.json"
 if dst.is_symlink() or (dst.exists() and not dst.is_file()):raise SystemExit("Unexpected report target; stop.")
 gpu=P("/sys/class/devfreq/18500000.gpu");keys=root_disk_keys()
 rend=renderer();a_proc=processes();first_drm=drm_fdinfo(a_proc);before=transitions(read(gpu/"trans_stat"))
 phases={"idle":[],"menu":[],"app":[],"scroll_keyboard":[]};events=[]
 print("Снимайте экран и палец на другое устройство. 20 секунд: 0–4 покой; 4–9 меню; 9–14 откройте Dolphin или настройки; 14–20 прокрутка/клавиатура. Отметки времени — не прямой замер задержки.",flush=True)
 self_start=time.process_time();start=time.monotonic();last=start;cp=cpu();dk=disk(keys);ps=psi();proc=a_proc;last_label=None
 print(marker(0),flush=True);last_label="idle"
 for i in range(1,21):
  time.sleep(max(0,start+i-time.monotonic()));now=time.monotonic();elapsed=now-last;t=now-start
  c=cpu();b=disk(keys);q=psi();pr=processes() if i%2==0 else None
  phase=stage(max(0,i-1)); label=stage(i)
  row={"elapsed_s":round(t,3),"interval_s":round(elapsed,3),"cpu":cpu_interval(cp,c),"frequency":frequencies(),"memory":mem(),"disk":disk_interval(dk,b),"psi_delta_us":{k:{j:q[k][j]["total_us"]-ps[k][j]["total_us"] for j in q[k].keys() & ps[k].keys() if q[k][j]["total_us"]>=ps[k][j]["total_us"]} for k in q},"loadavg_1m":(read("/proc/loadavg") or "").split()[:1]}
  if pr is not None:
   interval=now-proc_time if i>2 else now-start
   row["selected_process_cpu_pct_one_core"]=proc_interval(proc,pr,interval)
   for k in pr.keys()-proc.keys():
    if k[0] in APP:events.append({"app":k[0],"observed_new_process_at_s":round(t,3),"window_ready_not_measured":True})
   proc=pr;proc_time=now
  phases[phase].append(row);last=now;cp=c;dk=b;ps=q
  if label!=last_label and i<20:print(marker(i),flush=True);last_label=label
 after=transitions(read(gpu/"trans_stat"));result={"schema":1,"duration_s":round(time.monotonic()-start,3),"collector_cpu_seconds":round(time.process_time()-self_start,4),"kernel_version":os.uname().release,"renderer":rend,"phases":phases,"app_process_events":events,"gpu_residency_delta_ms_all_phases":trans_interval(before,after),"drm_existing_kwin_fdinfo_start":first_drm,"drm_existing_kwin_fdinfo_end":drm_fdinfo(proc),"metrics_notes":["No FPS, compositor presentation timestamps or touch latency directly measured. Compare external video markers.","Process new-start observation only; preexisting app or activation not measurable.","GPU devfreq is reported rate; transitions are residency not utilization. fdinfo may be absent/profile off; never enabled.","Disk completion averages and CPU iowait are approximate kernel counters, not app launch latency."]}
 fd,name=tempfile.mkstemp(prefix=".latency-audit-",dir=r)
 try:
  with os.fdopen(fd,"w") as f:json.dump(result,f,indent=2);f.write("\n")
  os.replace(name,dst)
 finally:
  if os.path.exists(name):os.unlink(name)
 print("Saved ~/.s10-diagnostics/reports/latency-audit.json. Review before sharing.",flush=True)
if __name__=="__main__":run()