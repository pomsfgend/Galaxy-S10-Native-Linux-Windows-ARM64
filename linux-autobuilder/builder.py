#!/usr/bin/env python3
"""SM-G973F Linux offline artifact builder. No device I/O, no installation.

The input verifier, pinned-source U-Boot build and reference EFI staging are
implemented. Kernel/toolchain/rootfs adapters are provided by adapters.py;
full clean kernel and rootfs transaction execution is not yet demonstrated.
"""
import argparse, base64, hashlib, json, os, pathlib, re, shutil, stat, struct, subprocess, sys, tempfile, urllib.parse, urllib.request, uuid

HERE = pathlib.Path(__file__).resolve().parent
ALLOWED_HTTPS = {'os.archlinuxarm.org','mirror.archlinuxarm.org','mirror.math.princeton.edu','codeload.github.com','android.googlesource.com','apt.llvm.org','deb.debian.org'}
BLOCK = 1024 * 1024

def require(ok, message):
    if not ok:
        raise RuntimeError(message)

def regular(path):
    p = pathlib.Path(path)
    require(not p.is_symlink() and p.is_file() and stat.S_ISREG(p.stat().st_mode), f'not ordinary file: {p.name}')
    return p

def digest(path):
    h=hashlib.sha256()
    with regular(path).open('rb') as f:
        for b in iter(lambda:f.read(BLOCK), b''): h.update(b)
    return h.hexdigest()

def verify(path, n, sha):
    p=regular(path)
    require(p.stat().st_size==int(n), f'length mismatch: {p.name}')
    require(digest(p)==sha.lower(), f'SHA256 mismatch: {p.name}')
    return p

def json_read(path):
    return json.loads(regular(path).read_text(encoding='utf-8-sig'))

def safe_child(root, rel):
    root=pathlib.Path(root).resolve()
    p=pathlib.PurePosixPath(rel)
    require(not p.is_absolute() and '\\' not in rel and ':' not in rel and all(x not in ('..','.') for x in p.parts), 'unsafe cache filename')
    target=root.joinpath(*p.parts)
    require(target.resolve().is_relative_to(root), 'path escapes workspace')
    return target

def locked():
    d=json_read(HERE/'sources.lock.json')
    require(d['schema']==1 and d['model']=='SM-G973F' and d['board']=='beyond1lte','wrong lock/model')
    for r in d['localLocks']: verify(safe_child(HERE,r['path']),r['bytes'],r['sha256'])
    packages=json_read(HERE/d['packages']['lock'])
    require(len(packages)==d['packages']['count']==594, 'package count mismatch')
    require(len({x['name'] for x in packages})==594, 'duplicate package name')
    require(len({x['cacheName'] for x in packages})==594, 'duplicate cache file')
    expect=(HERE/d['packages']['expectedInstalled']).read_text(encoding='utf-8-sig').splitlines()
    require(len(expect)==618, 'installed package proof count mismatch')
    return d,packages

def allowed_url(url):
    u=urllib.parse.urlparse(url)
    require(u.scheme=='https' and u.hostname in ALLOWED_HTTPS and u.username is None and u.password is None, 'unapproved download origin')
    return url

class StrictRedirect(urllib.request.HTTPRedirectHandler):
    def redirect_request(self,req,fp,code,msg,headers,newurl):
        allowed_url(newurl)
        return super().redirect_request(req,fp,code,msg,headers,newurl)

def download(url, target, n, sha, decode_base64=False):
    """Only exact HTTPS locked content; never overwrite existing cache bytes."""
    target=pathlib.Path(target)
    if target.exists() or target.is_symlink(): return verify(target,n,sha)
    target.parent.mkdir(parents=True,exist_ok=True)
    tmp=target.with_name(target.name+'.incoming')
    require(not tmp.exists() and not tmp.is_symlink(), f'pending file already exists: {tmp.name}')
    opener=urllib.request.build_opener(StrictRedirect())
    with opener.open(allowed_url(url),timeout=45) as response:
        allowed_url(response.geturl())
        with tmp.open('xb') as f:
            if decode_base64:
                # Only small pinned AOSP source files, bounded encoded response.
                data=response.read(int(n)*2+1024)
                data=base64.b64decode(b''.join(data.split()),validate=True)
                require(len(data)==int(n), 'decoded source length mismatch')
                f.write(data)
            else:
                total=0
                for b in iter(lambda:response.read(BLOCK),b''):
                    total+=len(b)
                    require(total<=int(n),'download exceeds locked length')
                    f.write(b)
    verify(tmp,n,sha)
    # Atomic non-overwriting publication within this cache filesystem.
    os.link(tmp,target)
    tmp.unlink()
    return regular(target)

def obtain(cache,rel,url,n,sha,fetch=False,decode=False):
    p=safe_child(cache,rel)
    if fetch: return download(url,p,n,sha,decode)
    return verify(p,n,sha)

def gpg_verify(home,sig,payload,expected):
    r=subprocess.run(['gpg','--no-options','--batch','--homedir',str(home),'--status-fd','1','--verify',str(sig),str(payload)],capture_output=True,text=True)
    statuses=[line.split() for line in r.stdout.splitlines() if line.startswith('[GNUPG:] ')]
    valid=[x[2].upper() for x in statuses if len(x)>2 and x[1]=='VALIDSIG']
    bad={'BADSIG','ERRSIG','EXPSIG','EXPKEYSIG','REVKEYSIG','KEYEXPIRED','SIGEXPIRED'}
    require(r.returncode==0 and valid==[expected.upper()] and not any(len(x)>1 and x[1] in bad for x in statuses),f'signature verification failed: {payload.name}')

def check_inputs(cache,fetch=False):
    lock,pkgs=locked(); cache=pathlib.Path(cache).resolve(); cache.mkdir(parents=True,exist_ok=True)
    key=lock['archKey']; keyfile=regular(HERE/key['file']); require(digest(keyfile)==key['sha256'],'key bytes mismatch')
    with tempfile.TemporaryDirectory(prefix='g973f-keyring-') as home:
        os.chmod(home,0o700)
        subprocess.run(['gpg','--no-options','--batch','--homedir',home,'--import',str(keyfile)],check=True,capture_output=True)
        fpr=subprocess.check_output(['gpg','--no-options','--batch','--homedir',home,'--with-colons','--fingerprint'],text=True)
        require(key['fingerprint'] in [x.split(':')[9] for x in fpr.splitlines() if x.startswith('fpr:')], 'official pinned key fingerprint unavailable')
        r=lock['rootfs']; rel='rootfs/'+r['cacheName']; a=obtain(cache,rel,r['url'],r['bytes'],r['sha256'],fetch); s=obtain(cache,rel+'.sig',r['signatureUrl'],r['signatureBytes'],r['signatureSha256'],fetch); gpg_verify(home,s,a,r['signer']); print('ROOTFS SHA+SIGNATURE PASS',flush=True)
        for i,r in enumerate(pkgs,1):
            rel='packages/'+r['cacheName']; a=obtain(cache,rel,r['url'],r['bytes'],r['sha256'],fetch); s=obtain(cache,rel+'.sig',r['signatureUrl'],r['signatureBytes'],r['signatureSha256'],fetch); gpg_verify(home,s,a,r['signer'])
            if i%25==0 or i==len(pkgs): print(f'PACKAGE SHA+SIGNATURE {i}/{len(pkgs)}',flush=True)
    k=lock['kernel']; obtain(cache,'kernel/'+k['archive'],k['url'],k['bytes'],k['sha256'],fetch)
    provide_pack_tool(cache,lock,fetch)
    print('LOCKED SOURCE INPUT CHECK PASS (not a clean build or device test)')

def provide_pack_tool(cache,lock,fetch):
    for r in lock['mkbootimg']['sourceFiles']:
        obtain(cache,'aosp/'+r['path'],r['url'],r['bytes'],r['sha256'],fetch,decode=True)
    return safe_child(cache,'aosp/mkbootimg.py')

def run(args,cwd=None,log=None):
    if log is None: return subprocess.run(args,cwd=cwd,check=True)
    with pathlib.Path(log).open('xb') as f: return subprocess.run(args,cwd=cwd,stdout=f,stderr=subprocess.STDOUT,check=True)

def pristine_dir(p):
    raw=pathlib.Path(p); require(not raw.exists() and not raw.is_symlink(),'output directory must be new'); p=raw.resolve(); require(p!=pathlib.Path('/'),'invalid workspace root'); p.mkdir(parents=True); return p

def parse_boot_v0(path,kernel):
    b=regular(path).read_bytes(); k=regular(kernel).read_bytes()
    require(b[:8]==b'ANDROID!' and len(b)>=2048,'invalid BOOT magic/header')
    n,_,ramdisk,_,second,_,_,page,version,_=struct.unpack_from('<10I',b,8)
    require(version==0 and page==2048 and ramdisk==0 and second==0 and n==len(k),'unexpected BOOT geometry')
    require(len(b)==page+((n+page-1)//page)*page and b[page:page+n]==k,'BOOT kernel or padding mismatch')
    return {'headerVersion':version,'pageSize':page,'kernelBytes':n,'kernelSha256':digest(kernel),'bootBytes':len(b),'bootSha256':digest(path),'unpackedKernelIdentical':True}

def build_uboot(cache,output,fetch, jobs):
    """Ordinary local source build; no raw device operations, no trust changes."""
    lock,_=locked(); u=lock['uboot']; require(1<=jobs<=4,'jobs must be 1..4'); require(os.geteuid()!=0,'run ordinary build as non-root')
    cache=pathlib.Path(cache).resolve(); pack=provide_pack_tool(cache,lock,fetch)
    # Pinned public source only; network retrieval explicitly requested.
    require(fetch,'build-uboot requires explicit --fetch-missing for pinned git fetch')
    out=pristine_dir(output); src=out/'source'; src.mkdir()
    run(['git','init','-q'],src); run(['git','remote','add','origin',u['repo']],src)
    run(['git','fetch','--depth=1','origin',u['commit']],src,out/'fetch.log')
    run(['git','checkout','--detach','FETCH_HEAD'],src)
    head=subprocess.check_output(['git','rev-parse','HEAD'],cwd=src,text=True).strip(); tree=subprocess.check_output(['git','rev-parse','HEAD^{tree}'],cwd=src,text=True).strip()
    require(head==u['commit'] and tree==u['tree'],'source pin mismatch')
    staged=subprocess.check_output(['git','ls-files','--stage'],cwd=src,text=True)
    require(not any(x.startswith('160000 ') for x in staged.splitlines()),'unexpected submodule')
    for rel in u['patches']:
        patch=regular(safe_child(HERE,rel)); run(['git','apply','--check',str(patch)],src); run(['git','apply',str(patch)],src)
    run(['git','diff','--check'],src)
    args=['make','CC=aarch64-linux-gnu-gcc','CROSS_COMPILE=aarch64-linux-gnu-']
    run(args+[u['defconfig']],src,out/'configure.log'); require(digest(src/'.config')==u['configSha256'],'resolved U-Boot config differs')
    shutil.copyfile(src/'.config',out/'config-before-build')
    run(args+[f'-j{jobs}'],src,out/'build.log'); require(digest(src/'.config')==u['configSha256'],'config drift after build')
    image=out/'boot-linux-first.img'; run([sys.executable,str(pack),'--kernel',str(src/'u-boot.bin'),'-o',str(image)])
    proof=parse_boot_v0(image,src/'u-boot.bin'); proof.update({'sourceCommit':head,'sourceTree':tree,'configSha256':u['configSha256'],'firmwareAcceptance':'UNTESTED by this clean build','signatureAdded':False})
    (out/'BUILD-PROOF.json').write_text(json.dumps(proof,indent=2)+'\n')
    print(json.dumps(proof,indent=2))

def bls(root_uuid,release):
    root=str(uuid.UUID(root_uuid)); require(re.fullmatch(r'[A-Za-z0-9._+-]+',release) is not None,'invalid release')
    entry='g973f-fhandle.conf'; stem=f'/g973f/{release}'
    return entry, f'title Galaxy S10 SM-G973F Arch Linux (modem disabled)\nversion {release}\nlinux {stem}/Image\ninitrd {stem}/initramfs.img\ndevicetree {stem}/exynos9820-beyond1lte-modem-disabled.dtb\noptions root=UUID={root} rootfstype=ext4 ro\n'

def stage_reference_efi(output,rootfs,kernel,dtb,initramfs,efi):
    """Only the exact previously measured reference EFI files in a new directory."""
    lock,_=locked(); refs=lock['referenceOutputs']; release=lock['kernel']['release']; rootfs=regular(rootfs)
    paths=[(kernel,refs['kernelImageSha256'],'Image'),(dtb,refs['modemDisabledDtbSha256'],'exynos9820-beyond1lte-modem-disabled.dtb'),(initramfs,refs['initramfsSha256'],'initramfs.img'),(efi,refs['systemdBootSha256'],'systemd-bootaa64.efi')]
    for path,sha,_ in paths: require(digest(path)==sha,'reference artifact hash mismatch')
    r=subprocess.check_output(['blkid','-p','-o','export',str(rootfs)],text=True); meta=dict(line.split('=',1) for line in r.splitlines() if '=' in line)
    require(meta.get('TYPE')=='ext4' and meta.get('UUID'),'rootfs is not a regular ext4 image')
    entry,text=bls(meta['UUID'],release); out=pristine_dir(output); files=out/'esp-files'; payload=files/'g973f'/release; boot=files/'EFI'/'systemd'; entries=files/'loader'/'entries'
    for d in (payload,boot,entries): d.mkdir(parents=True)
    for path,sha,name in paths:
        target=(boot if name.endswith('.efi') else payload)/name; shutil.copyfile(regular(path),target); require(digest(target)==sha,'copy hash mismatch')
    (entries/entry).write_text(text); (files/'loader'/'loader.conf').write_text(f'default {entry}\ntimeout 5\n')
    # Deliberately no EFI/BOOT/BOOTAA64.EFI replacement, no device writes.
    print('PORTABLE REFERENCE EFI DIRECTORY READY; not activated or installed')

def plan():
    lock,pkgs=locked(); print(json.dumps({'model':lock['model'],'board':lock['board'],'status':lock['runtimeStatus'],'packages':len(pkgs),'packageBytes':sum(int(x['bytes']) for x in pkgs),'rootfsBytes':lock['rootfs']['bytes'],'stages':['verify locked source/signatures','ordinary U-Boot build/structural BOOT pack (implemented, clean driver not yet run)','isolated ARM64 KDE/kernel/initramfs adapters (toolchain and Kconfig actual PASS; full transaction untested)','regular ext4 image + portable BLS (reference staging implemented)','explicit user installation selection outside this builder']},indent=2))

def main():
    p=argparse.ArgumentParser(description=__doc__); sub=p.add_subparsers(dest='command',required=True); sub.add_parser('plan'); c=sub.add_parser('check-inputs'); c.add_argument('--cache',type=pathlib.Path,required=True); c.add_argument('--fetch-missing',action='store_true'); u=sub.add_parser('build-uboot'); u.add_argument('--cache',type=pathlib.Path,required=True); u.add_argument('--output',type=pathlib.Path,required=True); u.add_argument('--jobs',type=int,default=2); u.add_argument('--fetch-missing',action='store_true'); e=sub.add_parser('stage-reference-efi'); e.add_argument('--output',type=pathlib.Path,required=True); e.add_argument('--rootfs',type=pathlib.Path,required=True); e.add_argument('--kernel',type=pathlib.Path,required=True); e.add_argument('--dtb',type=pathlib.Path,required=True); e.add_argument('--initramfs',type=pathlib.Path,required=True); e.add_argument('--efi',type=pathlib.Path,required=True)
    a=p.parse_args()
    if a.command=='plan': plan()
    elif a.command=='check-inputs': check_inputs(a.cache,a.fetch_missing)
    elif a.command=='build-uboot': build_uboot(a.cache,a.output,a.fetch_missing,a.jobs)
    elif a.command=='stage-reference-efi': stage_reference_efi(a.output,a.rootfs,a.kernel,a.dtb,a.initramfs,a.efi)

if __name__=='__main__':
    try: main()
    except (RuntimeError,FileNotFoundError,subprocess.CalledProcessError,ValueError) as e: print(f'STOP: {e}',file=sys.stderr); sys.exit(1)



