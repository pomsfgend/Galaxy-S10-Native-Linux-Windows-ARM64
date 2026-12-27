import importlib.util, math, os, pathlib, tempfile, unittest, re
spec=importlib.util.spec_from_file_location("candidate",pathlib.Path(__file__).with_name("g973f-kde-modest-trial.py"));m=importlib.util.module_from_spec(spec);spec.loader.exec_module(m)
if not hasattr(os,"geteuid"):os.geteuid=lambda:0
# Windows fixtures use owner UID 0 on NT; actual admission only on Linux.
class Fake:
 def __init__(self,c,active=True,mutate=None):self.c=c;self.active=active;self.live_writes=0;self.mutate=mutate
 def root(self,env):return pathlib.Path(env["XDG_CONFIG_HOME"]) if env else self.c
 def read(self,t,env=None):
  f,g,k,d,v=t;b=(self.root(env)/f).read_bytes()
  # only test fixture keys
  zone=b.split(("["+g+"]\n").encode(),1)[1].split(b"\n[",1)[0]
  match=re.search(rb"(?:^|\n)"+k.encode()+rb"=([^\r\n]+)",zone)
  return match[1].decode() if match else d
 def write(self,t,notify,env=None):
  f,g,k,d,v=t;p=self.root(env)/f;b=p.read_bytes()
  old=(k+"="+self.read(t,env)).encode()
  if old in b:b=b.replace(old,(k+"="+v).encode(),1)
  else:b=b.replace(("["+g+"]\n").encode(),("["+g+"]\n"+k+"="+v+"\n").encode(),1)
  if (self.mutate=="preview" and not notify) or (self.mutate=="live" and notify):b+=b"\n[Unexpected]\nChange=yes\n"
  p.write_bytes(b)
  if notify:self.live_writes+=1
 def effects(self):return {"loaded":self.read(m.TARGETS["blur"])!="false","active":self.active and self.read(m.TARGETS["blur"])!="false"}
 def support(self):return ["KWin version: 6.8.4","OpenGL renderer string: Panfrost"]
 def output_mode(self):return ["Modes: 1:1440x3040@60.00*!"]
 def reload(self):pass
def fixture(root,factor="1",active=True,mutate=None):
 c=root/"config";c.mkdir();b=root/"state";b.mkdir()
 (c/"kdeglobals").write_bytes(("[KDE]\nAnimationDurationFactor="+factor+"\n[General]\nTouchMode=true\n").encode())
 (c/"kwinrc").write_bytes(b"[Plugins]\nblurEnabled=true\n[Wayland]\nInputMethod=keep\n[Other]\nUnrelated=keep\n")
 return c,b,Fake(c,active,mutate)
def setup():
 t=tempfile.TemporaryDirectory();return t,pathlib.Path(t.name).resolve()
class Tests(unittest.TestCase):
 def test_mapping(self):
  self.assertTrue(m.eligible("animation","1",{}))
  self.assertTrue(m.eligible("animation","0.9",{}))
  for f in ("0.75","0.5","0"):self.assertFalse(m.eligible("animation",f,{}))
  for f in ("nan","inf","-1","bad"):
   with self.assertRaises(RuntimeError):m.eligible("animation",f,{})
 def test_strict_diff(self):
  a=b"[KDE]\nAnimationDurationFactor=1\n[General]\nTouchMode=true\n"
  b=a.replace(b"=1",b"=0.75")
  self.assertTrue(m.scoped_diff(a,b,"KDE","AnimationDurationFactor","0.75"))
  with self.assertRaises(RuntimeError):m.scoped_diff(a,b.replace(b"TouchMode=true",b"TouchMode=false"),"KDE","AnimationDurationFactor","0.75")
 def test_absent_line(self):
  a=b"[KDE]\nOther=keep\n"
  b=b"[KDE]\nAnimationDurationFactor=0.75\nOther=keep\n"
  self.assertTrue(m.scoped_diff(a,b,"KDE","AnimationDurationFactor","0.75"))
 def test_duplicate(self):
  a=b"[KDE]\nAnimationDurationFactor=1\nAnimationDurationFactor=2\n"
  with self.assertRaises(RuntimeError):m.without_key(a,"KDE","AnimationDurationFactor")
 def test_animation_preserve_blur_and_touch(self):
  t,p=setup()
  with t:
   c,b,s=fixture(p);orig={x.name:x.read_bytes() for x in c.iterdir()};r=m.pilot("animation",c,b,s)
   self.assertEqual(r["stage"],"applied-config-only");self.assertEqual(s.live_writes,1)
   self.assertEqual((c/"kwinrc").read_bytes(),orig["kwinrc"])
   self.assertEqual((c/"kdeglobals").read_bytes(),orig["kdeglobals"].replace(b"Factor=1",b"Factor=0.75"))
   self.assertEqual(m.rollback(c,b,pathlib.Path(r["backup"]),s)["stage"],"rolled-back")
   self.assertEqual({x.name:x.read_bytes() for x in c.iterdir()},orig)
 def test_faster_untouched(self):
  t,p=setup()
  with t:
   c,b,s=fixture(p,"0.5")
   self.assertEqual(m.pilot("animation",c,b,s)["stage"],"unchanged");self.assertEqual(s.live_writes,0)
 def test_inactive_blur_unchanged(self):
  t,p=setup()
  with t:
   c,b,s=fixture(p,active=False)
   self.assertEqual(m.pilot("blur",c,b,s)["stage"],"unchanged");self.assertEqual(s.live_writes,0)
 def test_explicit_blur_separate(self):
  t,p=setup()
  with t:
   c,b,s=fixture(p);old=(c/"kdeglobals").read_bytes()
   r=m.pilot("blur",c,b,s);self.assertEqual(r["stage"],"applied-config-only")
   self.assertEqual((c/"kdeglobals").read_bytes(),old);self.assertIn(b"blurEnabled=false",(c/"kwinrc").read_bytes())
 def test_preview_mutation_refusal(self):
  t,p=setup()
  with t:
   c,b,s=fixture(p,mutate="preview");old=(c/"kdeglobals").read_bytes()
   with self.assertRaises(RuntimeError):m.pilot("animation",c,b,s)
   self.assertEqual(s.live_writes,0);self.assertEqual((c/"kdeglobals").read_bytes(),old)
 def test_live_mismatch_stops(self):
  t,p=setup()
  with t:
   c,b,s=fixture(p,mutate="live")
   with self.assertRaises(RuntimeError):m.pilot("animation",c,b,s)
   receipt=next(b.glob("trial-*"));self.assertIn("unverified-write-stop",(receipt/"receipt.json").read_text())
   with self.assertRaises(RuntimeError):m.rollback(c,b,receipt,s)
 def test_concurrent_edit_refusal(self):
  t,p=setup()
  with t:
   c,b,s=fixture(p);r=m.pilot("animation",c,b,s)
   path=c/"kdeglobals";path.write_bytes(path.read_bytes()+b"\n[Later]\nDoNotOverwrite=true\n")
   after=path.read_bytes()
   with self.assertRaises(RuntimeError):m.rollback(c,b,pathlib.Path(r["backup"]),s)
   self.assertEqual(path.read_bytes(),after)
if __name__=="__main__":unittest.main(verbosity=2)
