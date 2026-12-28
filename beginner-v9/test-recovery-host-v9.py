#!/usr/bin/env python3
"""Harmless local TAR and network fixtures; no firmware or hardware required."""
import hashlib
import importlib.util
import io
import json
from pathlib import Path
import tarfile
import tempfile
import unittest
from unittest.mock import patch

spec = importlib.util.spec_from_file_location("recovery", Path(__file__).with_name("recovery-host-v9.py"))
m = importlib.util.module_from_spec(spec); spec.loader.exec_module(m)


def archive(entries):
    b = io.BytesIO()
    with tarfile.open(fileobj=b, mode="w") as t:
        for name, body in entries:
            info = tarfile.TarInfo(name); info.size = len(body)
            t.addfile(info, io.BytesIO(body))
    return b.getvalue()


class Response(io.BytesIO):
    status = 200
    def __init__(self, data, url=m.ASSET_URL, declared=None):
        super().__init__(data); self.url=url; self.headers={"Content-Length": str(len(data) if declared is None else declared)}
    def geturl(self): return self.url


class Opener:
    def __init__(self, response): self.response=response;self.calls=[]
    def open(self, request, timeout): self.calls.append((request.full_url, timeout));return self.response


class RecoveryFixture(unittest.TestCase):
    def setUp(self):
        self.tmp=tempfile.TemporaryDirectory();self.root=Path(self.tmp.name)
        self.member=b"harmless recovery fixture";self.other=b"not extracted"
        self.pack=archive([(m.MEMBER,self.member),(m.OTHER,self.other)])
        self.p=self.root/"fixture.tar";self.p.write_bytes(self.pack)
        self.patch=patch.multiple(m,PACK_BYTES=len(self.pack),PACK_SHA256=hashlib.sha256(self.pack).hexdigest(),
                                  MEMBER_BYTES=len(self.member),MEMBER_SHA256=hashlib.sha256(self.member).hexdigest(),OTHER_BYTES=len(self.other))
        self.patch.start()
    def tearDown(self): self.patch.stop();self.tmp.cleanup()

    def test_exact_full_tar(self):
        r=m.verify_archive(self.p);self.assertTrue(r["full_package_hash_verified"])
        self.assertFalse(r["installation_allowed"]); self.assertFalse(r["other_member_extracted"])
        self.assertIn("unknown",r["installed_recovery_match"])

    def test_original_digest_mismatch(self):
        bad=bytearray(self.pack);bad[-1]=1;self.p.write_bytes(bad)
        with self.assertRaises(m.Stop):m.verify_archive(self.p)

    def test_original_length_mismatch(self):
        self.p.write_bytes(self.pack[:-1])
        with self.assertRaises(m.Stop):m.verify_archive(self.p)

    def test_single_member_repack_requires_explicit_mode(self):
        self.p.write_bytes(archive([(m.MEMBER,self.member)]))
        with self.assertRaises(m.Stop):m.verify_archive(self.p)
        r=m.verify_archive(self.p,recovery_only=True)
        self.assertFalse(r["full_package_hash_verified"]);self.assertFalse(r["installation_allowed"])

    def test_unexpected_and_duplicate_member(self):
        for entries in [[("../recovery.img.lz4",self.member)],[(m.MEMBER,self.member),(m.MEMBER,self.member)],
                        [(m.MEMBER,self.member),("unrelated.bin",b"x")]]:
            with self.subTest(entries=entries):
                self.p.write_bytes(archive(entries))
                with self.assertRaises(m.Stop):m.verify_archive(self.p,recovery_only=True)

    def test_wrong_member_bytes(self):
        self.p.write_bytes(archive([(m.MEMBER,b"x"*len(self.member))]))
        with self.assertRaises(m.Stop):m.verify_archive(self.p,recovery_only=True)

    def test_no_full_pack_vbmeta_extraction(self):
        out,r=m.stage_member(self.p,self.root)
        self.assertEqual(set(x.name for x in out.iterdir()),{m.MEMBER,"RECOVERY-RECEIPT.json"})
        self.assertEqual((out/m.MEMBER).read_bytes(),self.member)
        self.assertFalse(r["device_write"]);self.assertFalse(r["other_member_extracted"])
        self.assertFalse(json.loads((out/"RECOVERY-RECEIPT.json").read_bytes())["installation_allowed"])

    def test_compare_local_member_not_device(self):
        p=self.root/m.MEMBER;p.write_bytes(self.member)
        self.assertIn("unknown",m.check_member_file(p)["installed_recovery_match"])

    def test_fetch_pinned_url_and_only_member_retained(self):
        opener=Opener(Response(self.pack));progress=[];out,r=m.fetch_exact(self.root,opener,lambda current,total:progress.append((current,total)))
        self.assertEqual(opener.calls,[(m.ASSET_URL,30)])
        self.assertEqual(set(x.name for x in out.iterdir()),{m.MEMBER,"RECOVERY-RECEIPT.json"})
        self.assertFalse(any(x.name.startswith("POCKETNEX-v9-recovery-download-") for x in self.root.iterdir()))
        self.assertFalse(r["device_write"])
        self.assertEqual(progress[-1],(len(self.pack),len(self.pack)))

    def test_fetch_wrong_hash_no_stage(self):
        b=bytearray(self.pack);b[-1]=1;before=set(self.root.iterdir())
        with self.assertRaises(m.Stop):m.fetch_exact(self.root,Opener(Response(b)))
        self.assertEqual(before,set(self.root.iterdir()))

    def test_fetch_wrong_length_no_stage(self):
        before=set(self.root.iterdir())
        with self.assertRaises(m.Stop):m.fetch_exact(self.root,Opener(Response(self.pack,declared=1)))
        self.assertEqual(before,set(self.root.iterdir()))

    def test_fetch_bad_redirect_no_stage(self):
        before=set(self.root.iterdir())
        with self.assertRaises(m.Stop):m.fetch_exact(self.root,Opener(Response(self.pack,url="https://example.com/file.tar")))
        self.assertEqual(before,set(self.root.iterdir()))

    def test_redirect_validation(self):
        for url in ("http://github.com/file","https://github.com.evil.test/file","https://a@github.com/file","https://github.com:123/file"):
            with self.subTest(url=url),self.assertRaises(m.Stop): m.check_https(url)
        m.check_https("https://release-assets.githubusercontent.com/asset")


if __name__ == "__main__": unittest.main(verbosity=2)
