# SPDX-License-Identifier: MIT
import pathlib,subprocess,tempfile,hashlib,json
p=pathlib.Path(__file__).resolve().parent;script=p/'usb-dock-passive-report.sh'
rows=[]
for label,mode,muic,host,partner,health,want in [('peripheral','peripheral',True,'1',True,'Good','PERIPHERAL_ONLY'),('no_provider','otg',False,'0',False,'Good','NO_VERIFIED_MUIC_HOST_SIGNAL'),('unattached','otg',True,'0',False,'Good','NO_NEGOTIATED_ROUTED_HOST'),('host_no_typec','otg',True,'1',False,'Good','HOST_SIGNAL_ONLY_TYPEC_OWNERSHIP_UNVERIFIED'),('bad_charger','otg',True,'1',True,'Unspecified failure','CHARGER_HEALTH_UNVERIFIED'),('normal_role','otg',True,'1',True,'Good','NEGOTIATED_SINK_HOST_OBSERVED')]:
 with tempfile.TemporaryDirectory(prefix='g973f-otg-fixture-') as name:
  r=pathlib.Path(name)
  def put(n,v):f=r/n;f.parent.mkdir(parents=True,exist_ok=True);f.write_text(v)
  put('firmware/devicetree/base/soc@0/usb@10c00000/usb@0/dr_mode',mode+'\0'); put('firmware/devicetree/base/soc@0/usb@10c00000/usb@0/maximum-speed','high-speed\0');put('class/power_supply/max77705-charger/health',health+'\n')
  if muic:put('class/extcon/extcon0/name','1-0025\n');put('class/extcon/extcon0/state',f'USB=0\nUSB-HOST={host}\n'); (r/'bus/i2c/devices/1-0025').mkdir(parents=True,exist_ok=True); (r/'bus/i2c/devices/1-0025/driver').symlink_to('/sys/bus/i2c/drivers/max77705-muic')
  if partner:put('class/typec/port0/data_role','[host] device\n');put('class/typec/port0/power_role','source [sink]\n');put('class/typec/port0/power_operation_mode','usb_power_delivery\n');(r/'class/typec/port0-partner').mkdir()
  put('bus/usb/devices/1-1/speed','480\n');put('bus/usb/devices/usb1/speed','480\n')
  before={str(f.relative_to(r)):hashlib.sha256(f.read_bytes()).hexdigest() for f in r.rglob('*') if f.is_file()}
  t=subprocess.run(['bash',str(script),str(r)],capture_output=True,text=True);assert t.returncode==0,t.stderr;assert f'RESULT={want}\n' in t.stdout,t.stdout;assert 'MANUAL_OTG_TIMER=UNAVAILABLE' in t.stdout and 'USB non-root devices=1 high-speed=1 superspeed=0' in t.stdout
  after={str(f.relative_to(r)):hashlib.sha256(f.read_bytes()).hexdigest() for f in r.rglob('*') if f.is_file()};assert before==after
  rows.append({'test':label,'expect':want,'pass':True,'read_only':True})
(p/'passive-report-fixture-proof.json').write_text(json.dumps(rows,indent=2)+'\n');print('PASS',len(rows),'/',len(rows))
