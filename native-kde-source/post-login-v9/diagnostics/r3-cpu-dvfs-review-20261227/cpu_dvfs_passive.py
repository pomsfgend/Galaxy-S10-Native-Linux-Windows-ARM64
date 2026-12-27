#!/usr/bin/env python3
"""Read-only bounded G973F CPU/DVFS census during ordinary use; no load or writes."""
import argparse, json, os, re, sys, time
from pathlib import Path
POLICIES={0:"0 1 2 3",4:"4 5",6:"6 7"}
EXPECTED={0:1950000,4:1508000,6:1664000}
OPP_COUNTS={0:13,4:9,6:12}
POLICY_FIELDS=("related_cpus","affected_cpus","scaling_driver","scaling_governor","scaling_available_governors",
 "cpuinfo_min_freq","cpuinfo_max_freq","scaling_min_freq","scaling_max_freq","scaling_cur_freq",
 "cpuinfo_cur_freq","cpuinfo_avg_freq","cpuinfo_transition_latency","scaling_available_frequencies")
ZONE_TYPES={"cpucl0-thermal","cpucl1-thermal","cpucl2-thermal","g3d-thermal","isp-thermal","max170xx_battery"}
CDEV_TYPES={f"cpufreq-cpu{i}" for i in POLICIES}|{"devfreq-18500000.gpu"}
def read(p):
 try:
  with p.open("rb") as f:return f.read(16384).decode("utf-8","replace").strip().strip("\x00")
 except OSError:return None
def integer(s):
 try:return int(s)
 except (TypeError,ValueError):return None
def numerics(s):
 try:return [int(x) for x in s.split()]
 except (AttributeError,ValueError):return None
def counters(text):
 out={}
 for line in (text or "").splitlines():
  a=line.split()
  if not a or not re.fullmatch(r"cpu[0-7]",a[0]):continue
  try:t=list(map(int,a[1:9]))
  except ValueError:continue
  if len(t)==8 and all(x>=0 for x in t):out[a[0]]=(sum(t),t[3]+t[4])
 return out
def busy_delta(a,b):
 out={}
 for k,(total,idle) in b.items():
  if k not in a:continue
  dt=total-a[k][0];di=idle-a[k][1]
  if dt>0 and 0<=di<=dt:out[k]=round(100*(dt-di)/dt,1)
 return out
def tis(text):
 if text is None:return None
 rows={}
 for line in text.splitlines():
  v=numerics(line)
  if v is None or len(v)!=2 or min(v)<0 or str(v[0]) in rows:return None
  rows[str(v[0])]=v[1]
 return rows or None
def tis_delta(a,b):
 if a is None or b is None or set(a)!=set(b):return None
 d={k:b[k]-a[k] for k in a}
 return d if all(x>=0 for x in d.values()) else None
def classify(row,cooling,temp,trip):
 info=integer(row.get("cpuinfo_max_freq"));cap=integer(row.get("scaling_max_freq"))
 st=integer(cooling.get("cur_state")) if cooling else None
 if info is None or cap is None or st is None:return "unknown_missing_policy_or_cooling"
 if cap>info or st<0:return "inconsistent_readings"
 if cap<info:
  return "cooling_active_policy_restricted_not_sole_cause_proof" if st>0 else "policy_restricted_without_observed_cooling"
 if st>0:return "cooling_active_no_exposed_max_drop"
 if temp is None or trip is None:return "driver_table_limit_cooling_state_zero_temperature_unknown"
 if temp<trip:return "driver_table_limit_no_observed_thermal_restriction_at_sample"
 return "driver_table_limit_cooling_zero_but_trip_reached"
def sample(sysroot,procroot):
 cpu=sysroot/"devices/system/cpu"
 policybase=cpu/"cpufreq"
 data={"cpu_online":read(cpu/"online"),"policies":{},"thermal":{},"cooling":{},"devfreq":{}}
 for n in POLICIES:
  d=policybase/f"policy{n}"
  row={f:read(d/f) for f in POLICY_FIELDS}
  row["schedutil_rate_limit_us"]=read(d/"schedutil/rate_limit_us") or read(policybase/"schedutil/rate_limit_us")
  row["time_in_state"]=tis(read(d/"stats/time_in_state"))
  row["total_trans"]=read(d/"stats/total_trans")
  data["policies"][str(n)]=row
 th=sysroot/"class/thermal"
 for d in sorted(th.glob("thermal_zone*"))[:32]:
  kind=read(d/"type")
  if kind not in ZONE_TYPES:continue
  trips=[]
  for t in sorted(d.glob("trip_point_*_temp"))[:16]:
   prefix=t.name[:-len("_temp")]
   trips.append({"index":prefix.split("_")[-1],"type":read(d/(prefix+"_type")),"temp_mC":integer(read(t))})
  data["thermal"][kind]={"temp_mC":integer(read(d/"temp")),"mode":read(d/"mode"),"policy":read(d/"policy"),"trips":trips}
 for d in sorted(th.glob("cooling_device*"))[:32]:
  kind=read(d/"type")
  if kind in CDEV_TYPES:data["cooling"][kind]={k:read(d/k) for k in ("cur_state","max_state")}
 for d in sorted((sysroot/"class/devfreq").glob("*"))[:32]:
  name=read(d/"name") or ""
  # Only known GPU and exported MIF devfreq classes; absence is not a measured zero.
  if d.name!="18500000.gpu" and name!="18500000.gpu" and not re.fullmatch(r"(?i)(?:exynos[0-9]+[-_])?mif(?:[-_.]devfreq)?",name):continue
  data["devfreq"][d.name]={k:read(d/k) for k in ("name","governor","cur_freq","min_freq","max_freq","available_frequencies")}
 bat={}
 for d in sorted((sysroot/"class/power_supply").glob("*"))[:16]:
  if read(d/"type")=="Battery":
   bat={k:read(d/k) for k in ("health","status","temp","capacity")};break
 data["battery"]=bat
 for n,cpus in POLICIES.items():
  row=data["policies"][str(n)]
  z=data["thermal"].get(f"cpucl{[0,4,6].index(n)}-thermal",{})
  trips=[x["temp_mC"] for x in z.get("trips",[]) if x["type"]=="passive" and x["temp_mC"] is not None]
  cold=min(trips,default=None)
  c=data["cooling"].get(f"cpufreq-cpu{n}")
  row["observation"]=classify(row,c,z.get("temp_mC"),cold)
  row["expected_v9_cpuinfo_cap_matches"]=integer(row.get("cpuinfo_max_freq"))==EXPECTED[n] if row.get("cpuinfo_max_freq") is not None else None
  listed=numerics(row.get("scaling_available_frequencies"))
  row["expected_v9_opp_count_matches"]=len(listed)==OPP_COUNTS[n] if listed is not None else None
  row["expected_cluster_mapping_matches"]=row.get("related_cpus")==cpus if row.get("related_cpus") is not None else None
 return data,counters(read(procroot/"stat"))
def identity(sysroot):
 try:c=(sysroot/"firmware/devicetree/base/compatible").read_bytes().split(b"\0")
 except OSError:return False
 return b"samsung,beyond1lte" in c and b"samsung,exynos9820" in c
def main(argv=None):
 p=argparse.ArgumentParser(description=__doc__);p.add_argument("--seconds",type=int,default=12,choices=range(3,31),metavar="3..30")
 opt=p.parse_args(argv)
 if sys.platform!="linux" or os.geteuid()==0 or not identity(Path("/sys")):
  print(json.dumps({"status":"SKIP","reason":"ordinary user on exact target not confirmed"}));return 2
 samples=[];previous=None;start=time.monotonic()
 for i in range(opt.seconds):
  row,c=sample(Path("/sys"),Path("/proc"))
  row["elapsed_s"]=round(time.monotonic()-start,3)
  row["per_cpu_busy_percent"]=busy_delta(previous,c) if previous is not None else {}
  samples.append(row);previous=c
  if i+1<opt.seconds:time.sleep(max(0,start+i+1-time.monotonic()))
 residency={}
 for n in POLICIES:
  k=str(n);residency[k]=tis_delta(samples[0]["policies"][k]["time_in_state"],samples[-1]["policies"][k]["time_in_state"])
 print(json.dumps({"scope":"passive observation only; commanded/cached clock rates are not independent physical measurements",
   "manual":"during sample use menu, app switch and scroll normally; no benchmark or stress",
   "elapsed_s":round(time.monotonic()-start,3),"samples":samples,"cpu_residency_delta_counter_units":residency,
   "not_proven":["sustained all-core load","physical frequency","hardware OCP telemetry","MIF coupling","power budget","FPS"]},indent=2))
 return 0
if __name__=="__main__":sys.exit(main())
