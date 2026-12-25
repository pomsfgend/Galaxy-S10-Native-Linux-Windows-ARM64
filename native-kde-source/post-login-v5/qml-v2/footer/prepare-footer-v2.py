#!/usr/bin/env python3
"""From exact previous footer v1 candidates, create touch-size v2 (no device edits)."""
import pathlib,hashlib,json,re
p=pathlib.Path(__file__).parent;prior=p.parent/"footer-insets-isolated"/"candidate"
paths=[("usr/share/plasma/shells/org.kde.plasma.desktop/contents/lockscreen/LockScreenUi.qml",["virtualKeyboardButton","keyboardButton"]),
 ("usr/share/sddm/themes/breeze/Main.qml",["virtualKeyboardButton","keyboardButton","sessionButton"])]
def sha(b):return hashlib.sha256(b).hexdigest()
manifest=[]
for path,buttons in paths:
 s=prior.joinpath(path).read_text()
 anchor="        RowLayout {\n            id: footer\n"
 assert s.count(anchor)==1
 head,tail=s.split(anchor)
 oldspacing="            spacing: Kirigami.Units.smallSpacing\n"
 count=" + ".join("("+b+".visible ? 1 : 0)" for b in buttons)
 newspacing="""            spacing: Math.max(Kirigami.Units.smallSpacing, 8)
            readonly property int visibleButtonCount: """+count+"""
            // Constrain the row to its actual width and leave room for the battery.
            readonly property real buttonWidthBudget: Math.max(56, Math.floor((width - (footerBattery.visible ? footerBattery.implicitWidth : 0) - spacing * (visibleButtonCount + 1)) / Math.max(1, visibleButtonCount)))
            readonly property real targetHeight: Math.max(64, Math.min(80, Math.floor(parent.height / 10)))
"""
 assert tail.count(oldspacing)==1
 t=tail.replace(oldspacing,newspacing)
 old="                Layout.minimumHeight: 48\n"
 new="""                Layout.minimumHeight: footer.targetHeight
                Layout.minimumWidth: Math.min(72, footer.buttonWidthBudget)
                Layout.maximumWidth: footer.buttonWidthBudget
                font.pixelSize: 20
                icon.width: 36
                icon.height: 36
"""
 assert t.count(old)==len(buttons)
 t=t.replace(old,new)
 assert t.count("            Battery {}")==1
 t=t.replace("            Battery {}","            Battery { id: footerBattery }")
 newtext=head+anchor+t
 assert newtext.replace(newspacing,oldspacing,1).replace(new,old).replace("            Battery { id: footerBattery }","            Battery {}")==s
 dst=p/"candidate"/path;dst.parent.mkdir(parents=True,exist_ok=True);dst.write_text(newtext)
 oldfile=p/"original-v1"/path;oldfile.parent.mkdir(parents=True,exist_ok=True);oldfile.write_text(s)
 manifest.append({"path":path,"old_sha256":sha(s.encode()),"new_sha256":sha(newtext.encode()),"old_bytes":len(s.encode()),"new_bytes":len(newtext.encode()),"buttons":len(buttons)})
# Numeric width/height budget for actual 225%-scaled 640x1351 and swapped orientation.
for w,h in [(640,1351),(1351,640),(800,1689),(1689,800)]:
 for count in range(1,4):
  for battery in (70,100,140):
   side=max(8,min(40,w//10));inner=w-2*side
   budget=max(56,(inner-battery-8*(count+1))//count)
   assert budget>=72 and count*budget+battery+8*(count+1)<=inner
   assert 64<=max(64,min(80,h//10))<=80
(p/"footer-v2-proof.json").write_text(json.dumps({"files":manifest,"result":"PASS reversible exact v1 source diff; 36 layout budget cases at actual 225%/landscape and 180%; existing text/actions preserved. No Qt runtime yet."},indent=2)+"\n")
print("PASS exact footer v2, 36 layout-budget cases, no callback/auth changes")
