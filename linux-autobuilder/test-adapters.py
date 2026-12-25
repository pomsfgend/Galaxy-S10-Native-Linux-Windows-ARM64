import os, pathlib, struct, tempfile, uuid
import adapters as a, builder as b, image_validation as iv

def rejects(fn):
    try:fn()
    except (RuntimeError,ValueError,FileNotFoundError):return
    raise AssertionError('unsafe/mismatched input accepted')

# Signed metadata parser tests (actual signed index verification is a separate live adapter test).
r={'Package':'fixture','Version':'1','Architecture':'amd64','Filename':'pool/fixture.deb','Size':'12','SHA256':'a'*64}
assert a.exact_record(a.fields('\n'.join(f'{k}: {v}' for k,v in r.items())),r)==r
rejects(lambda:a.exact_record([dict(r,Size='13')],r))
g={'signedIndexPath':'main/binary-amd64/Packages.gz','indexSha256':'b'*64,'indexBytes':20}
a.signed_index_entry('SHA256:\n '+g['indexSha256']+' 20 '+g['signedIndexPath']+'\nSHA512:\n',g)
rejects(lambda:a.signed_index_entry('SHA256:\n '+g['indexSha256']+' 21 '+g['signedIndexPath']+'\n',g))
# ACL format normalisation across VFS and ext4 encoding.
vfs=struct.pack('<IHHI',2,1,7,0xffffffff);ext4=struct.pack('<IHH',1,1,7)
assert iv.normalized_acl(vfs,False)==iv.normalized_acl(ext4,True)
# Real local sparse ext4 fixture with xattrs, package metadata and service symlinks.
with tempfile.TemporaryDirectory(prefix='g973f-adapter-fixture-') as name:
    p=pathlib.Path(name);tree=p/'tree';tree.mkdir();
    for d in ('etc/systemd/system/multi-user.target.wants','etc/systemd/system/sysinit.target.wants','var/lib/pacman/local/fixture-1','etc'):(tree/d).mkdir(parents=True,exist_ok=True)
    (tree/'var/lib/pacman/local/fixture-1/desc').write_text('%NAME%\nfixture\n\n%VERSION%\n1\n')
    (tree/'etc/pacman.conf').write_text('LocalFileSigLevel = Required TrustedOnly\nCheckSpace\n')
    links={'etc/systemd/system/ModemManager.service':'/dev/null','etc/systemd/system/default.target':'/usr/lib/systemd/system/graphical.target','etc/systemd/system/display-manager.service':'/usr/lib/systemd/system/sddm.service','etc/systemd/system/multi-user.target.wants/NetworkManager.service':'/usr/lib/systemd/system/NetworkManager.service','etc/systemd/system/sysinit.target.wants/systemd-resolved.service':'/usr/lib/systemd/system/systemd-resolved.service','etc/resolv.conf':'/run/systemd/resolve/resolv.conf'}
    for rel,target in links.items(): (tree/rel).symlink_to(target)
    fsuuid=uuid.uuid4();fstab=tree/'etc/fstab';fstab.write_text(f'UUID={fsuuid} / ext4 defaults 0 1\n');os.setxattr(fstab,'user.fixture',b'ordinary-metadata');img=p/'fixture.ext4'
    meta=a.create_regular_ext4(tree,img,1,'G973F_FIXTURE',fsuuid);assert meta['UUID']==str(fsuuid)
    assert iv.debug(img,'cat /etc/fstab')==fstab.read_text()
    assert iv.verify_xattrs(tree,img,False)['xattrs']==1
    assert iv.verify_db(tree,img,['fixture 1'])['packageDirectories']==1
    rejects(lambda:a.create_regular_ext4(tree,img,1,'G973F_FIXTURE',fsuuid))
    rejects(lambda:iv.verify_db(tree,img,['fixture 2']))
print('PASS: signed-index/package field matching, ACL normalization, actual regular sparse ext4 mke2fs/e2fsck/UUID/fstab/xattr/package DB/service symlink readback; existing output and version drift rejected. No target device or rootfs package transaction.')
