#!/usr/bin/env python3
"""Exact installed SDDM embedded QtVK language candidate; no hardware/auth edits."""
import pathlib,sys,hashlib,json
p=pathlib.Path(__file__).parent;root=pathlib.Path(sys.argv[1])
path="usr/share/sddm/themes/breeze/QtVirtualKeyboard.qml"
old=root.joinpath(path).read_bytes();s=old.decode()
a="import QtQuick.VirtualKeyboard as QtVK\n"
b=a+"import QtQuick.VirtualKeyboard.Settings as VKSettings\n"
assert s.count(a)==1
x="    id: inputPanel\n"
y=x+"""    // Limit this greeter's built-in language selector only when both layouts exist.
    // Keep English as the initial locale; no authentication or password changes.
    property bool s10LocalesConfigured: false
    function configureS10Locales() {
        if (s10LocalesConfigured) {
            return;
        }
        const available = VKSettings.VirtualKeyboardSettings.availableLocales
        if (available.indexOf("en_US") >= 0 && available.indexOf("ru_RU") >= 0) {
            s10LocalesConfigured = true;
            VKSettings.VirtualKeyboardSettings.activeLocales = ["en_US", "ru_RU"];
            VKSettings.VirtualKeyboardSettings.locale = "en_US";
        }
    }
    Component.onCompleted: configureS10Locales()
    Connections {
        target: VKSettings.VirtualKeyboardSettings
        function onAvailableLocalesChanged() { inputPanel.configureS10Locales(); }
    }
"""
assert s.count(x)==1
t=s.replace(a,b).replace(x,y)
assert t.replace(b,a).replace(y,x)==s
for name,data in (("original",old),("candidate",t.encode())):
 f=p/name/path;f.parent.mkdir(parents=True,exist_ok=True);f.write_bytes(data)
h=lambda z:hashlib.sha256(z).hexdigest()
(p/"locale-proof.json").write_text(json.dumps({"path":path,"old_sha256":h(old),"new_sha256":h(t.encode()),"old_bytes":len(old),"new_bytes":len(t.encode()),"scope":"Only QtVK settings import and guarded initial locale + standard activated language list. Original auth and keyboard callbacks unchanged."},indent=2)+"\n")
print("PASS exact reversible locale-only QML delta")
