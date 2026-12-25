#!/usr/bin/env python3
"""Read-only validation of a generated regular ext4 image; no device access."""
import os, pathlib, re, struct, subprocess, tempfile
import builder as b

def normalized_acl(raw,ext4):
    require=b.require; require(len(raw)>=4,'ACL truncated');version=struct.unpack_from('<I',raw)[0];require(version in ((1,2) if ext4 else (2,)),'ACL version');pos=4;entries=[]
    while pos<len(raw):
        require(pos+4<=len(raw),'ACL truncated');tag,perm=struct.unpack_from('<HH',raw,pos);pos+=4;require(tag in (1,2,4,8,16,32) and 0<=perm<=7,'ACL entry')
        if version==2 or tag in (2,8): require(pos+4<=len(raw),'ACL ID truncated');ident=struct.unpack_from('<I',raw,pos)[0];pos+=4
        else: ident=0xffffffff
        if tag not in (2,8): require(ident in (0,0xffffffff),'ACL non-named ID');ident=0xffffffff
        entries.append((tag,perm,ident))
    require(pos==len(raw),'ACL tail');return entries

def debug(image,command):
    return subprocess.check_output(['debugfs','-R',command,str(b.regular(image))],stderr=subprocess.DEVNULL,text=True)

def verify_xattrs(root,img,require_capabilities=True):
    root=pathlib.Path(root).resolve();b.require(root.is_dir(),'root tree missing');b.regular(img); n=cap=acl=0
    with tempfile.TemporaryDirectory(prefix='g973f-xattr-readback-') as tmp:
        out=pathlib.Path(tmp)/'value'
        for base,dirs,files in os.walk(root,followlinks=False):
            for name in ['.']+files:
                p=pathlib.Path(base)/name
                if p.is_symlink(): continue
                for attr in os.listxattr(p,follow_symlinks=False):
                    exp=os.getxattr(p,attr,follow_symlinks=False);rel='/'+str(p.relative_to(root));rel='/' if rel=='/.' else rel
                    b.require('"' not in rel and '"' not in attr and not any(c.isspace() for c in attr),'unsupported debugfs name')
                    if out.exists(): out.unlink()
                    r=subprocess.run(['debugfs','-R',f'ea_get -f {out} "{rel}" {attr}',str(img)],capture_output=True,text=True)
                    b.require(r.returncode==0 and out.is_file(),'xattr readback missing')
                    actual=out.read_bytes()
                    if attr in ('system.posix_acl_access','system.posix_acl_default'):
                        b.require(normalized_acl(exp,False)==normalized_acl(actual,True),'ACL semantic mismatch');acl+=1
                    else:b.require(actual==exp,'xattr byte mismatch')
                    n+=1;cap+=attr=='security.capability'
    b.require(not require_capabilities or cap>0,'expected file capability xattrs missing')
    return {'xattrs':n,'capabilities':cap,'acls':acl,'result':'PASS'}

def verify_db(root,img,expected):
    db=pathlib.Path(root)/'var/lib/pacman/local';local={}
    for d in db.iterdir():
        if not d.is_dir():continue
        lines=(d/'desc').read_text().splitlines();name=lines[lines.index('%NAME%')+1];version=lines[lines.index('%VERSION%')+1];b.require(name not in local,'duplicate package');local[name]=(version,d.name)
    wanted=dict(x.split(' ',1) for x in expected)
    b.require({n:v for n,(v,d) in local.items()}==wanted,'staged package database mismatch')
    ls=debug(img,'ls -p /var/lib/pacman/local'); dirs={x.split('/')[5] for x in ls.splitlines() if x.startswith('/') and len(x.split('/'))>5 and x.split('/')[2].startswith('04')}-{'.','..'}
    b.require(dirs=={d for v,d in local.values()},'image package database mismatch')
    cfg=debug(img,'cat /etc/pacman.conf');b.require('LocalFileSigLevel = Required TrustedOnly' in cfg and re.search(r'^CheckSpace\s*$',cfg,re.M) is not None,'image signature policy mismatch')
    for path,text in [('/etc/systemd/system/ModemManager.service','/dev/null'),('/etc/systemd/system/default.target','graphical.target'),('/etc/systemd/system/display-manager.service','sddm.service'),('/etc/systemd/system/multi-user.target.wants/NetworkManager.service','NetworkManager.service'),('/etc/systemd/system/sysinit.target.wants/systemd-resolved.service','systemd-resolved.service'),('/etc/resolv.conf','/run/systemd/resolve/resolv.conf')]:
        b.require(text in debug(img,'stat '+path),'image service/resolver state mismatch')
    return {'packageDirectories':len(dirs),'signaturePolicy':'Required TrustedOnly','serviceMetadata':'PASS'}
