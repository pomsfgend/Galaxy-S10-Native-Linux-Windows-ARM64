import unittest,tempfile
from pathlib import Path
import cpu_dvfs_passive as d
class Tests(unittest.TestCase):
 def setUp(self):self.row={"cpuinfo_max_freq":"1508000","scaling_max_freq":"1508000"}
 def test_table(self):self.assertEqual(d.classify(self.row,{"cur_state":"0"},55000,75000),"driver_table_limit_no_observed_thermal_restriction_at_sample")
 def test_active(self):self.assertEqual(d.classify({**self.row,"scaling_max_freq":"1066000"},{"cur_state":"2"},84000,75000),"cooling_active_policy_restricted_not_sole_cause_proof")
 def test_other(self):self.assertEqual(d.classify({**self.row,"scaling_max_freq":"1066000"},{"cur_state":"0"},55000,75000),"policy_restricted_without_observed_cooling")
 def test_missing(self):self.assertEqual(d.classify(self.row,None,55000,75000),"unknown_missing_policy_or_cooling")
 def test_no_temp(self):self.assertEqual(d.classify(self.row,{"cur_state":"0"},None,75000),"driver_table_limit_cooling_state_zero_temperature_unknown")
 def test_trip(self):self.assertEqual(d.classify(self.row,{"cur_state":"0"},75000,75000),"driver_table_limit_cooling_zero_but_trip_reached")
 def test_same_active(self):self.assertEqual(d.classify(self.row,{"cur_state":"1"},82000,75000),"cooling_active_no_exposed_max_drop")
 def test_inconsistent(self):self.assertEqual(d.classify({**self.row,"scaling_max_freq":"1600000"},{"cur_state":"0"},55000,75000),"inconsistent_readings")
 def test_cpu(self):
  a=d.counters("cpu0 10 0 0 30 0 0 0 0 3 0\ncpu8 1 2 3 4 5 6 7 8\ncpu 10 0 0 30 0 0 0 0")
  b=d.counters("cpu0 20 0 0 60 0 0 0 0 4 0")
  self.assertEqual(d.busy_delta(a,b),{"cpu0":25.0});self.assertEqual(d.busy_delta(b,a),{})
 def test_tis(self):self.assertEqual(d.tis_delta(d.tis("442000 4\n1950000 5"),d.tis("442000 7\n1950000 6")),{"442000":3,"1950000":1})
 def test_tis_missing(self):self.assertIsNone(d.tis_delta(d.tis("442000 4"),d.tis("1950000 5")));self.assertIsNone(d.tis("442000 1\n442000 2"))
 def test_identity(self):
  with tempfile.TemporaryDirectory() as td:
   root=Path(td);p=root/"firmware/devicetree/base/compatible";p.parent.mkdir(parents=True)
   p.write_bytes(b"samsung,beyond1lte\0samsung,exynos9820\0");self.assertTrue(d.identity(root))
   p.write_bytes(b"samsung,beyond0lte\0samsung,exynos9820\0");self.assertFalse(d.identity(root))
 def test_readonly_fixture(self):
  with tempfile.TemporaryDirectory() as td:
   root=Path(td)
   def add(n,s):
    p=root/n;p.parent.mkdir(parents=True,exist_ok=True);p.write_text(s)
   for n in ("cpuinfo_max_freq","scaling_max_freq"):add("devices/system/cpu/cpufreq/policy4/"+n,"1508000")
   add("devices/system/cpu/cpufreq/policy4/related_cpus","4 5")
   add("class/thermal/thermal_zone0/type","cpucl1-thermal");add("class/thermal/thermal_zone0/temp","55000")
   add("class/thermal/thermal_zone0/trip_point_0_temp","75000");add("class/thermal/thermal_zone0/trip_point_0_type","passive")
   add("class/thermal/cooling_device0/type","cpufreq-cpu4");add("class/thermal/cooling_device0/cur_state","0")
   add("stat","cpu4 10 0 0 30 0 0 0 0")
   before={p.relative_to(root):p.read_bytes() for p in root.rglob("*") if p.is_file()}
   row,c=d.sample(root,root)
   self.assertEqual(row["policies"]["4"]["observation"],"driver_table_limit_no_observed_thermal_restriction_at_sample")
   self.assertEqual(row["policies"]["0"]["observation"],"unknown_missing_policy_or_cooling")
   self.assertEqual(before,{p.relative_to(root):p.read_bytes() for p in root.rglob("*") if p.is_file()})
if __name__=="__main__":unittest.main(verbosity=2)
