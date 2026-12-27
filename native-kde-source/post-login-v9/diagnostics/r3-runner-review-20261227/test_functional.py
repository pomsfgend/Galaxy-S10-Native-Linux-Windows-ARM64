import tempfile,unittest,json
from pathlib import Path
from unittest.mock import patch
import s10_functional as s
class Test(unittest.TestCase):
    def test_file(self):
        with tempfile.TemporaryDirectory() as d:
            p=Path(d); self.assertEqual(s.file_roundtrip(p)["status"],"PASS"); self.assertEqual(list(p.iterdir()),[])
    def test_missing(self):
        with patch("shutil.which",return_value=None): self.assertEqual(s.media(Path("."))["status"],"SKIP")
    def test_media_exact(self):
        with tempfile.TemporaryDirectory() as d:
            p=Path(d)
            def run(args,*unused,**kw):
                if args[-1].endswith("decoded.rgb"): (p/"decoded.rgb").write_bytes((p/"synthetic.rgb").read_bytes())
                return ({"status":"PASS"},"")
            with patch("shutil.which",return_value="ffmpeg"),patch.object(s,"command",side_effect=run):
                self.assertTrue(s.media(p)["exact_pixel_roundtrip"])
    def test_media_bad(self):
        with tempfile.TemporaryDirectory() as d:
            with patch("shutil.which",return_value="ffmpeg"),patch.object(s,"command",return_value=({"status":"PASS"},"")):
                self.assertEqual(s.media(Path(d))["status"],"FAIL")
    def test_h264_no_codec(self):
        with patch("shutil.which",return_value="ffmpeg"),patch.object(s,"command",return_value=({"status":"PASS"},"missing")):
            self.assertEqual(s.h264(Path("."))["status"],"SKIP")
    def test_h264_fixture(self):
        with tempfile.TemporaryDirectory() as d:
            p=Path(d)
            def run(args,*unused,**kw):
                if "-encoders" in args:return {"status":"PASS"},"libx264"
                if "-decoders" in args:return {"status":"PASS"},"h264"
                if args[-1].endswith("h264-decoded.yuv"):
                    (p/"h264-decoded.yuv").write_bytes((p/"h264-source.yuv").read_bytes())
                return {"status":"PASS"},""
            with patch("shutil.which",return_value="ffmpeg"),patch.object(s,"command",side_effect=run):
                self.assertEqual(s.h264(p)["status"],"PASS")
    def test_qt_absent(self):
        with patch.object(s,"command",return_value=({"status":"PASS"},'{"status":"SKIP"}')):
            self.assertEqual(s.qt(Path("."))["status"],"SKIP")
    def test_qt_bad(self):
        with patch.object(s,"command",return_value=({"status":"PASS"},"bad")):
            self.assertEqual(s.qt(Path("."))["status"],"FAIL")
    def test_gpu_missing(self):
        with patch("shutil.which",return_value=None): self.assertEqual(s.graphics(Path("."))["status"],"SKIP")
    def test_atomic(self):
        with tempfile.TemporaryDirectory() as d:
            p=Path(d)/"report.json"; s.atom(p,{"a":1}); s.atom(p,{"a":2}); self.assertEqual(json.loads(p.read_text()),{"a":2}); self.assertFalse(p.with_suffix(".tmp").exists())
    def test_target(self):
        with patch.object(s,"admitted",return_value=False):self.assertEqual(s.main([]),2)
if __name__=="__main__":unittest.main()
