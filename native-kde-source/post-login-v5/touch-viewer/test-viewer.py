import pathlib,tempfile,json
from viewer import load,render,LIMIT
p=pathlib.Path(__file__).parent
sample='Line\n"}; Qt.quit(); // __FILE_TEXT__\nПривет'
r=render((p/'viewer.qml.template').read_text(encoding='utf-8-sig'),'x".txt',sample)
assert json.dumps(sample,ensure_ascii=True) in r and json.dumps('x".txt') in r
assert 'readOnly: true' in r and 'activeFocusOnPress: false' in r
with tempfile.TemporaryDirectory() as td:
 f=pathlib.Path(td)/'sample.txt';f.write_text(sample,encoding='utf-8');before=f.read_bytes();assert load(f)==sample and f.read_bytes()==before
 f.write_bytes(b'ab\x00c')
 try: load(f)
 except ValueError: pass
 else: raise AssertionError('binary not rejected')
 f.write_bytes(b'a'*(LIMIT+1))
 try: load(f)
 except ValueError: pass
 else: raise AssertionError('size not bounded')
(p/'Viewer-test.qml').write_text(r,encoding='utf-8')
print('PASS: read-only selection, escaped QML text, binary & size rejection; Qt runtime lint pending')
