import importlib.util,pathlib,json,tempfile,os,time
p=pathlib.Path(__file__).parent
spec=importlib.util.spec_from_file_location('r',p/'s10_auto_run.py');r=importlib.util.module_from_spec(spec);spec.loader.exec_module(r)
passed=0
def check(v):
 global passed
 assert v;passed+=1
j={'outputs':[{'name':'DSI-1','connected':True,'enabled':True,'currentModeId':'1','scale':2.25,'rotation':1,'hdr':False,'uuid':'PRIVATE-DO-NOT-COPY','edid':'PRIVATE','modes':[{'id':'2','size':{'width':1080,'height':2280},'refreshRate':60},{'id':'1','size':{'width':1440,'height':3040},'refreshRate':60.0}]}]}
x=r.parse_kscreen_json(json.dumps(j));check(len(x)==1 and x[0]['width']==1440 and x[0]['refresh_Hz']==60);check('PRIVATE' not in json.dumps(x) and x[0]['hdr'] is False)
j['outputs'][0]['currentModeId']='unknown';check(r.parse_kscreen_json(json.dumps(j))==[])
j['outputs'][0]['currentModeId']='1';j['outputs'][0].pop('enabled');check(len(r.parse_kscreen_json(json.dumps(j)))==1)
j['outputs'][0]['connected']=False;check(r.parse_kscreen_json(json.dumps(j))==[])
check(r.parse_kscreen_json('not json')==[])
ansi='\x1b[01;32mOutput: 1 DSI-1 PRIVATE\x1b[0;0m\n\t\x1b[01;34mModes: \x1b[0;0m 1:\x1b[01;32m1440x3040@60.00*\x1b[0;0m! 2:1080x2280@60.00!\n'
x=r.parse_kscreen_text(ansi);check(len(x)==1 and x[0]['width']==1440 and x[0]['refresh_Hz']==60);check('PRIVATE' not in json.dumps(x));check(r.parse_kscreen_text(ansi.replace('*',''))==[])
check(r.filtered('\x1b[01;34mModes: \x1b[0;0m1440x3040@60',r'^Modes:')==['Modes: 1440x3040@60'])
with tempfile.TemporaryDirectory() as d:
 base=pathlib.Path(d);a=r.acquire_lock(base);check(a is not None);b=r.acquire_lock(base);check(b is None);os.close(a);c=r.acquire_lock(base);check(c is not None);os.close(c)
 check((base/'.auto-run.lock').is_file());(base/'.auto-run.lock').unlink();(base/'.auto-run.lock').symlink_to(base/'elsewhere')
 try:r.acquire_lock(base);check(False)
 except OSError:check(True)
check(r.parse_cpu_ticks('cpu  1 2 3 4 5 6 7 8 9 10\ncpu0 0')==(36,9));check(r.parse_cpu_ticks('bad') is None)
class P:
 deadline=time.monotonic()+10
 def __init__(self):self.i=0;self.base=pathlib.Path('/tmp')
 def read(self,n):
  n=str(n)
  if n=='/proc/stat':self.i+=1;return f'cpu {self.i*10} 0 0 {self.i*30} 0 0 0 0'
  if n=='/proc/meminfo':return 'MemAvailable: 1000 kB'
  if n.endswith('/cur_freq'):return '156000000'
  return None
 def glob(self,p,n):return [pathlib.Path('/sys/class/devfreq/gpu')]
 def driver(self,p):return 'panfrost'
status,data=r.interaction(P(),samples=3,interval=.01);check(status=='NEEDS_MANUAL' and len(data['samples'])==3 and data['cpu_delta_samples']==2);check(data['samples'][-1]['cpu_busy_percent']==25.0 and data['frame_cadence_measured'] is False)
class Storage:
 def command(self,id,args,n):
  if id=='lsblk':return json.dumps({'blockdevices':[{'name':'sda','children':[{'name':'sda39','size':49999249408,'fstype':'ext4','ro':False},{'name':'sda41','size':50000297984,'fstype':'ntfs','ro':False},{'name':'other','size':1,'fstype':None}]}]})
  return '259:23  ext4'
status,data=r.storage(Storage());check(status=='PASS' and set(data['target_partitions'])=={'sda39','sda41'} and 'other' not in json.dumps(data))
class Display:
 def command(self,id,args,n):return ansi if id=='kscreen_text' else '{}'
 def glob(self,p,n):return []
status,data=r.display(Display());check(status=='PASS' and data['current_mode'][0]['refresh_Hz']==60 and data['frame_cadence_measured'] is False)
check(r.parse_core_ticks('cpu0 1 2 3 4 5 6 7 8\ncpu9 1 2 3 4 5 6 7 8')=={'cpu0':(36,9)})
check(r.parse_sda_io('8 0 sda 1 2 3 4 5 6 7 8 9 10 11')=={'read_sectors':3,'write_sectors':7,'io_ms':10})
check(r.parse_sda_io('8 1 sda1 1 2 3 4 5 6 7 8 9 10 11') is None)
class PK:
 def __init__(self,base,missing=False):self.base=base;self.missing=missing
 def command(self,id,args,n):return 'dolphin 26.12.0-1.2\nkwin 6.8.4-3.2\nmesa 1:26.3.3-1\n'+('' if self.missing else 'foo 1-1\n')
with tempfile.TemporaryDirectory() as d:
 base=pathlib.Path(d);(base/'s10-auto-packages.json').write_text(json.dumps({'versions':{'foo':'1-1'}}))
 st,x=r.packages(PK(base));check(st=='PASS' and all(x['required_exact'].values()) and x['optional_missing'])
 st,x=r.packages(PK(base,True));check(st=='FAIL' and not x['required_exact']['foo'])
class Identity:
 def __init__(self,k):self.k=k
 def read(self,n):return {'/sys/firmware/devicetree/base/model':'Galaxy S10',
   '/sys/firmware/devicetree/base/compatible':'samsung,beyond1lte\x00samsung,exynos9820','/proc/sys/kernel/osrelease':self.k}.get(n)
for suffix,label in [('', 'previous_v9_release'),('-r3','new_candidate_release_name_only')]:
 st,data=r.identity(Identity('7.2.0-rc2-gcf43bd497a47-fhandle-s10v9'+suffix))
 check(st=='PASS' and data['kernel_release_kind']==label and not data['kernel_release_verified_against_integrated_manifest'])
print(f'PASS {passed} synthetic assertions; no device access or real workload')
