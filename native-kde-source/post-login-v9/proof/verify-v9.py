from pathlib import Path
import subprocess, hashlib, tarfile, io
import sys
n=Path(sys.argv[1])
r='7.2.0-rc2-gcf43bd497a47-fhandle-s10v9'
out=n/'out-v9'; root=n/'v9-root'/'usr/lib/modules'/r
def run(*args): return subprocess.check_output(args,text=True)
def sha(b): return hashlib.sha256(b).hexdigest()
exports={line.split()[1]:line.split()[0].lower() for line in (out/'Module.symvers').read_text().splitlines() if line.strip()}
raw=list(out.rglob('*.ko'))+[n/'sensor-module-v9/bcm4773_sensorhub.ko',n/'decon-module-v9/exynos9820-decon.ko']
assert len(raw)==24 and len({p.name for p in raw})==24
installed=list(root.rglob('*.ko.zst')); assert len(installed)==24
installed_by_name={p.name.removesuffix('.zst'):p for p in installed}
count=0
for p in sorted(raw):
 h=run('readelf','-h',str(p)); assert 'AArch64' in h
 sections=run('readelf','-SW',str(p)); assert '.BTF ' in sections and '__versions ' in sections
 ver=run('modinfo','-F','vermagic',str(p)).strip(); assert ver.split()[0]==r
 imp=[line.split() for line in run('modprobe','--dump-modversions',str(p)).splitlines() if line.strip()]
 mismatch=[(crc,sym,exports.get(sym)) for crc,sym in imp if exports.get(sym)!=crc.lower()]; assert not mismatch,(p,mismatch)
 staged=installed_by_name[p.name]; bytes_=subprocess.check_output(['zstd','-dc',str(staged)]); assert sha(bytes_)==sha(p.read_bytes())
 count+=len(imp); print(f'{p.name}: ARM64, BTF, CRC {len(imp)}/{len(imp)}, exact compressed roundtrip, SHA256 {sha(bytes_)}')
archive=n/f'v9-modules-{r}.tar.gz'; files=[p for p in root.rglob('*') if p.is_file()]
with tarfile.open(archive,'r:gz') as t:
 members=[m for m in t.getmembers() if m.isfile()]; assert len(members)==len(files)==37
 for m in members:
  assert (n/'v9-root'/m.name).read_bytes()==t.extractfile(m).read()
print(f'PASS 24/24 ELF ARM64/BTF/vermagic/CRC, {count} total referenced symbol CRCs; 37/37 tar members exact; archive SHA256 {sha(archive.read_bytes())}')
