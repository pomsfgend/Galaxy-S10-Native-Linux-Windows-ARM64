from classify_stock_cid import classify
cases=[
(['[ 1.0] dhd_check_module_cid: CIS MATCH FOUND : murata_mur_1rh_es43'],'STOCK_RESOLVED_CID_MATCH','nvram.txt_1rh_es43_b1'),
(['dhd_check_module: This module is semco_sem_e43_cs51'],'STOCK_RESOLVED_CID_MATCH','nvram.txt_CS01_semco_b1'),
(['dhd_check_module_cid: CIS MATCH FOUND : semco_sem_e43_cs53'],'STOCK_RESOLVED_CID_MATCH','nvram.txt_CS01_semco_b1'),
(['dhd_check_module_cid: CIS MATCH FOUND : semco_sem_e43_cs51','dhd_check_module_cid: CIS MATCH FOUND : semco_sem_e43_cs53'],'STOCK_RESOLVED_CID_MATCH','nvram.txt_CS01_semco_b1'),
(['dhd_bus_download_firmware: firmware path=/vendor/etc/wifi/bcmdhd_sta.bin_b1, nvram path=/vendor/etc/wifi/nvram.txt_CS01_semco_b1'],'STOCK_PATH_ONLY_NOT_MODULE_ID','nvram.txt_CS01_semco_b1'),
(['dhd_check_module_cid: CIS MATCH FOUND : semco_sem_e43_cs51','dhd_bus_download_firmware: firmware path=/vendor/etc/wifi/bcmdhd_sta.bin_b1, nvram path=/vendor/etc/wifi/nvram.txt_CS01_semco_b1'],'STOCK_RESOLVED_CID_MATCH','nvram.txt_CS01_semco_b1'),
(['dhd_check_module_cid: CIS MATCH FOUND : murata_mur_1rh_es43','dhd_check_module_cid: CIS MATCH FOUND : semco_sem_e43_cs51'],'CONFLICT_OR_UNKNOWN',None),
(['dhd_check_module_cid: CIS MATCH FOUND : murata_mur_1rh_es43','dhd_bus_download_firmware: firmware path=/vendor/etc/wifi/bcmdhd_sta.bin_b1, nvram path=/vendor/etc/wifi/nvram.txt_CS01_semco_b1'],'CONFLICT_OR_UNKNOWN',None),
(['dhd_check_module_cid: CIS MATCH FOUND : samsung'],'CONFLICT_OR_UNKNOWN',None),
(['BCM4375B1 Beyond E43 Ant0 [Baseline: 0173]','PCI 14e4:4475 subsystem 14e4:4375','bcm4375B1_semco.hcd'],'NO_EXACT_STOCK_EVIDENCE',None),
(['some text murata_mur_1rh_es43','nvram.txt_CS01_semco_b1','MAC 00:11:22:33:44:55'],'NO_EXACT_STOCK_EVIDENCE',None),
(['dhd_check_module_cid: CIS MATCH FOUND : semco_sem_e43_cs51 unrelated'],'NO_EXACT_STOCK_EVIDENCE',None),
]
for lines,status,candidate in cases:
 r=classify(lines);assert r['status']==status and r['candidate']==candidate and not r['installationAuthorized'] and not r['moduleIdentityProven'],r
assert classify(['dhd_check_module_cid: CIS MATCH FOUND : murata_mur_1rh_es43','dhd_bus_download_firmware: firmware path=/vendor/etc/wifi/bcmdhd_sta.bin_b1, nvram path=/vendor/etc/wifi/nvram.txt_1rh_es43_b1'])['pathCorroborated']
print(f'{len(cases)+1} synthetic cases PASS; no device access or raw log output')
