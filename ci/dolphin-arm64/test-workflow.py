from pathlib import Path
import yaml,hashlib,base64
r=Path(__file__).parent
p=yaml.load((r/'native-dolphin-arm64.yml').read_text(),Loader=yaml.BaseLoader)
assert set(p['on'])=={'workflow_dispatch'} and p['permissions']=={'contents':'read'}
assert p['on']['workflow_dispatch']['inputs']['upload_artifact']['default']=='false'
j=p['jobs']['dolphin'];assert j['runs-on']=='ubuntu-24.04-arm' and j['timeout-minutes']=='120' and j['if']=='github.event.repository.private == false'
assert len(j['steps'])==4 and j['steps'][0]['with']['persist-credentials']=='false'
assert j['steps'][-1]['with']['retention-days']=='1'
for f,h in [('PKGBUILD','cefa681668e2d9d0b2ba256a6b42a6247566738be277cdb0ee2dc3364e972779'),('native-arm-dolphin-pins.txt','6297dec949c07ba6a82b4b0567bfce20d77b41b506423561f06c692442244d73'),('dolphin-touch-doubletap.patch','a3d8ec5e1910f8c09a2579d2a15113361a2630e62ae893de9cd405a3fe17eaf8')]:assert hashlib.sha256((r/f).read_bytes()).hexdigest()==h
for f,h in [('archlinuxarm.gpg.b64','6ce771e853f04a38a5b533cb33e61f877b9b06b58b6db051eb8a15d737a2332f'),('kde-dolphin-signer-public.gpg.b64','bd367f0208cf3922038d274fe8fa09913b93fe9816b58fd05c03c000b8ce91d9')]:assert hashlib.sha256(base64.b64decode((r/f).read_bytes())).hexdigest()==h
s=(r/'build-native-dolphin.sh').read_text()
assert 'LocalFileSigLevel' in s and 'Required TrustedOnly' in s and 'gpgv --status-fd' in s and 'pacman -U --needed' in s
assert '--nodeps' not in s and '--skippgpcheck' not in s and '100000000' in s
print('PASS workflow manual, standard ARM runner, source inputs exact, public keys exact, read-only token, storage cap')
