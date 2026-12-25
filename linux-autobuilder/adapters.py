#!/usr/bin/env python3
"""Ordinary isolated local Linux artifact adapters; no device installation."""
import argparse, gzip, hashlib, json, lzma, os, pathlib, platform, re, shutil, stat, subprocess, sys, tarfile, tempfile, uuid
import builder as b
import image_validation as iv

HERE=b.HERE
LOCKDIR=HERE/'toolchain-locks'

def fields(text):
    out=[]
    for paragraph in text.split('\n\n'):
        d={}
        for line in paragraph.splitlines():
            if line and not line.startswith((' ','\t')) and ': ' in line:
                k,v=line.split(': ',1); b.require(k not in d,'duplicate metadata field'); d[k]=v
        if d: out.append(d)
    return out

def signed_index_entry(text, group):
    section=False; matches=[]
    for line in text.splitlines():
        if line=='SHA256:': section=True; continue
        if section and not line.startswith(' '): section=False
        if section:
            x=line.split()
            if len(x)==3 and x[2]==group['signedIndexPath']: matches.append((x[0],int(x[1])))
    b.require(matches==[(group['indexSha256'],group['indexBytes'])], 'signed index digest/size differs')

def verify_release(metadata,group):
    release=b.verify(metadata/group['release'],group['releaseBytes'],group['releaseSha256'])
    index=b.verify(metadata/group['index'],group['indexBytes'],group['indexSha256'])
    with tempfile.TemporaryDirectory(prefix='g973f-distro-index-') as home:
        os.chmod(home,0o700)
        for name in group['keys']:
            subprocess.run(['gpg','--no-options','--batch','--homedir',home,'--import',str(b.regular(LOCKDIR/name))],check=True,capture_output=True)
        r=subprocess.run(['gpg','--no-options','--batch','--homedir',home,'--status-fd','2','--decrypt',str(release)],capture_output=True,text=True)
        status=[x.split() for x in r.stderr.splitlines() if x.startswith('[GNUPG:] ')]
        valid=[x[2].upper() for x in status if len(x)>2 and x[1]=='VALIDSIG']
        bad={'BADSIG','ERRSIG','EXPSIG','EXPKEYSIG','REVKEYSIG','KEYEXPIRED','SIGEXPIRED'}
        b.require(r.returncode==0 and sorted(valid)==sorted(group['validSigners']) and not any(len(x)>1 and x[1] in bad for x in status),'signed distro metadata rejection')
        signed_index_entry(r.stdout,group)
    data=gzip.decompress(index.read_bytes()) if index.suffix=='.gz' else lzma.decompress(index.read_bytes())
    return fields(data.decode('utf-8'))

def exact_record(records,wanted):
    keys=('Package','Version','Architecture','Filename','Size','SHA256')
    hit=[x for x in records if all(str(x.get(k))==str(wanted[k]) for k in keys)]
    b.require(len(hit)==1, f'signed metadata missing exact {wanted["Package"]} version/hash')
    return hit[0]

def prepare_toolchain(metadata,cache,output,fetch=False):
    b.locked(); metadata=pathlib.Path(metadata).resolve(); cache=pathlib.Path(cache).resolve(); out=b.pristine_dir(output)
    trust=b.json_read(LOCKDIR/'toolchain-trust.lock.json'); receipt=[]
    for group in trust['groups']:
        want=b.json_read(LOCKDIR/group['packageLock']); target=out/group['rootDir']; target.mkdir()
        index=verify_release(metadata,group) if 'release' in group else None
        for r in want:
            if index is None:
                # Standard signed APT metadata already configured on the Linux worker.
                text=subprocess.check_output(['apt-cache','show',r['Package']+'='+r['Version']],text=True)
                exact_record(fields(text),r)
            else: exact_record(index,r)
            name=pathlib.PurePosixPath(r['Filename']).name; p=b.safe_child(cache,group['cacheDir']+'/'+name)
            if not p.exists() and fetch:
                if index is None:
                    p.parent.mkdir(parents=True,exist_ok=True)
                    # No install or host package changes. Use ordinary APT download from verified metadata.
                    subprocess.run(['apt-get','download',r['Package']+'='+r['Version']],cwd=p.parent,check=True)
                    b.require(p.exists(),'APT output requires manual filename normalization/check')
                else: b.download(group['origin']+r['Filename'],p,int(r['Size']),r['SHA256'])
            b.verify(p,int(r['Size']),r['SHA256']); subprocess.run(['dpkg-deb','--extract',str(p),str(target)],check=True)
            receipt.append({'group':group['name'],'package':r['Package'],'version':r['Version'],'sha256':r['SHA256']})
    llvm=out/'llvm21-root/usr/lib/llvm-21'; pahole=out/'pahole132-root/usr/bin/pahole'; sysroot=out/'cross-sysroot-root'
    env=tool_env(out); versions={}
    for name,args in {'clang':[str(llvm/'bin/clang'),'--version'],'lld':[str(llvm/'bin/ld.lld'),'--version'],'pahole':[str(pahole),'--version']}.items():
        versions[name]=subprocess.check_output(args,env=env,text=True).splitlines()[0]
    b.require('21.1.8' in versions['clang'] and '21.1.8' in versions['lld'] and '1.32' in versions['pahole'],'tool versions differ')
    proof={'packages':receipt,'toolVersions':versions,'packageCount':len(receipt),'mode':'isolated extraction; no host install','crossSysroot':'verified exact packages'}
    (out/'TOOLCHAIN-PROOF.json').write_text(json.dumps(proof,indent=2)+'\n');print(json.dumps({'packageCount':len(receipt),'toolVersions':versions},indent=2))

def tool_env(out):
    out=pathlib.Path(out).resolve(); llvm=out/'llvm21-root/usr/lib/llvm-21'; ph=out/'pahole132-root/usr/bin'
    e=os.environ.copy(); e['PATH']=str(llvm/'bin')+':'+str(ph)+':/usr/bin:/bin'; e['LD_LIBRARY_PATH']=':'.join(str(x) for x in (out/'llvm21-root/usr/lib/x86_64-linux-gnu',llvm/'lib',out/'pahole132-root/usr/lib/x86_64-linux-gnu')); e['KBUILD_BUILD_USER']='g973f';e['KBUILD_BUILD_HOST']='offline';return e

def safe_source_members(tar):
    # Python's data filter rejects escaping symlink targets and special files.
    for m in tar.getmembers():
        p=pathlib.PurePosixPath(m.name)
        b.require(not p.is_absolute() and '..' not in p.parts and not m.isdev() and not m.isfifo(), 'unsafe source archive entry')
        yield m

def extract_pinned_kernel(archive,dest,lock):
    k=lock['kernel']; b.verify(archive,k['bytes'],k['sha256']); dest=pathlib.Path(dest)
    b.require(not dest.exists(),'source destination exists'); dest.mkdir()
    with tarfile.open(archive,'r:gz') as f:
        members=list(safe_source_members(f)); f.extractall(dest,members=members,filter='data')
    dirs=list(dest.iterdir());b.require(len(dirs)==1 and dirs[0].is_dir() and dirs[0].name.endswith(k['commit']),'unexpected source archive root');return dirs[0]

def kernel_args(src,out,toolchain,lock):
    tc=pathlib.Path(toolchain).resolve(); llvm=tc/'llvm21-root/usr/lib/llvm-21'; sysroot=tc/'cross-sysroot-root'; pahole=tc/'pahole132-root/usr/bin/pahole'
    for x in (llvm/'bin/clang',llvm/'bin/ld.lld',pahole): b.regular(x.resolve())
    return ['make','-C',str(src),'O='+str(out),'ARCH=arm64','LLVM='+str(llvm/'bin')+'/','CROSS_COMPILE=aarch64-linux-gnu-','CC='+str(llvm/'bin/clang')+' --sysroot='+str(sysroot)+' --gcc-toolchain='+str(sysroot/'usr'),'PAHOLE='+str(pahole),'LOCALVERSION='+lock['kernel']['localVersion']]

def make_log(args,env,log):
    with pathlib.Path(log).open('xb') as f: subprocess.run(args,env=env,stdout=f,stderr=subprocess.STDOUT,check=True)

def kernel_configure(src,output,toolchain,lock):
    cfg=b.regular(HERE/lock['kernel']['config']); b.require(b.digest(cfg)==lock['kernel']['configSha256'],'kernel config source mismatch')
    out=pathlib.Path(output); out.mkdir(); shutil.copyfile(cfg,out/'.config')
    args=kernel_args(src,out,toolchain,lock); env=tool_env(toolchain)
    make_log(args+['olddefconfig'],env,out.parent/'kernel-configure.log')
    b.require(b.digest(out/'.config')==lock['kernel']['configSha256'],'resolved kernel config drift')
    text=(out/'.config').read_text(); b.require('CONFIG_FHANDLE=y\n' in text and 'CONFIG_EXPORTFS=y\n' in text,'required normal kernel ABI missing')
    return args,env

def build_kernel(archive,toolchain,output,jobs=2,configure_only=False):
    lock,_=b.locked(); b.require(os.geteuid()!=0,'kernel build must be non-root'); b.require(1<=jobs<=4,'jobs outside bounds'); tc=pathlib.Path(toolchain).resolve()
    proof=b.json_read(tc/'TOOLCHAIN-PROOF.json'); b.require(proof['packageCount']==17,'missing verified toolchain extraction receipt')
    out=b.pristine_dir(output); src=extract_pinned_kernel(archive,out/'source-archive',lock); obj=out/'object'; args,env=kernel_configure(src,obj,tc,lock)
    if configure_only: print('EXACT KCONFIG PASS (compile not run)'); return
    make_log(args+[f'-j{jobs}','Image','exynos/exynos9820-beyond1lte.dtb','modules'],env,out/'kernel-build.log')
    b.require(b.digest(obj/'.config')==lock['kernel']['configSha256'],'kernel config changed during compile')
    rel=subprocess.check_output(args+['-s','kernelrelease'],env=env,text=True).strip();b.require(rel==lock['kernel']['release'],'kernel release mismatch')
    modules=out/'modules';modules.mkdir();make_log(args+['INSTALL_MOD_PATH='+str(modules),'INSTALL_MOD_STRIP=1','modules_install'],env,out/'modules-install.log')
    module_root=modules/'lib/modules'/rel;b.require(module_root.is_dir(),'modules missing')
    for linkname in ('build','source'):
        link=module_root/linkname
        if link.is_symlink(): link.unlink()
        else: b.require(not link.exists(),'unexpected non-symlink module build/source entry')
    subprocess.run(['depmod','-b',str(modules),rel],check=True)
    objs=list(module_root.rglob('*.ko*')); b.require(len(objs)==22,'module count differs from reference')
    for x in objs: b.require(subprocess.check_output(['modinfo','-F','vermagic',str(x)],text=True).startswith(rel+' '),'module vermagic differs')
    # Preserve the original built DTB. For the alternate only, exact original source status patch and ordinary rebuild.
    image=obj/'arch/arm64/boot/Image';dtb=obj/'arch/arm64/boot/dts/exynos/exynos9820-beyond1lte.dtb';art=out/'artifacts';art.mkdir();shutil.copyfile(b.regular(image),art/'Image');shutil.copyfile(b.regular(dtb),art/'exynos9820-beyond1lte.dtb')
    dts=src/'arch/arm64/boot/dts/exynos/exynos9820-beyond1lte.dts'; old=b.regular(dts).read_text();a='&modem {\n\tstatus = "okay";\n};';c='&modem {\n\tstatus = "disabled";\n};';b.require(old.count(a)==1,'exact modem source stanza absent');dts.write_text(old.replace(a,c,1));make_log(args+['exynos/exynos9820-beyond1lte.dtb'],env,out/'modem-dtb-build.log');shutil.copyfile(dtb,art/'exynos9820-beyond1lte-modem-disabled.dtb'); dts.write_text(old)
    # Source-level exact change only; verify compiled DT properties with standard dtc/fdtget before claiming parity.
    oldtxt=subprocess.check_output(['dtc','-I','dtb','-O','dts',str(art/'exynos9820-beyond1lte.dtb')],stderr=subprocess.DEVNULL,text=True);newtxt=subprocess.check_output(['dtc','-I','dtb','-O','dts',str(art/'exynos9820-beyond1lte-modem-disabled.dtb')],stderr=subprocess.DEVNULL,text=True)
    diffs=[(x,y) for x,y in zip(oldtxt.splitlines(),newtxt.splitlines()) if x!=y];b.require(len(oldtxt.splitlines())==len(newtxt.splitlines()) and len(diffs)==1 and 'status = "okay"' in diffs[0][0] and 'status = "disabled"' in diffs[0][1],'compiled DTB has unrelated change')
    result={'release':rel,'modules':len(objs),'configSha256':lock['kernel']['configSha256'],'sourceCommit':lock['kernel']['commit'],'artifactSha256':{x.name:b.digest(x) for x in art.iterdir()},'cleanHardwareAcceptance':'UNTESTED'};(out/'KERNEL-PROOF.json').write_text(json.dumps(result,indent=2)+'\n');print(json.dumps(result,indent=2))

def create_regular_ext4(tree,image,gib,label,uuid_value):
    tree_path=pathlib.Path(tree); b.require(not tree_path.is_symlink(),'staging root symlink rejected'); tree=tree_path.resolve(); image=pathlib.Path(image); b.require(tree.is_dir() and tree!=pathlib.Path('/'),'staging root invalid'); b.require(1<=gib<=32,'image size outside requested bounded range'); b.require(not image.exists() and not image.is_symlink(),'regular image destination must be new')
    with image.open('xb') as f: f.truncate(gib*1024**3)
    b.regular(image); subprocess.run(['mke2fs','-q','-t','ext4','-b','4096','-L',label,'-U',str(uuid_value),'-d',str(tree),'-F',str(image)],check=True); subprocess.run(['e2fsck','-fn',str(image)],check=True,capture_output=True)
    meta=dict(x.split('=',1) for x in subprocess.check_output(['blkid','-p','-o','export',str(image)],text=True).splitlines() if '=' in x); b.require(meta.get('TYPE')=='ext4' and meta.get('UUID')==str(uuid_value),'ext4 readback mismatch');return meta

def provision_and_export(rootfs_tar,cache,kernel_bundle,output,username,gib=12):
    """Explicit isolated worker with normal account provisioning. No phone/device operations."""
    lock,pkgs=b.locked(); b.require(os.geteuid()==0,'root required inside disposable Linux worker to preserve owners/xattrs'); b.require(sys.stdin.isatty(),'interactive terminal required for new account password setup'); b.require(re.fullmatch(r'[a-z_][a-z0-9_-]{0,30}',username) and username not in ('root','alarm'),'choose new non-default account name'); b.require(all(shutil.which(x) for x in ('systemd-nspawn','bsdtar','mke2fs','e2fsck','debugfs','blkid','gpg')),'normal isolated worker tools missing; no automatic host install')
    if platform.machine() not in ('aarch64','arm64'):
        handlers=pathlib.Path('/proc/sys/fs/binfmt_misc')
        b.require(handlers.is_dir() and any('aarch64' in x.name.lower() and x.is_file() and 'enabled' in x.read_text() for x in handlers.iterdir()),'ordinary pre-existing ARM64 execution support required; no automatic binfmt changes')
    # Inputs still verified before any archive extraction. The full input check includes the signed base and all packages.
    b.check_inputs(cache,False); r=lock['rootfs'];b.verify(rootfs_tar,r['bytes'],r['sha256']);kb=pathlib.Path(kernel_bundle).resolve(); kp=b.json_read(kb/'KERNEL-PROOF.json');b.require(kp['release']==lock['kernel']['release'] and kp['modules']==22,'kernel bundle mismatch')
    out=b.pristine_dir(output); tree=out/'tree';tree.mkdir();
    # libarchive's default secure extraction flags reject escaping paths; no absolute-path option is used.
    subprocess.run(['bsdtar','-xpf',str(rootfs_tar),'-C',str(tree),'--numeric-owner','--same-owner','--acls','--xattrs'],check=True)
    guest_cache=out/'verified-packages';guest_cache.mkdir()
    for p in pkgs:
        a=b.safe_child(cache,'packages/'+p['cacheName']);s=b.safe_child(cache,'packages/'+p['cacheName']+'.sig');dest=guest_cache/p['filename'];b.require(not dest.exists(),'duplicate package filename');shutil.copyfile(a,dest);shutil.copyfile(s,str(dest)+'.sig')
    release=lock['kernel']['release'];source_modules=kb/'modules/lib/modules'/release;b.require(source_modules.is_dir(),'modules absent');target=tree/'usr/lib/modules'/release;b.require(not target.exists(),'unexpected stale matching modules');subprocess.run(['cp','-a',str(source_modules),str(target)],check=True)
    for name,want in kp['artifactSha256'].items(): b.require(b.digest(kb/'artifacts'/name)==want,'kernel bundle artifact drift')
    shutil.copyfile(HERE/'mkinitcpio-g973f.conf',out/'mkinitcpio-g973f.conf')
    # systemd-nspawn provides normal disposable mount/PID separation; no host /dev or storage bind, private network.
    guest=['systemd-nspawn','-q','--register=no','--private-network','--resolv-conf=off','--timezone=off','--link-journal=no','--directory='+str(tree),'--bind-ro='+str(guest_cache)+':/kde-cache','--bind-ro='+str(out/'mkinitcpio-g973f.conf')+':/run/mkinitcpio-g973f.conf']
    # Copy only the local reviewed transaction helper into the guest; no network script execution.
    helper=tree/'var/tmp/g973f-rootfs-transaction.sh';b.require(not helper.exists() and helper.parent.is_dir() and helper.resolve().is_relative_to(tree),'guest helper location invalid');shutil.copyfile(HERE/'rootfs-transaction.sh',helper)
    subprocess.run(guest+['/usr/bin/bash','/var/tmp/g973f-rootfs-transaction.sh',release,username],check=True)
    # The helper creates the new account with interactive passwd and locks public distro default accounts.
    after=subprocess.check_output(guest+['/usr/bin/pacman','-Q'],text=True);expected=(HERE/lock['packages']['expectedInstalled']).read_text(encoding='utf-8-sig').splitlines();b.require(sorted(after.splitlines())==sorted(expected),'installed package versions/count drift')
    helper.unlink();
    for name in ('Image','exynos9820-beyond1lte-modem-disabled.dtb'): shutil.copyfile(kb/'artifacts'/name,out/name)
    init=tree/'var/tmp/g973f-system-initramfs.img';b.regular(init);shutil.copyfile(init,out/'system-initramfs.img');init.unlink()
    fsuuid=uuid.uuid4();fstab=tree/'etc/fstab';b.require(fstab.is_file() and not fstab.is_symlink(),'fstab unexpected');fstab.write_text(f'UUID={fsuuid} / ext4 defaults 0 1\n');os.chmod(fstab,0o644)
    # Fresh image only. No disk device or loop mount; xattr/ACL proof still required by final adapter review.
    img=out/'arch-kde.ext4';meta=create_regular_ext4(tree,img,gib,'G973F_ARCH_KDE',fsuuid)
    fstab_readback=subprocess.check_output(['debugfs','-R','cat /etc/fstab',str(img)],stderr=subprocess.DEVNULL,text=True);b.require(fstab_readback==fstab.read_text(),'fstab metadata readback mismatch')
    xattrs=iv.verify_xattrs(tree,img);dbproof=iv.verify_db(tree,img,expected)
    efi=b.regular(tree/'usr/lib/systemd/boot/efi/systemd-bootaa64.efi');b.require(b.digest(efi)==lock['referenceOutputs']['systemdBootSha256'],'systemd EFI package payload mismatch')
    entry,entry_text=b.bls(str(fsuuid),release);esp=out/'esp-files'; payload=esp/'g973f'/release; boot=esp/'EFI/systemd'; entries=esp/'loader/entries'
    for d in (payload,boot,entries): d.mkdir(parents=True)
    for n,dst in [('Image','Image'),('exynos9820-beyond1lte-modem-disabled.dtb','exynos9820-beyond1lte-modem-disabled.dtb'),('system-initramfs.img','initramfs.img')]: shutil.copyfile(out/n,payload/dst);b.require(b.digest(out/n)==b.digest(payload/dst),'EFI payload copy mismatch')
    shutil.copyfile(efi,boot/'systemd-bootaa64.efi');b.require(b.digest(boot/'systemd-bootaa64.efi')==b.digest(efi),'EFI payload copy mismatch')
    (entries/entry).write_text(entry_text);(esp/'loader/loader.conf').write_text(f'default {entry}\ntimeout 5\n')
    proof={'packages':len(expected),'release':release,'regularImageBytes':img.stat().st_size,'regularImageSha256':b.digest(img),'e2fsckReadonly':'PASS','fstabReadback':'PASS','xattrs':xattrs,'packageDatabase':dbproof,'localArtifactSha256':{n:b.digest(out/n) for n in ('Image','exynos9820-beyond1lte-modem-disabled.dtb','system-initramfs.img')},'installReadiness':'Normal firmware acceptance and target selection remain separate; this new private image includes operator-created accounts and must not be published'};(out/'ROOTFS-PROOF.json').write_text(json.dumps(proof,indent=2)+'\n');print('LOCAL ROOTFS AND PORTABLE EFI ARTIFACTS BUILT; NOT DEVICE INSTALLATION')

def main():
    p=argparse.ArgumentParser(description=__doc__);v=p.add_subparsers(dest='command',required=True);t=v.add_parser('prepare-toolchain');t.add_argument('--metadata',type=pathlib.Path,required=True);t.add_argument('--cache',type=pathlib.Path,required=True);t.add_argument('--output',type=pathlib.Path,required=True);t.add_argument('--fetch-missing',action='store_true');k=v.add_parser('build-kernel');k.add_argument('--archive',type=pathlib.Path,required=True);k.add_argument('--toolchain',type=pathlib.Path,required=True);k.add_argument('--output',type=pathlib.Path,required=True);k.add_argument('--jobs',type=int,default=2);k.add_argument('--configure-only',action='store_true');r=v.add_parser('build-rootfs');r.add_argument('--rootfs',type=pathlib.Path,required=True);r.add_argument('--cache',type=pathlib.Path,required=True);r.add_argument('--kernel-bundle',type=pathlib.Path,required=True);r.add_argument('--output',type=pathlib.Path,required=True);r.add_argument('--username',required=True);r.add_argument('--gib',type=int,default=12);r.add_argument('--isolated-worker',action='store_true');a=p.parse_args()
    if a.command=='prepare-toolchain': prepare_toolchain(a.metadata,a.cache,a.output,a.fetch_missing)
    elif a.command=='build-kernel': build_kernel(a.archive,a.toolchain,a.output,a.jobs,a.configure_only)
    else:
        b.require(a.isolated_worker,'explicit disposable isolated worker acknowledgement required');provision_and_export(a.rootfs,a.cache,a.kernel_bundle,a.output,a.username,a.gib)

if __name__=='__main__':
    try: main()
    except (RuntimeError,FileNotFoundError,subprocess.CalledProcessError,ValueError) as e: print(f'STOP: {e}',file=sys.stderr);sys.exit(1)





