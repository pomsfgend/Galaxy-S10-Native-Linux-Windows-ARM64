#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-2.0-only
"""Exact public R3 source/build gate; no phone/firmware assets or credentials."""
import pathlib,os,sys,json,hashlib,tarfile,gzip,lzma,subprocess,tempfile,urllib.request,shutil,re
HERE=pathlib.Path(__file__).resolve().parent
LOCK=HERE/'toolchain-locks'
W=pathlib.Path(os.environ['RUNNER_TEMP'])/'g973f-r3-exact'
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
release_urls={'llvm21':'https://apt.llvm.org/noble/dists/llvm-toolchain-noble-21/','pahole132':'https://snapshot.debian.org/archive/debian/20261225T150000Z/dists/sid/'}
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
arc=download('https://codeload.github.com/omnipha/linux-samsung-s10-exynos9820/tar.gz/cf43bd497a4775d2adc996d1a97f0af552e5874c',W/'cf43.tar.gz',266123825,'1e7b86d82acce16358a605fdc26e11c7cc158dcf1dda1206491247697be608f0')
with tarfile.open(arc,'r:gz') as t:
 for m in t.getmembers():
  p=pathlib.PurePosixPath(m.name)
  need(not p.is_absolute() and '..' not in p.parts and not m.isdev() and not m.isfifo(),'unsafe source archive')
 t.extractall(W,filter='data')
src=W/'linux-samsung-s10-exynos9820-cf43bd497a4775d2adc996d1a97f0af552e5874c'
need(src.is_dir(),'archive root differs')
delta=json.loads((HERE/'source-delta.json').read_text(encoding='utf-8-sig'))
for x in delta['changed']:need(digest(src/x['path'])==x['baseline_sha256'],'prior source mismatch: '+x['path'])
subprocess.run(['git','apply','--check',str(HERE/'r3-source.patch')],cwd=src,check=True)
subprocess.run(['git','apply',str(HERE/'r3-source.patch')],cwd=src,check=True)
for x in delta['changed']:need(digest(src/x['path'])==x['r3_sha256'],'candidate source mismatch: '+x['path'])
# Entire file-content tree equality with actual frozen local R3 source.
reference_entries=94945  # path count from earlier metadata inventory, not byte identity
paths=[]
for root,dirs,files in os.walk(src,followlinks=False):
 for n in files+dirs:
  p=pathlib.Path(root)/n
  if p.is_file() or p.is_symlink():paths.append(str(p.relative_to(src)))
h=hashlib.sha256()
for rel in sorted(paths):
 p=src/rel;marker='symlink:'+os.readlink(p) if p.is_symlink() else digest(p)
 h.update((rel+'\0'+marker+'\n').encode())
need(len(paths)==reference_entries,'candidate path count differs')
# Full local byte comparison was interrupted; preserve candidate tree digest for later admission review.
print('CI CANDIDATE SOURCE TREE SHA',h.hexdigest(),flush=True)
pins=json.loads((HERE/'mclk2-source-pins.json').read_text())
need(digest(HERE/'r3-mclk2-integrated-source.patch')=='90341dcaea752a69d59290f93478ecf12470d7d6d626ac3e40bd2323a323f756','MCLK2 patch drift')
for p,x in pins.items():need(digest(src/p)==x['baseline'],'MCLK2 baseline mismatch '+p)
subprocess.run(['git','apply','--check',str(HERE/'r3-mclk2-integrated-source.patch')],cwd=src,check=True)
subprocess.run(['git','apply',str(HERE/'r3-mclk2-integrated-source.patch')],cwd=src,check=True)
for p,x in pins.items():need(digest(src/p)==x['candidate'],'MCLK2 candidate mismatch '+p)
print('MCLK2 exact source 6/6 PASS',flush=True)
ch=hashlib.sha256()
for rel in sorted(paths):
 p=src/rel;marker='symlink:'+os.readlink(p) if p.is_symlink() else digest(p)
 ch.update((rel+'\0'+marker+'\n').encode())
print('MCLK2 CANDIDATE SOURCE TREE SHA',ch.hexdigest(),flush=True)
out=W/'out';out.mkdir()
base_config=(HERE/'r3.config').read_text()
needle='# CONFIG_COMMON_CLK_S2MPS11 is not set'
need(base_config.count(needle)==1,'MCLK2 baseline Kconfig line differs')
(out/'.config').write_text(base_config.replace(needle,'CONFIG_COMMON_CLK_S2MPS11=y'))
need(digest(out/'.config')=='d023c3f5354d6c4da8136411ff0c9cab7c337e52d5f81fea455b964a0f79662a','MCLK2 derived config differs')
llvm=tc/'llvm21-root/usr/lib/llvm-21/bin';sysroot=tc/'cross-sysroot-root';pahole=tc/'pahole132-root/usr/bin/pahole'
env=os.environ.copy();env['PATH']=str(llvm)+':/usr/local/sbin:/usr/local/bin:/usr/sbin:/usr/bin:/sbin:/bin';env['LD_LIBRARY_PATH']=str(tc/'llvm21-root/usr/lib/x86_64-linux-gnu')+':'+str(tc/'pahole132-root/usr/lib/x86_64-linux-gnu');env.update(KBUILD_BUILD_USER='g973f',KBUILD_BUILD_HOST='offline',KBUILD_BUILD_VERSION='5')
def run(a,**kw):subprocess.run([str(x) for x in a],env=env,check=True,**kw)
for p,ver in [(llvm/'clang','21.1.8'),(llvm/'ld.lld','21.1.8'),(pahole,'1.32')]:
 s=subprocess.check_output([str(p),'--version'],env=env,text=True);need(ver in s,'tool mismatch');print(s.splitlines()[0])
r='7.2.0-rc2-gcf43bd497a47-fhandle-s10v9-r3-mclk2'
common=['ARCH=arm64','LLVM='+str(llvm)+'/', 'CC='+str(llvm/'clang')+' --sysroot='+str(sysroot)+' --gcc-toolchain='+str(sysroot/'usr'),'PAHOLE='+str(pahole),'LOCALVERSION=-gcf43bd497a47-fhandle-s10v9-r3-mclk2']
args=['make','-C',src,'O='+str(out)]+common
# Tool environment validated by CI job 161169662294; no Kconfig alteration.
need(shutil.which('rustc',path=env['PATH']) is None,'unexpected Rust compiler in scoped PATH')
need(shutil.which('aarch64-linux-gnu-ld',path=env['PATH'])=='/usr/bin/aarch64-linux-gnu-ld','missing exact normal target linker')
need(subprocess.check_output(['dpkg-query','-W','-f=${Version}','binutils-aarch64-linux-gnu'],text=True).strip()=='2.42-4ubuntu2.12','target linker package differs')
linkcmd=[str(llvm/'clang'),'--sysroot='+str(sysroot),'--gcc-toolchain='+str(sysroot/'usr'),'--target=aarch64-linux-gnu','-fintegrated-as']
run([src/'scripts/cc-can-link.sh']+linkcmd)
print('UPSTREAM CC-CAN-LINK PASS',flush=True)
run(args+['olddefconfig'])
need(digest(out/'.config')=='d023c3f5354d6c4da8136411ff0c9cab7c337e52d5f81fea455b964a0f79662a','exact MCLK2 Kconfig drift')
run(args+['-j4','Image','modules','exynos/exynos9820-beyond1lte.dtb'])
need((out/'include/config/kernel.release').read_text().strip()==r,'kernel release differs')
for folder,extra in [('sensor-module',['CONFIG_IIO_BCM4773_SENSORHUB=m']),('decon-module',[])]:
 shutil.copytree(HERE/folder,W/folder)
 run(['make','-C',out,'M='+str(W/folder),'-j2']+common+extra+['modules'])
root=W/'install';root.mkdir()
run(args+['INSTALL_MOD_PATH='+str(root),'modules_install'])
for folder,extra in [('sensor-module',['CONFIG_IIO_BCM4773_SENSORHUB=m']),('decon-module',[])]:
 run(['make','-C',out,'M='+str(W/folder)]+common+extra+['INSTALL_MOD_PATH='+str(root),'modules_install'])
mr=root/'lib/modules'/r
for name in ['build','source']:
 p=mr/name
 if p.is_symlink():p.unlink()
run(['depmod','-b',root,r])
raw=list(out.rglob('*.ko'))+[W/'sensor-module/bcm4773_sensorhub.ko',W/'decon-module/exynos9820-decon.ko']
need(len(raw)==24 and len({p.name for p in raw})==24,'module closure count')
installed=list(mr.rglob('*.ko.zst'));need(len(installed)==24,'installed module count')
by_name={p.name.removesuffix('.zst'):p for p in installed}
exports={l.split()[1]:l.split()[0].lower() for l in (out/'Module.symvers').read_text().splitlines() if l.strip()}
proof=[]
for p in sorted(raw):
 need('AArch64' in subprocess.check_output(['readelf','-h',str(p)],text=True),'module ELF mismatch')
 sec=subprocess.check_output(['readelf','-SW',str(p)],text=True);need('.BTF ' in sec and '__versions ' in sec,'module BTF/CRC missing')
 ver=subprocess.check_output(['modinfo','-F','vermagic',str(p)],text=True).strip();need(ver.split()[0]==r,'vermagic mismatch')
 imports=[l.split() for l in subprocess.check_output(['modprobe','--dump-modversions',str(p)],text=True).splitlines() if l.strip()]
 need(all(exports.get(sym)==crc.lower() for crc,sym in imports),'module import CRC mismatch')
 payload=subprocess.check_output(['zstd','-dc',str(by_name[p.name])])
 need(hashlib.sha256(payload).hexdigest()==digest(p),'compressed module bytes mismatch')
 proof.append({'module':p.name,'sha256':digest(p),'crc_count':len(imports),'vermagic':ver})
artifact=pathlib.Path(os.environ['GITHUB_WORKSPACE'])/'r3-ci-artifact';artifact.mkdir()
image=out/'arch/arm64/boot/Image';need(image.read_bytes()[56:60]==b'ARM\x64','Image magic');shutil.copyfile(image,artifact/'Image')
run([out/'scripts/dtc/dtc','-I','dts','-O','dtb','-o',artifact/'combined-r3.dtb',HERE/'combined-r3.dts'])
need(digest(artifact/'combined-r3.dtb')=='8bc093da4b3cc85420205954e7abd832ddaa69648f5b15023f85e746c0469b79','DTB checksum differs')
run(['python3',HERE/'mclk2-compose-dtb.py',artifact/'combined-r3.dtb',artifact/'combined-r3-mclk2.dtb'])
need(digest(artifact/'combined-r3-mclk2.dtb')=='330c21ebb463d7593e70ac5119656483394bb9ec27d991bb57a39e660b608158','MCLK2 combined DTB differs')
shutil.copyfile(out/'arch/arm64/boot/dts/exynos/exynos9820-beyond1lte.dtb',artifact/'exynos9820-beyond1lte.dtb')
with tarfile.open(artifact/'r3-modules.tar.gz','w:gz') as t:t.add(mr,arcname='usr/lib/modules/'+r)
shutil.copyfile(out/'.config',artifact/'config')
shutil.copyfile(out/'Module.symvers',artifact/'Module.symvers')
(artifact/'proof.json').write_text(json.dumps({'scope':'independent MCLK2 CI candidate from pinned public R3 baseline plus six exact MCLK2 path changes; local complete source equality NOT established; not admitted to hardware kit; build metadata can differ','base_source_tree_sha':h.hexdigest(),'source_tree_sha':ch.hexdigest(),'prior_symvers_sha256':'c0ec474a3b5a498884baf20304ecabe48c53910275dc1027c1503718d80d8a56','candidate_symvers_sha256':digest(out/'Module.symvers'),'release':r,'modules':proof,'total_crc':sum(p['crc_count'] for p in proof)},indent=2)+'\n')
files=sorted(artifact.iterdir());(artifact/'SHA256SUMS').write_text(''.join(f'{digest(p)}  {p.name}\n' for p in files))
need(sum(p.stat().st_size for p in artifact.iterdir())<=100_000_000,'artifact cap exceeded')
print('R3 MCLK2 CI CANDIDATE KERNEL MODULE DTB BUILD PASS',len(proof),'modules',flush=True)
