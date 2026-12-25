import hashlib, pathlib, struct, tempfile
import builder as b

def rejects(fn):
    try: fn()
    except (RuntimeError, ValueError, FileNotFoundError): return
    raise AssertionError('unsafe/mismatched input accepted')

l,pkgs=b.locked(); assert len(pkgs)==594 and sum(p['bytes'] for p in pkgs)==622784160
assert l['packages']['expectedInstalledCount']==618
assert int('25',16)==37
assert b.allowed_url('https://codeload.github.com/authorized')
rejects(lambda:b.allowed_url('http://codeload.github.com/unauthorized'))
rejects(lambda:b.allowed_url('https://example.invalid/not-locked'))
with tempfile.TemporaryDirectory() as d:
    p=pathlib.Path(d); data=b'host-only synthetic payload'; file=p/'file'; file.write_bytes(data); sha=hashlib.sha256(data).hexdigest()
    assert b.verify(file,len(data),sha)==file
    rejects(lambda:b.verify(file,len(data)+1,sha)); rejects(lambda:b.verify(file,len(data),'0'*64))
    rejects(lambda:b.safe_child(p,'../escape')); rejects(lambda:b.safe_child(p,'/absolute')); rejects(lambda:b.safe_child(p,'C:drive'))
    # Existing verified cache is returned without network access.
    assert b.download('https://codeload.github.com/unrequested',file,len(data),sha)==file
    # Synthetic standard-v0 container, not firmware, no execution.
    k=p/'kernel'; k.write_bytes(data); page=2048; hdr=bytearray(page); hdr[:8]=b'ANDROID!'; struct.pack_into('<10I',hdr,8,len(data),0,0,0,0,0,0,page,0,0)
    boot=p/'boot'; boot.write_bytes(bytes(hdr)+data+b'\0'*(page-len(data)))
    r=b.parse_boot_v0(boot,k); assert r['unpackedKernelIdentical'] and r['kernelBytes']==len(data)
    boot.write_bytes(bytes(hdr)+b'x'+data[1:]+b'\0'*(page-len(data))); rejects(lambda:b.parse_boot_v0(boot,k))
entry,conf=b.bls('00000000-0000-4000-8000-000000000001','7.2.0-rc2-test')
assert entry=='g973f-fhandle.conf' and 'rootfstype=ext4 ro' in conf and 'modem-disabled.dtb' in conf and 'devicetree /g973f/' in conf
rejects(lambda:b.bls('not-uuid','release')); rejects(lambda:b.bls('00000000-0000-4000-8000-000000000001','../escape'))
print('PASS: locked input metadata, SHA/length fail-closed, cache/path/origin checks, synthetic BOOT v0 parser/corruption rejection, BLS generation; no network, compile, or phone action.')
