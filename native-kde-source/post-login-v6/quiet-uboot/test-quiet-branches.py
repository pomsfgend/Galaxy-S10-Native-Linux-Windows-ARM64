import pathlib,subprocess
b=pathlib.Path.home()/'src/g973f-uboot-quiet-presentation'
text=(b/'src/board/samsung/exynos-mobile/exynos-mobile.env').read_text()
a=text.index('\tscsi scan -q;') if '\tscsi scan -q;' in text else text.index('\tscsi scan -q ||')
end=text.index('\tbootmenu -1',a)+len('\tbootmenu -1')
block=text[a:end]
mock='''
loadaddr=synthetic
scsi() { [ "$MODE" != scanfail ]; }
part() { [ "$MODE" != partfail ]; }
load() { printf 'MOCK load\\n'; if [ "$MODE" = loadfail ]; then return 1; fi; fileaddr=synthetic; if [ "$MODE" = wrongsize ]; then filesize=123; else filesize=2b400; fi; return 0; }
itest() { [ "$1" = "$3" ]; }
bootefi() { printf 'MOCK EFI %s\\n' "$1"; if [ "$MODE" = efifail ]; then return 1; fi; return 0; }
bootmenu() { printf 'MOCK MENU %s\\n' "$1"; }
'''
subprocess.run(['bash','-n'],input=mock+'\n'+block,text=True,check=True)
cases=[('loadfail',0,'file read failed'),('wrongsize',0,'size mismatch'),('efifail',1,'application failed'),('efireturn',1,'application returned'),('scanfail',1,'SCSI scan failed'),('partfail',1,'ESP start lookup failed')]
for mode,count,msg in cases:
    p=subprocess.run(['bash','-c','MODE='+mode+'\n'+mock+'\n'+block],text=True,capture_output=True,check=True)
    assert p.stdout.count('MOCK EFI ')==count and msg in p.stdout and p.stdout.count('MOCK MENU -1')==1,(mode,p.stdout)
print('PASS: 6 mock Bash branch tests; scan/part failures remain visible, same subsequent read gate, load failure and wrong size do not enter EFI, return/failure enters menu. Not an actual U-Boot parser/runtime test.')
