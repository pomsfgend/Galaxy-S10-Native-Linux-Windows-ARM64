#!/usr/bin/env python3
"""Create exact installed QML visual-only candidates; never edit original rootfs."""
import pathlib,sys,re,difflib,hashlib,json
root=pathlib.Path(sys.argv[1]);out=pathlib.Path(__file__).parent
files=[
 ("usr/share/plasma/shells/org.kde.plasma.desktop/contents/lockscreen/LockScreenUi.qml",2),
 ("usr/share/sddm/themes/breeze/Main.qml",3)]
def sha(b):return hashlib.sha256(b).hexdigest()
manifest=[]
for path,buttons in files:
 old=root.joinpath(path).read_bytes();s=old.decode()
 anchor="        RowLayout {\n            id: footer\n"
 assert s.count(anchor)==1
 head,tail=s.split(anchor)
 old_anchor="                margins: Kirigami.Units.smallSpacing\n"
 assert tail.count(old_anchor)==1
 new_anchor=old_anchor+"""                // S10 curved-corner touch-safe visual inset, not a credential/UI action change.
                leftMargin: Math.max(Kirigami.Units.smallSpacing, Math.min(40, Math.floor(parent.width / 10)))
                rightMargin: Math.max(Kirigami.Units.smallSpacing, Math.min(40, Math.floor(parent.width / 10)))
                bottomMargin: Math.max(Kirigami.Units.smallSpacing, Math.min(40, Math.floor(parent.height / 12)))
"""
 t=tail.replace(old_anchor,new_anchor)
 fill="                Layout.fillHeight: true\n                containmentMask: Item"
 assert t.count(fill)==buttons
 t=t.replace(fill,"                Layout.fillHeight: true\n                Layout.minimumHeight: 48\n                containmentMask: Item")
 new=head+anchor+t
 # Reverse exact insertions to verify no original statement changed (including password/auth).
 assert new.replace(new_anchor,old_anchor,1).replace("                Layout.minimumHeight: 48\n","")==s
 # Delimiter sanity outside quoted strings/comments; not a Qt parser/runtime proof.
 def brackets(q):
  q=re.sub(r'/\*.*?\*/|//[^\n]*|"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'',"",q,flags=re.S)
  st=[]; pairs={"}":"{",")":"(","]":"["}
  for ch in q:
   if ch in "{([":st.append(ch)
   elif ch in "})]":
    assert st and st.pop()==pairs[ch]
  assert not st
 brackets(new)
 dst=out/"candidate"/path;dst.parent.mkdir(parents=True,exist_ok=True);dst.write_bytes(new.encode())
 backup=out/"original"/path;backup.parent.mkdir(parents=True,exist_ok=True);backup.write_bytes(old)
 manifest.append({"path":path,"old_sha256":sha(old),"new_sha256":sha(new.encode()),"old_bytes":len(old),"new_bytes":len(new.encode()),"buttons":buttons})
# Test bounded layout for common physical/logical portrait and landscape sizes.
for w,h in [(320,640),(360,800),(800,1689),(1440,3040),(800,360),(1920,1080)]:
 for spacing in (4,8):
  side=max(spacing,min(40,w//10));bottom=max(spacing,min(40,h//12))
  assert side>=spacing and bottom>=spacing and w-2*side>=240 and h-bottom-48>0
(out/"footer-proof.json").write_text(json.dumps({"files":manifest,"result":"PASS exact reversible diff, five controls min48, delimiter/layout arithmetic. Qt parser/runtime not available on host."},indent=2)+"\n")
print("PASS exact installed lockscreen and SDDM footer source, 5 touch targets; no auth source changes; layout bounds and lexical checks passed")
