import unittest,tempfile, pathlib, os
import provider_preflight as p
class Test(unittest.TestCase):
 def test_exact_native(self):self.assertEqual(p.classify_config(p.EXPECTED_DESKTOP+'\n'),'plasma-keyboard-native')
 def test_config_other_no_leak(self):self.assertEqual(p.classify_config('/private/user/custom.desktop'),'other-or-custom')
 def test_empty(self):self.assertEqual(p.classify_config(''),'unset')
 def test_modes(self):self.assertEqual([p.classify_mode(x) for x in ('0','1','2','3','')],['Never','NonMouseInput','AnyInput','unknown','unknown'])
 def test_package_parse(self):self.assertEqual(p.parse_packages('plasma-keyboard 6.8.4-1\nqt6-virtualkeyboard 6.12.1-1\nunknown 1\nkwin x /private\n'),{'plasma-keyboard':'6.8.4-1','qt6-virtualkeyboard':'6.12.1-1'})
 def test_exact_file(self):
  with tempfile.TemporaryDirectory() as d:
   x=pathlib.Path(d)/'f';x.write_text('Exec=plasma-keyboard\nX-KDE-Wayland-VirtualKeyboard=true\n');self.assertTrue(p.fingerprint(x,True)['exact_native_entry'])
 def test_absent(self):
  with tempfile.TemporaryDirectory() as d:self.assertEqual(p.fingerprint(pathlib.Path(d)/'absent')['result'],'absent-or-unreadable')
 @unittest.skipIf(os.name=='nt','Linux fixture checks symlink; Windows no symlink privilege')
 def test_symlink(self):
  with tempfile.TemporaryDirectory() as d:
   x=pathlib.Path(d)/'original';x.write_text('data');y=pathlib.Path(d)/'link';y.symlink_to(x);self.assertEqual(p.fingerprint(y)['result'],'unexpected-type-or-size')
 def test_classification(self):
  pkgs={'plasma-keyboard':'6.8.4-1','qt6-virtualkeyboard':'6.12.1-1'};style={'sha256':p.EXPECTED_STYLE};desk={'exact_native_entry':True}
  cases=[('other',pkgs,{'native_same_uid':1},style,desk,'OTHER_OR_UNKNOWN_CONFIGURATION'),('plasma-keyboard-native',{}, {},style,desk,'PACKAGE_VERSION_MISMATCH_OR_UNKNOWN'),('plasma-keyboard-native',pkgs,{}, {},desk,'STYLE_OR_DESKTOP_MISMATCH_OR_UNKNOWN'),('plasma-keyboard-native',pkgs,{},style,desk,'CONFIG_AND_PACKAGES_MATCH_RUNTIME_NOT_OBSERVED'),('plasma-keyboard-native',pkgs,{'native_same_uid':1},style,desk,'NATIVE_PROVIDER_IDENTITY_OBSERVED_NOT_OSK_FUNCTIONAL_PROOF')]
  for args in cases:self.assertEqual(p.classify_provider(*args[:-1]),args[-1])
 def test_no_fake_proc(self):self.assertEqual(p.process_counts('bad\n999999999\n')['native_same_uid'],0)
 def test_exact_target(self):
  with tempfile.TemporaryDirectory() as d:
   root=pathlib.Path(d); x=root/'firmware/devicetree/base/compatible';x.parent.mkdir(parents=True)
   self.assertFalse(p.exact_target(root))
   x.write_bytes(bytes([0]).join([b'samsung,beyond1lte',b'samsung,exynos9820',b'']))
   self.assertTrue(p.exact_target(root))
   x.write_bytes(bytes([0]).join([b'samsung,beyond0lte',b'samsung,exynos9820',b'']))
   self.assertFalse(p.exact_target(root))
if __name__=='__main__':unittest.main(verbosity=2)