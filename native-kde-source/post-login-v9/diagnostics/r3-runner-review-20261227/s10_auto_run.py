#!/usr/bin/env python3
"""Read-only, bounded device observations for the active G973F Linux session."""
import datetime, fcntl, hashlib, json, os, re, shutil, stat, subprocess, sys, tempfile, time
from pathlib import Path
BASE='~/.s10-diagnostics'
PIN={
 'audio-graphics-audit.sh':'5c6d30215f54a2e1151a3963d3a16d1895ebe7e17d0f6a23427073a73f7ed505',
 'usb-dock-passive-report.sh':'db341fdbc010e576f54b119a8bb6c130be736a4ffe72700f6068899f342c7922',
 'osk-navigation-observation.py':'ac0efd1e3b13fa98d217b27e99e4b1d5f8ffee9b396b3e1bc1c5546ec5e28b1c'}
BASELINE=('linux','kwin','plasma-workspace','systemsettings','dolphin','sddm','maliit-keyboard',
 'qt6-base','qt6-wayland','pipewire','pipewire-pulse','wireplumber','alsa-utils','alsa-ucm-conf',
 'mesa','libdrm','bluez','bluez-utils','networkmanager','iio-sensor-proxy','firefox','ffmpeg',
 'v4l-utils','plymouth','libreoffice-fresh','mpv','vulkan-tools')
MANUAL={
 'touch':'Свайп в настройках, Dolphin и Writer; одиночный выбор, двойное открытие, выбор 3 файлов; без курсора.',
 'osk':'Обычные разделы Настроек не вызывают клавиатуру; поле поиска вызывает; кнопка в трее открывает/скрывает.',
 'rotation':'Повернуть телефон во все 4 положения; проверить экран, тач и вырез.',
 'screen':'На видео показать загрузочную заставку, экран входа, чёткость, рябь, доступные разрешения.',
 'browser':'Открыть в браузере 2K/4K/HDR; показать плавность, пропуски, фактическое разрешение/HDR.',
 'sound':'Оценить оба динамика на привычной громкости; переключить EQ вручную при наличии.',
 'dock':'При желании показать физическое подключение/отключение дока, HDMI, питание и USB, без принудительной роли.'}

def now(): return datetime.datetime.now(datetime.timezone.utc).isoformat()
def sha(p): return hashlib.sha256(p.read_bytes()).hexdigest()
def filtered(x,pat,limit=80):
    x=re.sub(r"\x1b\[[0-?]*[ -/]*[@-~]", "", x)
    out=[]
    for line in x.splitlines():
        if re.search(pat,line):
            # No arbitrary identifiers/addresses or raw command output are retained.
            line=re.sub(r'(?i)(?:[0-9a-f]{2}:){5}[0-9a-f]{2}|\b(?:\d{1,3}\.){3}\d{1,3}\b|\b[0-9a-f]{8}-(?:[0-9a-f]{4}-){3}[0-9a-f]{12}\b','<redacted>',line.strip())
            out.append(line[:240])
            if len(out)==limit: break
    return out

class Probe:
    def __init__(self, base, total=165):
        self.base=Path(base);self.deadline=time.monotonic()+total;self.calls=[]
    def read(self, p):
        try:
            with open(p,'rb') as f: return f.read(2048).decode('utf-8','replace').strip().strip('\x00')
        except OSError: return None
    def glob(self,p,pattern):
        try:return sorted(Path(p).glob(pattern))[:64]
        except OSError:return []
    def driver(self,p):
        try:return Path(os.readlink(p)).name
        except OSError:return None
    def command(self,label,args,limit=7):
        start=time.monotonic(); row={'id':label,'exit_code':None}
        if not shutil.which(args[0]): row.update(result='missing_command')
        elif self.deadline-start<.25: row.update(result='budget_exhausted')
        else:
            try:
                cp=subprocess.run(args,stdout=subprocess.PIPE,stderr=subprocess.DEVNULL,
                  timeout=min(limit,self.deadline-start),text=True,encoding='utf-8',errors='replace',
                  env={**os.environ,'LC_ALL':'C'})
                row.update(result='exited',exit_code=cp.returncode)
                self.calls.append({**row,'duration_s':round(time.monotonic()-start,3)})
                return cp.stdout
            except subprocess.TimeoutExpired:row.update(result='timeout')
            except OSError:row.update(result='cannot_execute')
        self.calls.append({**row,'duration_s':round(time.monotonic()-start,3)})
        return ''
    def helper(self,name,limit):
        p=self.base/name
        if p.is_file() and not p.is_symlink() and sha(p)==PIN[name]:
            return self.command(name,['bash',str(p)],limit)
        self.calls.append({'id':name,'exit_code':None,'result':'missing_or_unreviewed_sha256'})
        return ''

def outcome(data,ok,manual=False):
    return ('NEEDS_MANUAL' if manual else 'PASS' if ok else 'SKIP',data)

def identity(p):
    model=p.read('/sys/firmware/devicetree/base/model')
    comp=p.read('/sys/firmware/devicetree/base/compatible')
    k=p.read('/proc/sys/kernel/osrelease')
    ok=bool(comp and 'beyond1lte' in comp and 'exynos9820' in comp)
    return ('PASS' if ok and k else 'FAIL' if comp and not ok else 'SKIP',
      {'model':model,'compatible':comp.split('\x00') if comp else [],'kernel':k,'target_compatible':ok,
       'kernel_release_kind':{'7.2.0-rc2-gcf43bd497a47-fhandle-s10v9':'previous_v9_release',
                              '7.2.0-rc2-gcf43bd497a47-fhandle-s10v9-r3':'new_candidate_release_name_only'}.get(k,'other_or_unavailable'),
       'kernel_release_verified_against_integrated_manifest':False})
def packages(p):
    wanted={}
    try:
        # Exact candidate names/versions only, copied from audited plan.
        payload=json.loads((p.base/'s10-auto-packages.json').read_text(encoding='utf-8'))
        wanted=payload['versions']
    except (OSError,ValueError,KeyError):pass
    names=sorted(set(BASELINE)|set(wanted))
    x=p.command('pacman_query',['pacman','-Q',*names],12)
    found={}
    for line in x.splitlines():
        bits=line.split()
        if len(bits)==2 and bits[0] in names: found[bits[0]]=bits[1]
    result={'observed':found,'missing_or_query_failed':sorted(set(names)-set(found)),
      'prior_signed_candidate_exact_versions':wanted,'candidate_matching':{n:found.get(n)==v for n,v in wanted.items()},
      'signature_reverified_on_phone':False,'note':'Version inventory is not signature verification.'}
    required=dict(wanted); required.update({'dolphin':'26.12.0-1.2','kwin':'6.8.4-3.2','mesa':'1:26.3.3-1'})
    result['required_exact']={n:found.get(n)==v for n,v in required.items()}
    result['optional_missing']=sorted(set(names)-set(found)-set(required))
    return ('PASS' if required and all(result['required_exact'].values()) else 'FAIL' if found else 'SKIP',result)
def audio_graphics(p):
    x=p.helper('audio-graphics-audit.sh',45)
    out=filtered(x,r'^\s*(?:Compositing Type|OpenGL vendor string|OpenGL renderer string|OpenGL version string|Graphics driver|Direct rendering|GPU class|EGL version|Platform|State|Sample Specification|Channel Map|Mute|Volume|Balance|Base Volume|Flags):|^(?:card\d+|renderD\d+):|^vol_factor=|^snd_soc_s10_abox\.vol_factor=|^\s*(?:values|Items|Limits):|^-- (?:Bottom|Receiver) (?:Analog|Digital) PCM Volume|^(?:type|brightness|actual_brightness|max_brightness|bl_power)=[A-Za-z0-9_-]+$|^=====')
    # Omit ALSA card names and sink/app descriptions.
    return ('NEEDS_MANUAL' if out and '===== END =====' in x else 'SKIP',{'filtered':out,'audio_playback_or_recording_performed':False,'renderer_observed':any('OpenGL renderer string:' in line for line in out),'sound_test':'NEEDS_MANUAL'})
def parse_kscreen_json(x):
    """Only connector name, current mode size/rate, scale/rotation/flags; no EDID/UUID."""
    try: obj=json.loads(x); outputs=obj.get('outputs',[])
    except (ValueError,TypeError,AttributeError):return []
    if not isinstance(outputs,list):return []
    out=[]
    for o in outputs[:16]:
        if not isinstance(o,dict):continue
        name=o.get('name')
        if not isinstance(name,str) or not re.fullmatch(r'[A-Za-z0-9_-]{1,32}',name):continue
        if o.get('connected') is not True or o.get('enabled') is False:continue
        mid=o.get('currentModeId'); modes=o.get('modes',[])
        if not isinstance(modes,list):continue
        for m in modes[:256]:
            if not isinstance(m,dict) or str(m.get('id'))!=str(mid):continue
            z=m.get('size',{});rate=m.get('refreshRate')
            if not isinstance(z,dict) or not isinstance(rate,(int,float)):continue
            w,h=z.get('width'),z.get('height')
            if not (isinstance(w,int) and isinstance(h,int) and 1<=w<=16384 and 1<=h<=16384 and 1<=rate<=1000):continue
            out.append({'connector':name,'width':w,'height':h,'refresh_Hz':round(rate,3),'source':'KScreen currentModeId','scale':o.get('scale') if isinstance(o.get('scale'),(int,float)) else None,'rotation':o.get('rotation') if isinstance(o.get('rotation'),int) else None,'hdr':o.get('hdr') if isinstance(o.get('hdr'),bool) else None})
    return out

def parse_kscreen_text(x):
    x=re.sub(r'\x1b\[[0-?]*[ -/]*[@-~]','',x);out=[];connector=None
    for line in x.splitlines():
        m=re.match(r'^\s*Output:\s+\d+\s+([A-Za-z0-9_-]{1,32})\b',line)
        if m:connector=m[1];continue
        if connector and re.match(r'^\s*Modes:',line):
            for m in re.finditer(r'\b\d+:(\d+)x(\d+)@([0-9.]+)\*',line):
                try:w,h,rate=int(m[1]),int(m[2]),float(m[3])
                except ValueError:continue
                if 1<=w<=16384 and 1<=h<=16384 and 1<=rate<=1000:out.append({'connector':connector,'width':w,'height':h,'refresh_Hz':rate,'source':'KScreen current * marker'})
    return out

def display(p):
    x=p.command('kscreen_json',['kscreen-doctor','--json'],8); active=parse_kscreen_json(x)
    if not active:active=parse_kscreen_text(p.command('kscreen_text',['kscreen-doctor','-o'],8))
    d=[]
    for k in p.glob('/sys/class/drm','card[0-9]*-*'):
        info={n:p.read(k/n) for n in ('status','enabled','modes')}
        if info['status']:d.append({'connector':k.name,**info})
    # Active KScreen mode is configuration evidence, not measured frame cadence.
    return ('PASS' if active else 'NEEDS_MANUAL' if d else 'SKIP',{'current_mode':active,'drm_advertised_not_current':d,'frame_cadence_measured':False,'visual_test':'NEEDS_MANUAL'})

def power(p):
    t=[]
    for q in p.glob('/sys/class/thermal','thermal_zone*'):
        t.append({'zone':q.name,'kind':p.read(q/'type'),'temperature_mC':p.read(q/'temp')})
    df=[]
    for q in p.glob('/sys/class/devfreq','*'):
        df.append({'node':q.name,'driver':p.driver(q/'device/driver'),'current_Hz':p.read(q/'cur_freq'),'max_Hz':p.read(q/'max_freq'),'min_Hz':p.read(q/'min_freq'),'governor':p.read(q/'governor')})
    cpu=[]
    for q in p.glob('/sys/devices/system/cpu/cpufreq','policy*'):
        cpu.append({'policy':q.name,'related':p.read(q/'related_cpus'),'cur_kHz':p.read(q/'scaling_cur_freq'),'max_kHz':p.read(q/'scaling_max_freq')})
    mem=filtered(p.read('/proc/meminfo') or '',r'^(?:MemTotal|MemAvailable|SwapTotal|SwapFree):')
    battery=[]
    for q in p.glob('/sys/class/power_supply','*'):
        if p.read(q/'type')!='Battery':continue
        battery.append({n:p.read(q/n) for n in ('status','capacity','health','voltage_now','current_now','temp')})
    online=p.read('/sys/devices/system/cpu/online')
    good_temps=[q for q in t if str(q['temperature_mC']).lstrip('-').isdigit()]
    valid_gpu=[q for q in df if q['driver']=='panfrost' and all(str(q[k]).isdigit() for k in ('current_Hz','min_Hz','max_Hz'))]
    gpu_range=bool(valid_gpu) and all(int(q['min_Hz'])<=int(q['current_Hz'])<=int(q['max_Hz']) for q in valid_gpu)
    checks={'eight_cpu_online':'PASS' if online=='0-7' else 'FAIL' if online else 'SKIP','temperature_values':'PASS' if good_temps else 'SKIP','gpu_frequency_in_declared_range':'PASS' if gpu_range else 'FAIL' if valid_gpu else 'SKIP','fast_charge':'NEEDS_MANUAL','active_performance':'NEEDS_MANUAL'}
    return ('FAIL' if 'FAIL' in checks.values() else 'NEEDS_MANUAL' if good_temps or valid_gpu or cpu or mem else 'SKIP',{'thermal':t,'devfreq':df,'cpu':cpu,'memory':mem,'battery':battery,'online_cpus':online,'passive_no_load':True,'checks':checks})
def storage(p):
    x=p.command('lsblk',['lsblk','-J','-b','-o','NAME,TYPE,SIZE,FSTYPE,RO'],8)
    y=p.command('root_filesystem',['findmnt','-n','-o','MAJ:MIN,FSTYPE','/'],5)
    try: data=json.loads(x).get('blockdevices',[])
    except (TypeError,ValueError):data=[]
    # No disk contents, UUID, serial, mount paths, file list.
    parts={}
    for disk in data:
        if disk.get('name')=='sda':
            for child in disk.get('children',[]):
                if child.get('name') in ('sda39','sda41'):parts[child['name']]={k:child.get(k) for k in ('name','size','fstype','ro')}
    root=y.strip()[:120] if re.fullmatch(r'\s*\d+:\d+\s+\w+\s*',y) else None
    exact=(parts.get('sda39',{}).get('size')==49999249408 and parts.get('sda41',{}).get('size')==50000297984 and parts.get('sda39',{}).get('fstype')=='ext4' and parts.get('sda41',{}).get('fstype')=='ntfs' and root=='259:23  ext4')
    if root:exact=exact or (root.split()==['259:23','ext4'] and parts.get('sda39',{}).get('size')==49999249408 and parts.get('sda39',{}).get('fstype')=='ext4' and parts.get('sda41',{}).get('size')==50000297984 and parts.get('sda41',{}).get('fstype')=='ntfs')
    return ('PASS' if exact else 'FAIL' if parts and root else 'SKIP',{'target_partitions':parts,'root_device_type':root,'ordinary_metadata_only':True,'throughput_test':'NEEDS_MANUAL'})
def wifi_bt(p):
    wifi=[]
    for q in p.glob('/sys/class/net','*'):
        if not (q/'wireless').exists() and not (q/'phy80211').exists():continue
        if not re.fullmatch(r'[a-zA-Z0-9_.-]+',q.name):continue
        x=p.command('wifi_link',['iw','dev',q.name,'link'],5)
        wifi.append({'interface':q.name,'operstate':p.read(q/'operstate'),'driver':p.driver(q/'device/driver'),
          'link':filtered(x,r'^\s*(?:freq:|signal:|tx bitrate:|rx bitrate:|Not connected\.)',8)})
    x=p.command('bt_show',['bluetoothctl','show'],6)
    b=filtered(x,r'^\s*(?:Powered|Discoverable|Pairable|Discovering):\s+(?:yes|no)\s*$',8)
    connected=any(any(x.startswith('signal:') for x in q['link']) and any(x.startswith('freq:') for x in q['link']) for q in wifi)
    return ('NEEDS_MANUAL' if wifi or b else 'SKIP',{'wifi':wifi,'wifi_link':'PASS' if connected else 'NOT_CONNECTED_OR_UNMEASURED','bluetooth':b,'pairing':'NEEDS_MANUAL','throughput':'NEEDS_MANUAL','no_scan_no_throughput_test':True,'no_ssid_mac_ip':True})
def boot(p):
    # Legacy boot-splash-audit reads journals; deliberately replace that invocation
    # with a narrow service property query and flag booleans. No logs collected.
    cmd=p.read('/proc/cmdline') or ''
    x={}
    for u in ('plymouth-start.service','plymouth-switch-root.service','plymouth-quit.service','plymouth-quit-wait.service'):
        y=p.command(u,['systemctl','show',u,'--property=LoadState,ActiveState,SubState,Result,ExecMainCode,ExecMainStatus','--no-pager'],3)
        x[u]=filtered(y,r'^(?:LoadState|ActiveState|SubState|Result|ExecMainCode|ExecMainStatus)=')
    observed=bool(any(x.values())); failed=any(any(v.startswith('Result=') and v!='Result=success' for v in rows) for rows in x.values())
    return ('FAIL' if failed else 'NEEDS_MANUAL' if observed else 'SKIP',{'flags':{f:f in cmd.split() for f in ('quiet','splash','systemd.show_status=false','rd.systemd.show_status=false','plymouth.debug')},'units':x,'appearance_manual':True})
def sensor_osk(p):
    sensors=[]
    for q in p.glob('/sys/bus/iio/devices','iio:device*'):
        sensors.append({'provider':q.name,'name':p.read(q/'name'),'has_accelerometer':(q/'in_accel_x_raw').exists(),'has_mount_matrix':(q/'in_accel_mount_matrix').exists()})
    x=p.command('sensor_proxy',['gdbus','call','--system','--dest','net.hadess.SensorProxy','--object-path','/net/hadess/SensorProxy','--method','org.freedesktop.DBus.Properties.GetAll','net.hadess.SensorProxy'],4)
    s={}
    for n in ('HasAccelerometer','HasAmbientLight','HasProximity'):
        m=re.search("'"+n+"':\\s*<(true|false)>",x)
        if m:s[n]=m[1]=='true'
    m=re.search(r"'AccelerometerOrientation':\s*<'(normal|bottom-up|left-up|right-up|undefined)'>",x)
    if m:s['orientation']=m[1]
    x=p.command('osk_state',['gdbus','call','--session','--dest','org.kde.KWin','--object-path','/VirtualKeyboard','--method','org.freedesktop.DBus.Properties.GetAll','org.kde.kwin.VirtualKeyboard'],4)
    # Same strict property set as existing stage8; no interaction or protocol recording.
    o={}
    for n in ('active','visible','available','activeClientSupportsTextInput'):
        m=re.search("'"+n+"':\\s*<(true|false)>",x)
        if m:o[n]=m[1]=='true'
    inputs=[]
    for q in p.glob('/sys/class/input','input[0-9]*'):
        ab=p.read(q/'capabilities/abs')
        if not ab or not re.fullmatch(r'[0-9a-fA-F ]+',ab) or not any(int(v,16) for v in ab.split()):continue
        inputs.append({'node':q.name,'absolute_capability':ab,'properties':p.read(q/'properties'),'driver':p.driver(q/'device/driver')})
    return ('NEEDS_MANUAL' if sensors or s or o or inputs else 'SKIP',{'sensor_nodes':sensors,'sensor_proxy':s,'osk':o,'absolute_input_capabilities_only':inputs,'actual_rotation_and_popup_manual':True})
def usb(p):
    x=p.helper('usb-dock-passive-report.sh',35)
    lines=filtered(x,r'^(?:DWC3 dr_mode=|USB data-role class|USB role class count|Type-C port |MAX77705 extcon providers|MAX77705 charger health|USB non-root devices|RESULT=|MANUAL_OTG_TIMER=)')
    return ('NEEDS_MANUAL' if lines else 'SKIP',{'passive':lines,'host_readiness':'NOT_PROVEN' if 'RESULT=PERIPHERAL_ONLY' in lines else 'REVIEW_PASSIVE_RESULT','forced_role':False,'hotplug_manual':True})
def mfc(p):
    nodes=[]
    for q in p.glob('/sys/class/video4linux','video*'):
        n=p.read(q/'name')
        # Never open any video device, and never retain arbitrary camera names.
        if n in ('s5p-mfc-dec','s5p-mfc-enc'):
            nodes.append({'name':n,'node':q.name,'driver':p.driver(q/'device/driver'),'compatible':p.read(q/'device/of_node/compatible')})
    return ('SKIP',{'matching_codec_inventory_only':nodes,'provider_both_sysmmu_ownership_verified':False,
        'decode_launched':False,'reason':'No integrated standard-provider admission proven; passive inventory only.'})
def parse_cpu_ticks(text):
    try:
        row=next(x for x in text.splitlines() if x.startswith('cpu ')).split()[1:9]
        v=list(map(int,row));return sum(v),v[3]+v[4]
    except (StopIteration,ValueError,IndexError):return None

def parse_core_ticks(text):
    out={}
    for row in text.splitlines():
        x=row.split()
        if not x or not re.fullmatch(r'cpu[0-7]',x[0]):continue
        try:v=list(map(int,x[1:9]));out[x[0]]=(sum(v),v[3]+v[4])
        except (ValueError,IndexError):continue
    return out

def parse_sda_io(text):
    # Linux documented /proc/diskstats fields, cumulative and metadata only.
    for row in text.splitlines():
        x=row.split()
        if len(x)>=14 and x[2]=='sda':
            try:return {'read_sectors':int(x[5]),'write_sectors':int(x[9]),'io_ms':int(x[12])}
            except ValueError:return None
    return None

def interaction(p,samples=12,interval=1.0):
    print('12-second observation: open menu, scroll and switch app normally; no stress test.',flush=True)
    out=[]; prev=None; prevcores={}; previo=None
    for i in range(samples):
        if time.monotonic()+interval>=p.deadline:break
        first=time.monotonic(); cpu_text=p.read('/proc/stat') or ''; ticks=parse_cpu_ticks(cpu_text); cores=parse_core_ticks(cpu_text)
        io=parse_sda_io(p.read('/proc/diskstats') or '')
        gpu=[]
        for q in p.glob('/sys/class/devfreq','*'):
            if p.driver(q/'device/driver')=='panfrost':gpu.append(p.read(q/'cur_freq'))
        mem=filtered(p.read('/proc/meminfo') or '',r'^MemAvailable:')
        cpu_load=None
        if ticks and prev and ticks[0]>prev[0]:cpu_load=round(100*(1-(ticks[1]-prev[1])/(ticks[0]-prev[0])),2)
        core_busy={}
        for n,t in cores.items():
            before=prevcores.get(n)
            if before and t[0]>before[0]:core_busy[n]=round(100*(1-(t[1]-before[1])/(t[0]-before[0])),2)
        io_delta={k:io[k]-previo[k] for k in io if io and previo and io[k]>=previo[k]} if io and previo else {}
        cpu_freq={q.name:p.read(q/'scaling_cur_freq') for q in p.glob('/sys/devices/system/cpu/cpufreq','policy*') if re.fullmatch(r'policy[0-9]+',q.name)}
        prev=ticks;prevcores=cores;previo=io
        out.append({'monotonic_s':round(first,3),'cpu_busy_percent':cpu_load,'cpu_per_core_busy_percent':core_busy,'cpu_policy_kHz':cpu_freq,'gpu_Hz':gpu,'memory_available':mem,'sda_io_counter_delta':io_delta})
        if i+1<samples:time.sleep(max(0,interval-(time.monotonic()-first)))
    usable=sum(x['cpu_busy_percent'] is not None for x in out)
    return ('NEEDS_MANUAL' if usable>=samples-1 else 'SKIP',{'samples':out,'actual_duration_s':round(out[-1]['monotonic_s']-out[0]['monotonic_s'],3) if len(out)>1 else 0,'cpu_delta_samples':usable,'frame_cadence_measured':False,'user_interaction_not_recorded':True,'measurement':'CPU busy deltas/per-core/policy frequency, GPU frequency, memory and ordinary sda I/O counters observed, not FPS or disk throughput benchmark'})

STAGES=(('identity',identity),('packages',packages),('audio_graphics',audio_graphics),('display',display),('interaction',interaction),('power',power),('storage',storage),('wifi_bt',wifi_bt),('boot',boot),('sensor_osk',sensor_osk),('usb',usb),('mfc',mfc))

LABELS={'identity':'Модель, ядро и Device Tree','packages':'Пакеты и версии','audio_graphics':'Звук, GPU и яркость','display':'Реальные режимы экрана','power':'CPU, память, GPU частоты и температура','storage':'Разделы (метаданные)','wifi_bt':'Wi-Fi и Bluetooth без сканирования','boot':'Параметры загрузки и Plymouth','sensor_osk':'Датчики и состояние экранной клавиатуры','usb':'USB, Type-C и питание','mfc':'Пассивная проверка видеокодека'}

def step(p,name,fun):
    p.calls=[];started=now()
    try:
        if time.monotonic()>=p.deadline: stat,data='SKIP',{'reason':'global budget exhausted'}
        else: stat,data=fun(p)
        if any(c['result']=='timeout' for c in p.calls):
            stat='FAIL'
        if stat=='SKIP' and any(c['result']=='exited' and c['exit_code'] not in (0,None) for c in p.calls):
            stat='FAIL'
    except Exception as e:stat,data='FAIL',{'error_class':type(e).__name__}
    return {'stage':name,'status':stat,'started':started,'ended':now(),'commands':p.calls,'data':data}

def save(dest,report):
    tmp=dest.with_suffix('.tmp')
    with tmp.open('w',encoding='utf-8') as f:json.dump(report,f,ensure_ascii=False,indent=2);f.write('\n')
    os.replace(tmp,dest)

def acquire_lock(base):
    fd=os.open(base/'.auto-run.lock',os.O_RDWR|os.O_CREAT|os.O_NOFOLLOW,0o600)
    try:
        st=os.fstat(fd)
        if not stat.S_ISREG(st.st_mode) or st.st_uid!=os.geteuid():raise OSError('invalid lock owner/type')
        fcntl.flock(fd,fcntl.LOCK_EX|fcntl.LOCK_NB)
        return fd
    except BlockingIOError:
        os.close(fd);return None
    except Exception:
        os.close(fd);raise

def main():
    if sys.platform!='linux' or os.geteuid()==0:
        print('Требуется обычный сеанс Linux обычного пользователя, без root.');return 2
    os.umask(0o077)
    base=Path(BASE).expanduser(); r=base/'reports'
    if any(x.is_symlink() or not x.is_dir() or x.stat().st_uid!=os.geteuid() for x in (base,r)):return 2
    try: lockfd=acquire_lock(base)
    except OSError:return 2
    if lockfd is None:
        print('Diagnostic run already active; duplicate ignored.',flush=True);return 0
    run_dir=Path(tempfile.mkdtemp(prefix='auto-',dir=r)); dest=run_dir/'report.json'
    p=Probe(base)
    report={'schema':2,'started':now(),'complete':False,'target':'SM-G973F beyond1lte Exynos9820','stages':[],
        'manual':[{'id':k,'status':'NEEDS_MANUAL','instruction':v} for k,v in MANUAL.items()],
        'meaning':'PASS means the named explicit check passed; NEEDS_MANUAL means observable data does not establish the requested physical function; SKIP means unavailable/not safe; FAIL means a verified check failed. No measured FPS or throughput claim.'}
    save(dest,report)
    try:
        for i,(name,fun) in enumerate(STAGES,1):
            print(f'[{i}/{len(STAGES)}] {LABELS.get(name,name)}',flush=True)
            row=step(p,name,fun);report['stages'].append(row);save(dest,report)
            print(row['status'],flush=True)
            if name=='identity' and row['status']!='PASS':
                for rest,_ in STAGES[i:]:
                    report['stages'].append({'stage':rest,'status':'SKIP','started':now(),'ended':now(),'commands':[],'data':{'reason':'target not verified'}})
                break
        report['complete']=True
    except KeyboardInterrupt:
        report['interrupted']=True
    finally:
        report['ended']=now();save(dest,report);os.close(lockfd)
    print('Отчёт сохранён:',dest)
    for k,v in MANUAL.items():print(v)
    print('Автоматическая часть завершена' if report['complete'] else 'Автоматическая часть прервана; сохранён частичный отчёт.')
    return 0 if report['complete'] and all(s['status']!='FAIL' for s in report['stages']) else 1
if __name__=='__main__':sys.exit(main())
