#!/usr/bin/env python3
"""Own widget, offscreen and no physical input or compositor injection."""
import json, sys
try:
    from PyQt6.QtWidgets import QApplication,QListWidget,QAbstractItemView
    from PyQt6.QtCore import Qt
    from PyQt6.QtTest import QTest
except ImportError:
    print(json.dumps({"status":"SKIP","reason":"PyQt6 unavailable; no package installation"})); sys.exit(0)
app=QApplication([])
w=QListWidget(); w.resize(240,180); w.setSelectionMode(QAbstractItemView.SelectionMode.MultiSelection)
for i in range(100):w.addItem("Synthetic item %d"%i)
w.show(); app.processEvents()
for row in (0,1,2):
    item=w.item(row); QTest.mouseClick(w.viewport(),Qt.MouseButton.LeftButton,Qt.KeyboardModifier.NoModifier,w.visualItemRect(item).center())
app.processEvents()
selected=sorted(w.row(item) for item in w.selectedItems())
bar=w.verticalScrollBar(); before=bar.value(); bar.setValue(min(10,bar.maximum())); app.processEvents()
ok=selected==[0,1,2] and bar.value()>before
print(json.dumps({"status":"PASS" if ok else "FAIL","selected_rows":selected,"scroll_delta":bar.value()-before,
"scope":"synthetic QListWidget in own offscreen Qt process; not Dolphin/KWin/Writer physical behavior"}))
