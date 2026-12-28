#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-2.0-only
"""After prepare.py. Qualify the existing MAX77705 sink using charger readback."""
from pathlib import Path
import sys, hashlib
p=Path(sys.argv[1])/'drivers/usb/typec/max77705-typec.c'
if hashlib.sha256(p.read_bytes()).hexdigest()!='eac748ffaecdfc525056c3dffedee2f0b953cc7d785c07b13550471bb32c0f6b':
    raise ValueError('only the prepared G973F typec driver')
s=p.read_text()
def swap(a,b):
    global s
    if s.count(a)!=1:raise ValueError(a)
    s=s.replace(a,b)
swap('\tbool pd_contract;', '\tbool pd_contract;\n\tbool sink_limit_ok;\n\tint sink_readback_ua;')
swap('\t       pdo_fixed_voltage(pdo) <= MAX77705_PD_MAX_MV;', '''	       pdo_fixed_voltage(pdo) <= MAX77705_PD_MAX_MV &&
	       pdo_max_current(pdo) > 0;''')
swap('\tif (!u->chg_psy)\n\t\treturn -ENODEV;\n\n\tfor (i = 0;', '''	u->sink_limit_ok = false;
	u->sink_readback_ua = 0;
	if (!u->chg_psy)
		return -ENODEV;
	if (ua <= 0 || ua > MAX77705_PD_MAX_MA * 1000)
		return -ERANGE;

	for (i = 0;''')
swap('\t\tif (now <= ua)\n\t\t\treturn 0;', '''		if (now <= 0)
			return -ERANGE;
		u->sink_readback_ua = now;
		if (now <= ua) {
			u->sink_limit_ok = true;
			return 0;
		}
		if (now - ua >= val.intval)
			return -ERANGE;''')
swap('\tu->pd_contract = false;', '''	u->sink_limit_ok = false;
	u->sink_readback_ua = 0;
	u->pd_contract = false;''')
swap('\tif (!u->pd_contract || !u->sel_pos || !u->chg_psy)', '''	if (!u->pd_contract || !u->sel_pos || !u->chg_psy ||
	    !u->sink_limit_ok || u->sel_pos > u->nr_src_pdos ||
	    !max77705_pdo_acceptable(u->src_pdos[u->sel_pos - 1]))''')
swap('\tret = max77705_usbc_read_srccaps(u);', '''	u->sink_limit_ok = false;
	u->sink_readback_ua = 0;
	ret = max77705_usbc_read_srccaps(u);''')
swap('\tif (pdo_type(pdo) == PDO_TYPE_FIXED) {\n\t\tu->voltage_uv', '''	if (max77705_pdo_acceptable(pdo)) {
		u->voltage_uv''')
swap('''		if (u->chg_psy)
			max77705_usbc_set_ilim(u, max77705_pdo_ilim_ua(pdo));''',r'''		ret = max77705_usbc_set_ilim(u, max77705_pdo_ilim_ua(pdo));
		if (ret) {
			dev_warn_ratelimited(u->dev, "PD input limit unconfirmed: %d\n", ret);
			u->req_pos = 0;
			cancel_delayed_work(&u->pd_retry_work);
			power_supply_changed(u->psy);
			return;
		}''')
swap('contract on non-fixed PDO', 'contract outside fixed sink policy, PDO')
swap('\t\t\tmax77705_usbc_set_ilim(u, MAX77705_ILIM_SAFE_UA);\n\t}\n\n\tif (u->req_pos', '''			max77705_usbc_set_ilim(u, MAX77705_ILIM_SAFE_UA);
		u->sink_limit_ok = false;
		u->req_pos = 0;
		cancel_delayed_work(&u->pd_retry_work);
		power_supply_changed(u->psy);
		return;
	}

	if (u->req_pos''')
swap(r'host=%u error=%d\n',r'host=%u error=%d pd=%u limit_ok=%u ilim_ua=%d\n')
swap('\t\t\t u->host_error);','''			 u->host_error, u->pd_contract,
			 u->pd_contract && u->sink_limit_ok,
			 u->pd_contract ? u->sink_readback_ua : 0);''')
p.write_text(s,newline='\n')
print(hashlib.sha256(p.read_bytes()).hexdigest(),p.name)
