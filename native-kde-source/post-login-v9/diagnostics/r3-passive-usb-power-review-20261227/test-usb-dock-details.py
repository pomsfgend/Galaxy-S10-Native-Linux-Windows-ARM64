import unittest
from pathlib import Path
from s10_auto_run import usb_dock_details,usb
class Probe:
    def __init__(self,values=None,trees=None):self.values=values or {};self.trees=trees or {};self.reads=[]
    def read(self,p):
        p=str(p);self.reads.append(p);return self.values.get(p)
    def glob(self,p,pattern):return [Path(x) for x in self.trees.get(p,[])]
    def helper(self,name,limit):return 'DWC3 dr_mode=peripheral maximum-speed=high-speed\nRESULT=PERIPHERAL_ONLY\n'
class Tests(unittest.TestCase):
    def test_absence(self):
        r=usb_dock_details(Probe());self.assertEqual(r['usbc_report']['reported_current_now_uA_if_exposed'],'not_exposed_or_unreadable')
        self.assertFalse(r['fast_charge_verified']);self.assertEqual(r['non_root_total_including_unknown'],0)
    def test_pd_separation(self):
        u='/sys/class/power_supply/max77705-usbc/';c='/sys/class/power_supply/max77705-charger/'
        r=usb_dock_details(Probe({u+'usb_type':'C [PD]',u+'voltage_now':'9000000',u+'current_max':'3000000',c+'input_current_limit':'1650000'}))
        self.assertEqual(r['usbc_report']['usb_type'],'PD');self.assertEqual(r['usbc_report']['advertised_pdo_max_current_uA_not_operating_current'],3000000)
        self.assertEqual(r['charger_report']['configured_input_limit_uA'],1650000);self.assertFalse(r['usbc_report']['actual_negotiated_operating_current_verified'])
    def test_numeric_zero_not_absent(self):
        u='/sys/class/power_supply/max77705-usbc/';r=usb_dock_details(Probe({u+'current_now':'0'}))
        self.assertEqual(r['usbc_report']['reported_current_now_uA_if_exposed'],0)
    def test_bad_values_redacted(self):
        u='/sys/class/power_supply/max77705-usbc/';r=usb_dock_details(Probe({u+'usb_type':'[secret user serial]',u+'voltage_now':'secret'}))
        self.assertEqual(r['usbc_report']['usb_type'],'invalid_report');self.assertEqual(r['usbc_report']['reported_active_pdo_voltage_uV'],'invalid_report')
    def test_speed_histogram(self):
        b='/sys/bus/usb/devices';p=Probe({b+'/1-1/speed':'480',b+'/1-2/speed':'5000',b+'/usb1/speed':'480'}, {b:[b+'/1-1',b+'/1-2',b+'/1-3',b+'/usb1',b+'/1-1:1.0']})
        r=usb_dock_details(p);self.assertEqual(r['non_root_total_including_unknown'],3);self.assertEqual(r['non_root_usb_speed_histogram_Mbps']['unknown_or_other'],1)
        self.assertFalse(any('serial' in x or 'idVendor' in x or 'idProduct' in x for x in p.reads))
    def test_udc_not_actual_link(self):
        b='/sys/class/udc';a=b+'/private-controller';r=usb_dock_details(Probe({a+'/state':'not attached',a+'/current_speed':'UNKNOWN',a+'/maximum_speed':'super-speed-plus'},{b:[a]}))
        self.assertEqual(r['udc_additional'][0]['actual_device_mode_link'],'UNKNOWN');self.assertNotIn('private-controller',str(r))
    def test_typec_partner(self):
        b='/sys/class/typec';a=b+'/port0';r=usb_dock_details(Probe({a+'/orientation':'reverse',a+'/usb_power_delivery_revision':'3.0',a+'-partner/supports_usb_power_delivery':'yes'},{b:[a,a+'-partner']}))
        self.assertEqual(len(r['typec_additional']),1);self.assertEqual(r['typec_additional'][0]['partner_pd_support'],'yes')
    def test_existing_runner_stage(self):
        status,r=usb(Probe());self.assertEqual(status,'NEEDS_MANUAL');self.assertIn('RESULT=PERIPHERAL_ONLY',r['passive']);self.assertIn('additional_standard_telemetry',r);self.assertFalse(r['forced_role'])
if __name__=='__main__':unittest.main()
