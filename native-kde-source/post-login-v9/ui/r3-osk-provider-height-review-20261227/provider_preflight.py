#!/usr/bin/env python3
"""Bounded ordinary-session, read-only OSK provider identity. Never see text/input/env."""
import hashlib,json,os,pathlib,re,shutil,stat,subprocess,sys,time
EXPECTED_DESKTOP='/usr/share/applications/org.kde.plasma.keyboard.desktop'
EXPECTED_STYLE='91d9e1c3f546a20d127903ea61ea231d0332e4029ec919e2d042955617887ced'
PACKAGES=('plasma-keyboard','qt6-virtualkeyboard','maliit-keyboard','kwin','plasma-workspace','systemsettings','sddm')
FILES={'stock_style':'/usr/lib/qt6/qml/QtQuick/VirtualKeyboard/Styles/Breeze/style.qml','greeter_panel':'/usr/share/sddm/themes/breeze/QtVirtualKeyboard.qml','greeter_style30':'/usr/lib/qt6/qml/QtQuick/VirtualKeyboard/Styles/S10GreeterBreeze/style.qml','greeter_style33':'/usr/lib/qt6/qml/QtQuick/VirtualKeyboard/Styles/S10GreeterBreeze33/style.qml','locker':'/usr/share/plasma/shells/org.kde.plasma.desktop/contents/lockscreen/LockScreenUi.qml','desktop':EXPECTED_DESKTOP}
def classify_config(raw):
    s=raw.strip();return 'plasma-keyboard-native' if s==EXPECTED_DESKTOP else 'unset' if not s else 'other-or-custom'
def classify_mode(raw):return {'0':'Never','1':'NonMouseInput','2':'AnyInput'}.get(raw.strip(),'unknown')
def parse_packages(raw):
    out={}
    for line in raw.splitlines():
        pair=line.split()
        if len(pair)==2 and pair[0] in PACKAGES and re.fullmatch(r'[0-9A-Za-z:._+\-]+',pair[1]):out[pair[0]]=pair[1]
    return out

def classify_provider(config,pkgs,proc,style,desktop):
    if config!='plasma-keyboard-native':return 'OTHER_OR_UNKNOWN_CONFIGURATION'
    if pkgs.get('plasma-keyboard')!='6.8.4-1' or pkgs.get('qt6-virtualkeyboard')!='6.12.1-1':return 'PACKAGE_VERSION_MISMATCH_OR_UNKNOWN'
    if style.get('sha256')!=EXPECTED_STYLE or not desktop.get('exact_native_entry'):return 'STYLE_OR_DESKTOP_MISMATCH_OR_UNKNOWN'
    if proc.get('native_same_uid',0)<1:return 'CONFIG_AND_PACKAGES_MATCH_RUNTIME_NOT_OBSERVED'
    return 'NATIVE_PROVIDER_IDENTITY_OBSERVED_NOT_OSK_FUNCTIONAL_PROOF'

class Probe:
    def __init__(self,total=24):self.deadline=time.monotonic()+total;self.calls=[]
    def call(self,label,argv):
        left=self.deadline-time.monotonic()
        if left<=0 or not shutil.which(argv[0]):self.calls.append({'id':label,'result':'budget-or-missing','exit_code':None});return ''
        try:
            x=subprocess.run(argv,stdin=subprocess.DEVNULL,stdout=subprocess.PIPE,stderr=subprocess.DEVNULL,encoding='utf-8',errors='replace',timeout=min(left,4),check=False)
            self.calls.append({'id':label,'result':'exited','exit_code':x.returncode});return x.stdout[:8192]
        except (OSError,subprocess.TimeoutExpired):self.calls.append({'id':label,'result':'unavailable-or-timeout','exit_code':None});return ''

def fingerprint(path,desktop=False):
    p=pathlib.Path(path)
    try:
        s=p.lstat()
        if not stat.S_ISREG(s.st_mode) or s.st_size>131072:return {'result':'unexpected-type-or-size'}
        fd=os.open(p,os.O_RDONLY|getattr(os,'O_NOFOLLOW',0))
        with os.fdopen(fd,'rb') as f:
            actual=os.fstat(f.fileno())
            if not stat.S_ISREG(actual.st_mode) or (actual.st_dev,actual.st_ino,actual.st_size)!=(s.st_dev,s.st_ino,s.st_size):return {'result':'changed-or-truncated'}
            raw=f.read(131073)
        if len(raw)!=s.st_size:return {'result':'changed-or-truncated'}
        out={'result':'observed','sha256':hashlib.sha256(raw).hexdigest(),'size':s.st_size,'uid':s.st_uid,'gid':s.st_gid,'mode':oct(stat.S_IMODE(s.st_mode))}
        if desktop:
            lines=raw.decode('utf-8','replace').splitlines();out['exact_native_entry']='Exec=plasma-keyboard' in lines and 'X-KDE-Wayland-VirtualKeyboard=true' in lines
        return out
    except OSError:return {'result':'absent-or-unreadable'}

def process_counts(raw):
    out={'native_same_uid':0,'other_or_unavailable':0}
    # pgrep -x -u limits to one named process from the current user. Do not retain PIDs or cmdline/env.
    for line in raw.splitlines()[:16]:
        if not re.fullmatch(r'[0-9]+',line.strip()):continue
        try:
            p=pathlib.Path('/proc')/line.strip();uid=p.stat().st_uid
            exe=os.readlink(p/'exe') if uid==os.getuid() else ''
            if uid==os.getuid() and exe=='/usr/bin/plasma-keyboard':out['native_same_uid']+=1
            else:out['other_or_unavailable']+=1
        except OSError:out['other_or_unavailable']+=1
    return out

def exact_target(sysroot=pathlib.Path('/sys')):
    try: c=(sysroot/'firmware/devicetree/base/compatible').read_bytes().split(b'\0')
    except OSError: return False
    return b'samsung,beyond1lte' in c and b'samsung,exynos9820' in c

def main():
    if sys.platform!='linux' or os.getuid()==0 or os.environ.get('XDG_SESSION_TYPE')!='wayland' or not exact_target():
        print(json.dumps({'status':'SKIP_WRONG_SESSION'}));return 2
    p=Probe();config=classify_config(p.call('inputmethod',['kreadconfig6','--file','kwinrc','--group','Wayland','--key','InputMethod']))
    mode=classify_mode(p.call('mode',['kreadconfig6','--file','kwinrc','--group','Wayland','--key','VirtualKeyboardMode']))
    pkgs=parse_packages(p.call('versions',['pacman','-Q',*PACKAGES]));proc=process_counts(p.call('named_provider',['pgrep','-u',str(os.getuid()),'-x','plasma-keyboard']))
    fingerprints={k:fingerprint(v,k=='desktop') for k,v in FILES.items()}
    print(json.dumps({'schema':1,'scope':'ordinary session metadata only, no input, text, environment, commands or raw log capture','status':classify_provider(config,pkgs,proc,fingerprints['stock_style'],fingerprints['desktop']),'config':config,'mode':mode,'packages':pkgs,'provider_counts':proc,'files':fingerprints,'commands':p.calls,'native_height_and_popup':'NEEDS_MANUAL'},ensure_ascii=False,indent=2));return 0
if __name__=='__main__':raise SystemExit(main())