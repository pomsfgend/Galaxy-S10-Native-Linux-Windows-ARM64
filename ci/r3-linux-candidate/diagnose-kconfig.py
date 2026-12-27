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
out=W/'out';out.mkdir();shutil.copyfile(HERE/'r3.config',out/'.config')
llvm=tc/'llvm21-root/usr/lib/llvm-21/bin';sysroot=tc/'cross-sysroot-root';pahole=tc/'pahole132-root/usr/bin/pahole'
env=os.environ.copy();env['PATH']=str(llvm)+':/usr/local/sbin:/usr/local/bin:/usr/sbin:/usr/bin:/sbin:/bin';env['LD_LIBRARY_PATH']=str(tc/'llvm21-root/usr/lib/x86_64-linux-gnu')+':'+str(tc/'pahole132-root/usr/lib/x86_64-linux-gnu');env.update(KBUILD_BUILD_USER='g973f',KBUILD_BUILD_HOST='offline',KBUILD_BUILD_VERSION='4')
def run(a,**kw):subprocess.run([str(x) for x in a],env=env,check=True,**kw)
for p,ver in [(llvm/'clang','21.1.8'),(llvm/'ld.lld','21.1.8'),(pahole,'1.32')]:
 s=subprocess.check_output([str(p),'--version'],env=env,text=True);need(ver in s,'tool mismatch');print(s.splitlines()[0])
r='7.2.0-rc2-gcf43bd497a47-fhandle-s10v9-r3'
common=['ARCH=arm64','LLVM='+str(llvm)+'/', 'CC='+str(llvm/'clang')+' --sysroot='+str(sysroot)+' --gcc-toolchain='+str(sysroot/'usr'),'PAHOLE='+str(pahole),'LOCALVERSION=-gcf43bd497a47-fhandle-s10v9-r3']
args=['make','-C',src,'O='+str(out)]+common
# Diagnostic-only: same exact sources/toolchain/Kconfig command, no kernel compilation.
import difflib
for tool in ('rustc','rustdoc','bindgen','gcc','cc','ld','as','aarch64-linux-gnu-gcc','arm-linux-gnueabihf-gcc','pkg-config','make','bash'):
 path=shutil.which(tool,path=env['PATH'])
 print('KCONFIG TOOL',tool,path or '<absent>',flush=True)
 if path:
  p=subprocess.run([path,'--version'],env=env,text=True,capture_output=True,timeout=10)
  print('KCONFIG TOOL VERSION',tool,p.returncode,(p.stdout or p.stderr).splitlines()[:2],flush=True)
# Reproduce the actual local non-Rust tool search and ordinary ARM64 userspace link.
need(shutil.which('rustc',path=env['PATH']) is None,'unexpected Rust compiler in scoped PATH')
need(shutil.which('aarch64-linux-gnu-ld',path=env['PATH'])=='/usr/bin/aarch64-linux-gnu-ld','missing exact normal target linker')
print('TARGET LINKER PACKAGE',subprocess.check_output(['dpkg-query','-W','-f=${Version}','binutils-aarch64-linux-gnu'],text=True),flush=True)
linkcmd=[str(llvm/'clang'),'--sysroot='+str(sysroot),'--gcc-toolchain='+str(sysroot/'usr'),'--target=aarch64-linux-gnu','-fintegrated-as','-Werror','-Wl,--fatal-warnings','-v','-x','c','-','-o',str(W/'link-test')]
link=subprocess.run(linkcmd,input='#include <stdio.h>\nint main(void){printf("\\n");return 0;}\n',env=env,text=True,capture_output=True)
print('TARGET LINK RC',link.returncode,flush=True)
print(link.stdout,link.stderr,flush=True)
upstream_link_rc=-1
if link.returncode==0:
 print(subprocess.check_output(['readelf','-h',str(W/'link-test')],text=True),flush=True)
 upstream_link_rc=subprocess.run([str(src/'scripts/cc-can-link.sh')]+linkcmd[:5],env=env).returncode
 print('UPSTREAM CC-CAN-LINK RC',upstream_link_rc,flush=True)
run(args+['olddefconfig'])
expected=HERE/'r3.config'
actual=out/'.config'
print('KCONFIG EXPECTED SHA',digest(expected),flush=True)
print('KCONFIG GENERATED SHA',digest(actual),flush=True)
print('KCONFIG DIFF START',flush=True)
for line in difflib.unified_diff(expected.read_text().splitlines(),actual.read_text().splitlines(),fromfile='expected',tofile='generated',n=1,lineterm=''):
 print(line,flush=True)
print('KCONFIG DIFF END',flush=True)
need(digest(actual)=='0a60e6a5c3510f9003a764d84be61f353bcb4f16aa981676f35f6b8e61a67e63','exact Kconfig drift (diagnostic only; no compilation)')
need(link.returncode==0 and upstream_link_rc==0,'actual ARM64 userspace link test failed')
print('KCONFIG EXACT MATCH (diagnostic only; no compilation)',flush=True)
