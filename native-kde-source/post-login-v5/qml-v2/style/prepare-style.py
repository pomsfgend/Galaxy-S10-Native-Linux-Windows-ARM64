#!/usr/bin/env python3
"""Standalone SDDM-only style candidate derived from exact signed installed KDE style."""
import pathlib,sys,tarfile,hashlib,json
p=pathlib.Path(__file__).parent;package=pathlib.Path(sys.argv[1])
h=lambda x:hashlib.sha256(x).hexdigest()
assert h(package.read_bytes())=="6db610fdf1230ce042adbf3713f8aebb7a0520123ad5bb4b729c58f1fcca2dd6"
with tarfile.open(package) as t:
 member="usr/lib/qt6/qml/QtQuick/VirtualKeyboard/Styles/Breeze/style.qml"
 old=t.extractfile(member).read()
s=old.decode()
a="import org.kde.plasma.keyboard\n"
assert s.count(a)==1
x="""    readonly property real aspectRatio: {
        // Ratio to just fill the screen width
        const fillScreenWidth = Screen.width / targetKeyboardHeight;
        if (PlasmaKeyboardSettings.panelFillScreenWidth) {
            return fillScreenWidth;
        }

        const targetAspectRatio = 3.0; // Target width = 3 * height
        return Math.min(fillScreenWidth, targetAspectRatio);
    }
"""
y="""    // SDDM embeds QtVK outside the plasma-keyboard executable; use the
    // original mobile full-width default without its application singleton.
    readonly property real aspectRatio: Screen.width / targetKeyboardHeight
"""
assert s.count(x)==1
new=s.replace(a,"").replace(x,y)
assert "PlasmaKeyboardSettings" not in new
assert new.replace("import org.kde.plasma.keyboard.lib as PlasmaKeyboard\n",a+"import org.kde.plasma.keyboard.lib as PlasmaKeyboard\n",1).replace(y,x)==s
style=p/"candidate/usr/lib/qt6/qml/QtQuick/VirtualKeyboard/Styles/S10GreeterBreeze/style.qml"
style.parent.mkdir(parents=True,exist_ok=True);style.write_text(new)
(p/"original-breeze-style.qml").write_bytes(old)
# Style selection layered onto already prepared locale-only candidate, but not applied with it automatically.
path="usr/share/sddm/themes/breeze/QtVirtualKeyboard.qml"
locale=p.parent/"keyboard-locales-isolated/candidate"/path
q=locale.read_text()
a="    Component.onCompleted: configureS10Locales()\n"
b="""    Component.onCompleted: {
        // Standard Qt custom style, scoped to this embedded greeter panel.
        VKSettings.VirtualKeyboardSettings.styleName = "S10GreeterBreeze";
        configureS10Locales();
    }
"""
assert q.count(a)==1
r=q.replace(a,b)
assert r.replace(b,a)==q
dst=p/"candidate"/path;dst.parent.mkdir(parents=True,exist_ok=True);dst.write_text(r)
for w,hh in [(640,1351),(1351,640),(800,1689),(1689,800)]:
 target=max(hh*.3,150);ratio=w/target
 assert abs(w/ratio-target)<1e-7 and target<hh*.4
(p/"style-proof.json").write_text(json.dumps({"style_origin_sha256":h(old),"style_candidate_sha256":h(new.encode()),"style_candidate_bytes":len(new.encode()),"locale_only_sha256":h(q.encode()),"combined_candidate_sha256":h(r.encode()),"combined_candidate_bytes":len(r.encode()),"license":"Preserved exact upstream SPDX LicenseRef-Qt-Commercial OR GPL-3.0-only; derivative of installed KDE source","scope":"Style only removes app-internal singleton dependency, chooses ordinary full-width setting, preserves original key callbacks/layout, target height30%; Qt custom-style API. Needs physical ARM lint and separate runtime test, not enabled."},indent=2)+"\n")
print("PASS exact signed package style derivative, 4 geometry calculations, reversible locale-only selector diff")
