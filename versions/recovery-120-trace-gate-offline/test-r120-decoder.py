import importlib.util,pathlib
p=pathlib.Path(__file__).parent
sp=importlib.util.spec_from_file_location('d',p/'decode-r120-log.py');d=importlib.util.module_from_spec(sp);sp.loader.exec_module(d)
a=(p/'mock-prehandoff.bin').read_bytes();b=(p/'mock-return.bin').read_bytes()
assert [r['tag'] for r in d.decode(a)['records']]==[200,201,202,203,204]
assert [r['tag'] for r in d.decode(b)['records']]==[205]
bad=bytearray(a);bad[76]^=1
for f in (bad,a[:-1],bytes(48)):
 try:d.decode(bytes(f))
 except ValueError:pass
 else:raise AssertionError('malformed trace accepted')
print('PASS decoder: exact prehandoff and return, CRC corruption/truncation/bad-header refusal')
