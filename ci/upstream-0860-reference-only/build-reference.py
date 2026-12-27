#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-2.0-only
"""Upstream 0860 reference-only source build; NOT installable on project phone."""
import pathlib,os,sys,json,hashlib,tarfile,gzip,lzma,subprocess,tempfile,urllib.request,shutil,re
HERE=pathlib.Path(__file__).resolve().parent
LOCK=HERE/'toolchain-locks'
W=pathlib.Path(os.environ['RUNNER_TEMP'])/'g973f-upstream-0860-reference'
assert not W.exists()
W.mkdir()
def digest(p):
 h=hashlib.sha256()
 with p.open('rb') as f:
  for b in iter(lambda:f.read(1024*1024),b''):h.update(b)
 return h.hexdigest()
def need(x,msg):
 if not x:raise RuntimeError(msg)
def verify(p,n,h):
 need(p.is_file() and p.stat().st_size==int(n) and digest(p)==h,'exact file mismatch: '+p.name)
 return p
def download(url,p,n,h):
 need(url.startswith('https://') and not p.exists(),'unsafe download target')
 with urllib.request.urlopen(urllib.request.Request(url,headers={'User-Agent':'G973F-exact-public-CI'}),timeout=120) as r,p.open('xb') as f:shutil.copyfileobj(r,f)
 return verify(p,n,h)
def fields(text):
 a=[]
 for para in text.split('\n\n'):
  d={}
  for l in para.splitlines():
   if l and not l.startswith((' ','\t')) and ': ' in l:
    k,v=l.split(': ',1);need(k not in d,'duplicate package field');d[k]=v
  if d:a.append(d)
 return a
def exact_record(rows,w):
 keys=('Package','Version','Architecture','Filename','Size','SHA256')
 need(sum(all(str(r.get(k))==str(w[k]) for k in keys) for r in rows)==1,'missing exact signed package metadata '+w['Package'])
groups=json.loads((LOCK/'toolchain-trust.lock.json').read_text())['groups']
release_urls={'llvm19':'https://apt.llvm.org/noble/dists/llvm-toolchain-noble-19/','pahole132':'https://snapshot.debian.org/archive/debian/20261225T150000Z/dists/sid/'}
tc=W/'tc';tc.mkdir()
for group in groups:
 name=group['name'];dst=tc/group['rootDir'];dst.mkdir()
 wants=json.loads((LOCK/group['packageLock']).read_text())
 records=None
 if 'release' in group:
  u=release_urls[name]
  rel=download(u+'InRelease',W/group['release'],group['releaseBytes'],group['releaseSha256'])
  idx=download(u+group['signedIndexPath'],W/group['index'],group['indexBytes'],group['indexSha256'])
  with tempfile.TemporaryDirectory() as home:
   os.chmod(home,0o700)
   for key in group['keys']:subprocess.run(['gpg','--no-options','--batch','--homedir',home,'--import',str(LOCK/key)],check=True,capture_output=True)
   r=subprocess.run(['gpg','--no-options','--batch','--homedir',home,'--status-fd','2','--decrypt',str(rel)],capture_output=True,text=True)
   status=[x.split() for x in r.stderr.splitlines() if x.startswith('[GNUPG:] ')]
   valid=[x[2].upper() for x in status if len(x)>2 and x[1]=='VALIDSIG']
   bad={'BADSIG','ERRSIG','EXPSIG','EXPKEYSIG','REVKEYSIG','KEYEXPIRED','SIGEXPIRED'}
   need(r.returncode==0 and sorted(valid)==sorted(group['validSigners']) and not any(len(x)>1 and x[1] in bad for x in status),'metadata signature mismatch')
   section=False;hits=[]
   for line in r.stdout.splitlines():
    if line=='SHA256:':section=True;continue
    if section and not line.startswith(' '):section=False
    if section:
     z=line.split()
     if len(z)==3 and z[2]==group['signedIndexPath']:hits.append((z[0],int(z[1])))
   need(hits==[(group['indexSha256'],group['indexBytes'])],'signed index digest mismatch')
  data=gzip.decompress(idx.read_bytes()) if idx.suffix=='.gz' else lzma.decompress(idx.read_bytes())
  records=fields(data.decode())
 for x in wants:
  if records is not None:exact_record(records,x);url=group['origin']+x['Filename']
  else:
   # Exact versions must remain in normal Ubuntu signed APT metadata.
   r=subprocess.check_output(['apt-cache','show',x['Package']+'='+x['Version']],text=True)
   exact_record(fields(r),x);url='https://archive.ubuntu.com/ubuntu/'+x['Filename']
  pkg=download(url,W/pathlib.PurePosixPath(x['Filename']).name,x['Size'],x['SHA256'])
  subprocess.run(['dpkg-deb','--extract',str(pkg),str(dst)],check=True)
  pkg.unlink()
 print('EXACT TOOLCHAIN GROUP',name,len(wants),flush=True)
arc=download('https://codeload.github.com/omnipha/linux-samsung-s10-exynos9820/tar.gz/0860dabd419c9e1bf5b5606ee6750e9ce1478ec5',W/'0860.tar.gz',272633755,'70bea8d1b452162da783e1fcabeb36eb754bd6992062893e82d9fb03883a9cc5')
with tarfile.open(arc,'r:gz') as t:
 for m in t.getmembers():
  p=pathlib.PurePosixPath(m.name)
  need(not p.is_absolute() and '..' not in p.parts and not m.isdev() and not m.isfifo(),'unsafe source archive')
 t.extractall(W,filter='data')
src=W/'linux-samsung-s10-exynos9820-0860dabd419c9e1bf5b5606ee6750e9ce1478ec5'
def git_blob(p):
 b=p.read_bytes()
 return hashlib.sha1(b'blob '+str(len(b)).encode()+b'\0'+b).hexdigest()
for p,h in [('arch/arm64/configs/beyond2lte_defconfig','6e2479b549f7548654c02f9846ab36c8d899f36b'),('arch/arm64/boot/dts/exynos/exynos9820-beyond1lte.dts','7b2143f447464309d638db8f3a8a430b27b8641a'),('COPYING','a635a38ef9405fdfcfe97f3a435393c1e9cae971')]:
 need(git_blob(src/p)==h,'exact upstream blob mismatch '+p)
print('REFERENCE ONLY: upstream FHANDLE off; modem status okay; NEVER install on project phone',flush=True)
need('# CONFIG_FHANDLE is not set' in (src/'arch/arm64/configs/beyond2lte_defconfig').read_text(),'unexpected defconfig')
need(re.search(r'&modem\s*\{\s*status\s*=\s*"okay";',(src/'arch/arm64/boot/dts/exynos/exynos9820-beyond1lte.dts').read_text()),'unexpected modem source status')
out=W/'out';out.mkdir()
llvm=tc/'llvm19-root/usr/lib/llvm-19/bin';sysroot=tc/'cross-sysroot-root';pahole=tc/'pahole132-root/usr/bin/pahole'
env=os.environ.copy();env['PATH']=str(llvm)+':/usr/local/sbin:/usr/local/bin:/usr/sbin:/usr/bin:/sbin:/bin';env['LD_LIBRARY_PATH']=str(tc/'llvm19-root/usr/lib/x86_64-linux-gnu')+':'+str(tc/'pahole132-root/usr/lib/x86_64-linux-gnu');env.update(KBUILD_BUILD_USER='upstream-ref',KBUILD_BUILD_HOST='ci')
def run(a,**kw):subprocess.run([str(x) for x in a],env=env,check=True,**kw)
for p,ver in [(llvm/'clang','19.1.7'),(llvm/'ld.lld','19.1.7'),(pahole,'1.32')]:
 s=subprocess.check_output([str(p),'--version'],env=env,text=True);need(ver in s,'tool mismatch');print(s.splitlines()[0])
need(shutil.which('rustc',path=env['PATH']) is None,'unexpected Rust compiler in scoped PATH')
need(subprocess.check_output(['dpkg-query','-W','-f=${Version}','binutils-aarch64-linux-gnu'],text=True).strip()=='2.42-4ubuntu2.12','target linker package differs')
linkcmd=[str(llvm/'clang'),'--sysroot='+str(sysroot),'--gcc-toolchain='+str(sysroot/'usr'),'--target=aarch64-linux-gnu','-fintegrated-as']
run([src/'scripts/cc-can-link.sh']+linkcmd)
print('REAL UPSTREAM TARGET CC-CAN-LINK PASS',flush=True)
common=['ARCH=arm64','LLVM='+str(llvm)+'/', 'CC='+str(llvm/'clang')+' --sysroot='+str(sysroot)+' --gcc-toolchain='+str(sysroot/'usr'),'PAHOLE='+str(pahole),'LOCALVERSION=-g0860dabd419c']
args=['make','-C',src,'O='+str(out)]+common
run(args+['beyond2lte_defconfig'])
need('# CONFIG_FHANDLE is not set' in (out/'.config').read_text(),'upstream config not expected')
print('REFERENCE CONFIG GENERATED SHA',digest(out/'.config'),flush=True)
run(args+['-j4','Image','modules','dtbs'])
release=(out/'include/config/kernel.release').read_text().strip()
need(release.startswith('7.3.8-g0860dabd419c'),'unexpected reference kernel release')
root=W/'install';root.mkdir();run(args+['INSTALL_MOD_PATH='+str(root),'modules_install'])
mr=root/'lib/modules'/release
for name in ['build','source']:
 p=mr/name
 if p.is_symlink():p.unlink()
run(['depmod','-b',root,release])
raw=list(out.rglob('*.ko')); installed=list(mr.rglob('*.ko.zst'))
need(raw and len(raw)==len(installed) and len({p.name for p in raw})==len(raw),'module closure count or duplicate')
by_name={p.name.removesuffix('.zst'):p for p in installed}
exports={l.split()[1]:l.split()[0].lower() for l in (out/'Module.symvers').read_text().splitlines() if l.strip()}
proof=[]
for p in sorted(raw):
 need('AArch64' in subprocess.check_output(['readelf','-h',str(p)],text=True),'module ELF mismatch')
 sec=subprocess.check_output(['readelf','-SW',str(p)],text=True);need('.BTF ' in sec and '__versions ' in sec,'module BTF/CRC missing')
 ver=subprocess.check_output(['modinfo','-F','vermagic',str(p)],text=True).strip();need(ver.split()[0]==release,'vermagic mismatch')
 imports=[l.split() for l in subprocess.check_output(['modprobe','--dump-modversions',str(p)],text=True).splitlines() if l.strip()]
 need(all(exports.get(sym)==crc.lower() for crc,sym in imports),'module import CRC mismatch')
 payload=subprocess.check_output(['zstd','-dc',str(by_name[p.name])])
 need(hashlib.sha256(payload).hexdigest()==digest(p),'compressed module bytes mismatch')
 proof.append({'module':p.name,'sha256':digest(p),'crc_count':len(imports),'vermagic':ver})
artifact=pathlib.Path(os.environ['GITHUB_WORKSPACE'])/'upstream-0860-reference-only';artifact.mkdir()
im=out/'arch/arm64/boot/Image';dt=out/'arch/arm64/boot/dts/exynos/exynos9820-beyond1lte.dtb'
with im.open('rb') as f:need(f.read(64)[56:60]==b'ARM\x64','Image magic')
with dt.open('rb') as f:need(f.read(4)==b'\xd0\x0d\xfe\xed','DTB magic')
shutil.copyfile(im,artifact/'Image');shutil.copyfile(dt,artifact/'exynos9820-beyond1lte.dtb')
with tarfile.open(artifact/'reference-modules.tar.gz','w:gz') as t:t.add(mr,arcname='usr/lib/modules/'+release)
shutil.copyfile(out/'.config',artifact/'config');shutil.copyfile(out/'Module.symvers',artifact/'Module.symvers')
(artifact/'proof.json').write_text(json.dumps({'scope':'REFERENCE ONLY; unmodified upstream source, FHANDLE off, modem enabled; NOT installable on project phone; no firmware or initramfs; author build metadata not fully available','source_commit':'0860dabd419c9e1bf5b5606ee6750e9ce1478ec5','source_archive_sha':digest(arc),'release':release,'modules':proof,'total_crc':sum(p['crc_count'] for p in proof),'author_reference_module_count':48,'actual_module_count':len(proof),'author_reference_dtb_size':67097,'actual_dtb_size':dt.stat().st_size},indent=2)+'\n')
files=sorted(artifact.iterdir());(artifact/'SHA256SUMS').write_text(''.join(f'{digest(p)}  {p.name}\n' for p in files))
need(sum(p.stat().st_size for p in artifact.iterdir())<=100_000_000,'artifact cap exceeded')
print('REFERENCE ONLY BUILD PASS',len(proof),'modules; author expected 48; actual DTB',dt.stat().st_size,'author expected 67097',flush=True)
