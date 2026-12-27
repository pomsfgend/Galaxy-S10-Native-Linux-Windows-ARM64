#!/usr/bin/env python3
"""Check published source bytes, geometry fixtures and optional exact upstream style."""
from pathlib import Path
import hashlib,json,sys
root=Path(__file__).resolve().parent
proof=json.loads((root/"source-proof.json").read_text())
sha=lambda b:hashlib.sha256(b).hexdigest()
selector=(root/"sddm-greeter-conditional/QtVirtualKeyboard.qml").read_bytes()
greeter=(root/"sddm-greeter-conditional/S10GreeterBreeze33/style.qml").read_bytes()
patch=(root/"session-and-lockscreen-source/plasma-keyboard-height-33pct.patch").read_bytes()
assert sha(selector)==proof["greeter_selector_sha256"] and sha(greeter)==proof["greeter_style_sha256"]
assert sha(patch)==proof["source_sha256"]["session-and-lockscreen-source/plasma-keyboard-height-33pct.patch"]
assert b'VirtualKeyboardSettings.styleName = "S10GreeterBreeze33"' in selector
assert b'activeLocales = ["en_US", "ru_RU"]' in selector
assert b'active: activated && InputMethod.visible' in selector and b'visible: activated' in selector
assert b'PlasmaKeyboardSettings' not in greeter and greeter.count(b'Screen.height * 0.33, 150')==1
assert b'SPDX-License-Identifier: LicenseRef-Qt-Commercial OR GPL-3.0-only' in greeter
assert b'SPDX-License-Identifier: GPL-2.0-or-later' in selector
rows=[]
for w,h in [(640,1351),(1351,640),(800,1689),(1689,800),(360,640),(640,360),(320,240),(1920,1080)]:
 for full in [True,False]:
  a=max(h*.30,150);b=max(h*.33,150);ratio=w/b if full else min(w/b,3)
  width=ratio*b
  assert b>=a and b<=a*1.1+1e-8 and width<=w+1e-8 and abs(width/ratio-b)<1e-8 and b<=h
  rows.append({"w":w,"h":h,"full":full,"old":a,"new":b,"width":width})
assert rows==proof["geometry_cases"]
if len(sys.argv)>1:
 old=Path(sys.argv[1]).read_bytes()
 assert sha(old)==proof["official_session_style_sha256"]
 new=old.replace(b'Screen.height * 0.3, 150',b'Screen.height * 0.33, 150').replace(b'be 30% of the screen height',b'be 33% of the screen height')
 assert sha(new)==proof["candidate_session_style_sha256"] and old==new.replace(b'Screen.height * 0.33, 150',b'Screen.height * 0.3, 150').replace(b'be 33% of the screen height',b'be 30% of the screen height')
 print("PASS 16 geometry cases; exact upstream style transform, greeter/selector hashes and invariants; no runtime claim")
else:print("PASS 16 geometry cases; greeter/selector hashes and invariants; exact upstream style not supplied")
