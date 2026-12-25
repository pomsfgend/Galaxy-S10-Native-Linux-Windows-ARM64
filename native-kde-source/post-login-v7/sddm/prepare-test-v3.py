import pathlib,hashlib
p=pathlib.Path(__file__).parent
old=(p/'Main-v2.qml').read_bytes()
assert hashlib.sha256(old).hexdigest()=='ea1f8fb6ffabbefbd0513d59b4850ce6079693fa9abd436ed873cefcc9a0bbfc'
s=old.decode('utf-8'); a='            height: root.height + Kirigami.Units.gridUnit * 3'; b='''            // Keep the entire login/action layout above the real footer,
            // including short landscape screens. Do not change auth actions
            // or the VirtualKeyboard's own visibility/shift handling.
            height: Math.max(1, Math.min(root.height, footer.y - Math.max(Kirigami.Units.largeSpacing, 12)))'''
assert s.count(a)==1
new=s.replace(a,b,1)
(p/'Main.qml').write_bytes(new.encode('utf-8'))
assert new.replace(b,a,1).encode('utf-8')==old
# Geometry envelope only: actual QML layout depends on implicit item sizes.
for w,h in [(1351,640),(640,1351),(1689,800),(800,1689)]:
 for unit in (14,18,22):
  for gap in (12,18,24):
   footer_h=max(64,min(80,h//10)); bottom=max(8,min(40,h//12)); top=h-footer_h-bottom
   stack=max(1,min(h,top-gap))
   assert stack+gap<=top and top+footer_h+bottom==h
   assert stack/2>160
   assert h+3*unit>h and stack<h
print('PASS: exact one binding replacement reversible; 36 geometry envelopes, not actual layout/runtime proof')
