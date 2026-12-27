import importlib.util, unittest
from pathlib import Path
spec=importlib.util.spec_from_file_location("cap",Path(__file__).with_name("s10-display-capabilities.py"))
c=importlib.util.module_from_spec(spec); spec.loader.exec_module(c)
def mode(w,h,id="1",refresh=60): return {"id":id,"size":{"width":w,"height":h},"refreshRate":refresh}
def cfg(*ms): return {"outputs":[{"name":"DSI-1","connected":True,"enabled":True,"currentModeId":"1","modes":list(ms)}]}
class Test(unittest.TestCase):
 def test_native(self): self.assertEqual(list(c.available(cfg(mode(1440,3040)),{(1440,3040)})),[(1440,3040)])
 def test_not_advertised(self): self.assertEqual(c.available(cfg(mode(1080,2280)),{(1440,3040)}),{})
 def test_two_modes(self): self.assertEqual(len(c.available(cfg(mode(1440,3040),mode(1080,2280,"2")),{(1440,3040),(1080,2280)})),2)
 def test_720(self): self.assertEqual(c.available(cfg(mode(720,1520)),{(720,1520)}),{})
 def test_wrong_refresh(self): self.assertEqual(c.available(cfg(mode(1080,2280,refresh=90)),{(1080,2280)}),{})
 def test_duplicate(self):
  with self.assertRaises(ValueError): c.available(cfg(mode(1440,3040),mode(1440,3040,"2")),{(1440,3040)})
 def test_no_output(self):
  with self.assertRaises(ValueError): c.available({"outputs":[]},{})
 def test_dsc(self):
  for m in c.MODES: self.assertTrue(c.validate_mode(m))
 def test_gpu_stock(self): self.assertEqual(c.STOCK_GPU[702],2093)
 def test_gpu_no_provider(self): self.assertFalse(c.gpu_candidate(702))
 def test_gpu_partial_evidence(self): self.assertFalse(c.gpu_candidate(702,mif_provider=True,lifecycle=True))
 def test_gpu_policy_complete(self): self.assertTrue(c.gpu_candidate(702,mif_provider=True,lifecycle=True,cooling=True))
 def test_gpu_no_oc(self): self.assertFalse(c.gpu_candidate(806,mif_provider=True,lifecycle=True,cooling=True))
if __name__=="__main__": unittest.main(verbosity=2)
