import unittest, math, copy
from audio_route_plan import make_plan,Unqualified
V="s10_mono"; P="alsa_output.platform-s10-abox.stereo"
def vol(pct):
    return {"mono":{"value_percent":str(pct)+"%","db":f"{60*math.log10(pct/100):.2f} dB"}}
def node(i,name,pct,owner=None):
    return {"index":i,"name":name,"volume":vol(pct),"mute":False,"owner_module":owner}
def fixture():
    sinks=[node(10,V,140,99),node(20,P,110)]
    bridge={"index":30,"sink":20,"owner_module":99,"mute":False,"volume":vol(100),"corked":False}
    modules=[{"index":99,"name":"module-remap-sink","argument":f"sink_name={V} master={P} channels=1"}]
    return sinks,[bridge],modules
class Tests(unittest.TestCase):
    def plan(self,f):return make_plan(*f,V,P)
    def test_limit_two_stage(self):
        r=self.plan(fixture())
        self.assertEqual(r["recommendation"]["virtual_pct"],114)
        self.assertLessEqual(r["recommendation"]["estimated_sum_db"],6)
        self.assertEqual(r["recommendation"]["argv"],["pactl","set-sink-volume",V,"114%"])
        self.assertEqual(r["rollback_argv"][-1],"140%")
    def test_no_increase(self):
        f=fixture();f[0][0]["volume"]=vol(80)
        self.assertIsNone(self.plan(f)["recommendation"]["argv"])
    def test_extra_gain(self):
        f=fixture();f[1][0]["volume"]=vol(110)
        self.assertLess(self.plan(f)["recommendation"]["virtual_pct"],114)
    def test_one_actual_input(self):
        f=fixture();f[1].append({"index":8,"sink":10,"owner_module":123,"volume":vol(120),"mute":False,"corked":False})
        self.assertLessEqual(self.plan(f)["recommendation"]["estimated_sum_db"],6)
    def test_reject_shared_volume(self):
        f=fixture();f[2][0]["name"]="module-virtual-sink"
        with self.assertRaises(Unqualified):self.plan(f)
    def test_reject_wrong_master(self):
        f=fixture();f[2][0]["argument"]="sink_name=s10_mono master=alsa_output.other channels=1"
        with self.assertRaises(Unqualified):self.plan(f)
    def test_reject_missing_bridge(self):
        f=fixture();f[1].clear()
        with self.assertRaises(Unqualified):self.plan(f)
    def test_reject_mute(self):
        f=fixture();f[0][0]["mute"]=True
        with self.assertRaises(Unqualified):self.plan(f)
    def test_reject_other_physical_input(self):
        f=fixture();f[1].append({"index":77,"sink":20,"owner_module":100,"corked":False})
        with self.assertRaises(Unqualified):self.plan(f)
    def test_reject_two_virtual_inputs(self):
        f=fixture()
        for i in (80,81):f[1].append({"index":i,"sink":10,"owner_module":100,"corked":False})
        with self.assertRaises(Unqualified):self.plan(f)
    def test_reject_balance(self):
        f=fixture();f[0][0]["volume"]["right"]=vol(90)["mono"]
        with self.assertRaises(Unqualified):self.plan(f)
    def test_reject_wrong_scale(self):
        f=fixture();f[0][0]["volume"]["mono"]["db"]="1.00 dB"
        with self.assertRaises(Unqualified):self.plan(f)
if __name__=="__main__":unittest.main()
