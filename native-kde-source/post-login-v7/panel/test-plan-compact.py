import pathlib,importlib.util
p=pathlib.Path(__file__).with_name('plan-compact-panel.py')
spec=importlib.util.spec_from_file_location('planner',p);m=importlib.util.module_from_spec(spec);spec.loader.exec_module(m)
created=[44,45,46,47];order=[44,23,24,45,25,46,26,27,37,38,47];r={'panel':22,'initialRotation':8,'created':created,'desired':order}
pc='[Other]\nkeep=yes\n\n[PlasmaViews][Panel 22]\nfloating=0\npanelLengthMode=0\nshell=org.kde.plasma.desktop\n\n[PlasmaViews][Panel 22][Defaults]\nthickness=92\n\n'
a='[Containments][22]\nplugin=org.kde.panel\nlocation=3\nlastScreen=0\n\n[Containments][22][General]\nAppletOrder='+';'.join(map(str,order))+'\n\n'
for i,t in zip(m.ORIGINAL,m.TYPES):a+=f'[Containments][22][Applets][{i}]\nplugin={t}\n\n'
for i in created:
 a+=f'[Containments][22][Applets][{i}]\nplugin=org.kde.plasma.panelspacer\n\n'
 if i in (44,47):a+=f'[Containments][22][Applets][{i}][Configuration][General]\nexpanding=false\nlength={68 if i==44 else 24}\n\n'
a+='[Containments][22][Applets][27][Applets][33]\nplugin=org.kde.plasma.manage-inputmethod\n\n[Containments][22][Applets][27][General]\nextraItems=org.kde.plasma.volume,org.kde.plasma.manage-inputmethod\nshownItems=org.example.hidden\\,escape,org.kde.plasma.volume\nhiddenItems=org.kde.plasma.manage-inputmethod,org.example.other\n\n[Other]\nlaunchers=DO_NOT_TOUCH\n'
pb,ab=pc.encode(),a.encode();np,na,changes=m.plan(pb,ab,r)
assert np==pb.replace(b'thickness=92',b'thickness=46')
expect=ab.replace(b'shownItems=org.example.hidden\\,escape,org.kde.plasma.volume',b'shownItems=org.example.hidden\\,escape,org.kde.plasma.volume,org.kde.plasma.manage-inputmethod').replace(b'hiddenItems=org.kde.plasma.manage-inputmethod,org.example.other',b'hiddenItems=org.example.other')
assert na==expect and len(changes)==3
# Absent shownItems correctly inserts just the new field; no duplicate.
np,na,_=m.plan(pb,ab.replace(b'shownItems=org.example.hidden\\,escape,org.kde.plasma.volume\n',b''),r)
assert b'shownItems=org.kde.plasma.manage-inputmethod\n' in na
np,na,changes=m.plan(pb,expect,r)
assert na==expect and len(changes)==1
for badp,bada in [(pb.replace(b'panelLengthMode=0',b'panelLengthMode=2'),ab),(pb.replace(b'thickness=92',b'thickness=46'),ab),(pb,ab.replace(b'location=3',b'location=4')),(pb,ab.replace(b'length=68',b'length=24')),(pb,ab.replace(b'plugin=org.kde.plasma.manage-inputmethod',b'plugin=org.kde.plasma.fake'))]:
 try:m.plan(badp,bada,r)
 except ValueError:pass
 else:raise AssertionError('unsafe scope allowed')
print('PASS: compact height46 only, existing tray keyboard shown/hidden exact token changes, escaped list preserved, absent/default list, no duplicate, CR-independent byte preservation, invalid panel/location/height/spacer/keyboard refusal. Synthetic local snapshots only.')
