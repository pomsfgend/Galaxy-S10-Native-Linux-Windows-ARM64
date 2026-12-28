#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-2.0-only
"""Transform public omnipha 0860dabd only, in a disposable build tree."""
from pathlib import Path
import sys, hashlib
root=Path(sys.argv[1])
pins={"arch/arm64/boot/dts/exynos/exynos9820-beyond1lte.dts":"7b2143f447464309d638db8f3a8a430b27b8641a","drivers/gpu/drm/panfrost/panfrost_devfreq.c":"c781f8eaeff695c37e6cbfa9291ce7bcf724c9d7","drivers/gpu/drm/panfrost/panfrost_devfreq.h":"48dbe185f2061f4ac17d12968326c61a851b9217","drivers/usb/typec/max77705-typec.c":"32074c3173a1e908584df898396aea3094412bdb"}
edited={}
def change(p,old,new,count=1):
    if p not in edited:
        raw=(root/p).read_bytes()
        if hashlib.sha1(b'blob '+str(len(raw)).encode()+b'\0'+raw).hexdigest()!=pins[p]:
            raise RuntimeError('source drift: '+p)
        edited[p]=raw.decode()
    if edited[p].count(old)!=count: raise RuntimeError((p,old[:48]))
    edited[p]=edited[p].replace(old,new)
board='arch/arm64/boot/dts/exynos/exynos9820-beyond1lte.dts'
gpu='drivers/gpu/drm/panfrost/panfrost_devfreq.c'
head='drivers/gpu/drm/panfrost/panfrost_devfreq.h'
usb='drivers/usb/typec/max77705-typec.c'
change(board,'&modem {\n\tstatus = "okay";','&modem {\n\tstatus = "disabled";')
change(board,'&gpu {','''&gpu {
	clocks = <&acpm_ipc EXYNOS9820_CLK_ACPM_DVFS_G3D>,
		 <&acpm_ipc EXYNOS9820_CLK_ACPM_DVFS_MIF>;
	clock-names = "core", "mif";''')
change(head,'struct devfreq *devfreq;', '''struct devfreq *devfreq;
	struct clk *s10_mif;
	unsigned long s10_vote;''')
change(gpu,'#include <linux/clk.h>', '#include <linux/clk.h>\n#include <linux/of.h>')
change(gpu,'static int panfrost_devfreq_target(',r'''/* G973F only. Keep the higher bandwidth reservation across a failed
 * transition. The clock framework reports a provider rate, not telemetry.
 * Thresholds match drivers/devfreq/exynos9820-mif.c in this tree.
 */
static unsigned long s10_floor(unsigned long hz)
{
	if (hz >= 650000000UL)
		return 2093000000UL;
	if (hz >= 572000000UL)
		return 1794000000UL;
	if (hz >= 377000000UL)
		return 1352000000UL;
	if (hz >= 325000000UL)
		return 1014000000UL;
	return 676000000UL;
}

static int s10_reserve(struct panfrost_device *pf, unsigned long hz)
{
	struct panfrost_devfreq *df = &pf->pfdevfreq;
	unsigned long floor;
	int ret;

	if (!df->s10_mif)
		return 0;
	if (!hz || hz > 702000000UL)
		return -ERANGE;
	floor = max(s10_floor(hz), df->s10_vote);
	if (df->s10_vote != floor) {
		ret = clk_set_min_rate(df->s10_mif, floor);
		if (ret)
			return ret;
		df->s10_vote = floor;
	}
	return clk_get_rate(df->s10_mif) >= floor ? 0 : -EIO;
}

static int s10_confirm(struct panfrost_device *pf, unsigned long hz)
{
	struct panfrost_devfreq *df = &pf->pfdevfreq;
	unsigned long floor;

	if (!df->s10_mif)
		return 0;
	floor = s10_floor(hz);
	if (clk_get_rate(pf->clock) != hz ||
	    clk_get_rate(df->s10_mif) < floor)
		return -EIO;
	if (df->s10_vote > floor) {
		if (!clk_set_min_rate(df->s10_mif, floor))
			df->s10_vote = floor;
		else
			dev_warn_ratelimited(pf->base.dev, "MIF vote retained\n");
	}
	return clk_get_rate(df->s10_mif) >= floor ? 0 : -EIO;
}

static int panfrost_devfreq_target(''')
change(gpu,'\terr = dev_pm_opp_set_rate(dev, *freq);','''	err = s10_reserve(pfdev, *freq);
	if (err)
		return err;
	err = dev_pm_opp_set_rate(dev, *freq);
	if (!err)
		err = s10_confirm(pfdev, *freq);''')
change(gpu,'\tcur_freq = clk_get_rate(pfdev->clock);','''	if (of_machine_is_compatible("samsung,beyond1lte") &&
	    of_device_is_compatible(dev->of_node, "samsung,exynos9820-mali")) {
		struct clk *mif = devm_clk_get(dev, "mif");

		if (IS_ERR(mif))
			return dev_err_probe(dev, PTR_ERR(mif), "MIF clock required\\n");
		pfdevfreq->s10_mif = mif;
	}
	cur_freq = clk_get_rate(pfdev->clock);
	ret = s10_reserve(pfdev, cur_freq);
	if (ret)
		return ret;''')
change(gpu,'\tpfdevfreq->current_frequency = cur_freq;', '\t/* Publish the initial rate after provider checks below. */')
change(gpu,'\tret = dev_pm_opp_set_opp(dev, opp);\n\tdev_pm_opp_put(opp);','''	ret = s10_reserve(pfdev, cur_freq);
	if (!ret)
		ret = dev_pm_opp_set_opp(dev, opp);
	dev_pm_opp_put(opp);
	if (!ret)
		ret = s10_confirm(pfdev, cur_freq);
	if (!ret)
		pfdevfreq->current_frequency = cur_freq;''')
# Keep a single CCIC owner. No power-role forcing or direct regulator writes.
change(usb,'#include <linux/usb/pd.h>','#include <linux/usb.h>\n#include <linux/usb/pd.h>')
change(usb,'\tstruct delayed_work pd_retry_work;', '''	struct delayed_work pd_retry_work;
	struct delayed_work host_idle;
	unsigned long no_device_since;
	unsigned int idle_seconds;
	bool host_inhibited;
	bool host_routed;
	int host_error;''')
change(usb,'static void max77705_usbc_set_data_role(',r'''/* host_window only controls the USB data path after a valid CC/PD
 * indication. VBUS and sink PDO selection remain with the existing owner.
 * The connector role and the asynchronous DWC3 role are distinct.
 */
static int s10_has_device(struct usb_device *udev, void *unused)
{
	/* Count all non-root devices, including a hub. Conservative on
	 * machines with additional buses: never eject another active disk.
	 */
	return udev->parent != NULL;
}

static int s10_route(struct max77705_usbc *u, enum usb_role role)
{
	int ret = usb_role_switch_set_role(u->role_sw, role);

	u->host_error = ret;
	if (ret)
		dev_warn_ratelimited(u->dev, "DWC3 role request: %d\n", ret);
	return ret;
}

static void s10_host_idle(struct work_struct *work)
{
	struct max77705_usbc *u = container_of(to_delayed_work(work),
						 struct max77705_usbc, host_idle);

	mutex_lock(&u->lock);
	if (!u->idle_seconds || u->suspended)
		goto out;
	if (u->halted || usb_for_each_dev(NULL, s10_has_device)) {
		u->no_device_since = jiffies;
	} else if (time_after_eq(jiffies, u->no_device_since +
				 u->idle_seconds * HZ)) {
		if (u->host_routed && s10_route(u, USB_ROLE_NONE))
			goto again;
		u->host_inhibited = true;
		u->idle_seconds = 0;
		goto out;
	}
again:
	mod_delayed_work(u->wq, &u->host_idle, HZ);
out:
	mutex_unlock(&u->lock);
}

static ssize_t host_window_show(struct device *dev,
				struct device_attribute *attr, char *buf)
{
	struct max77705_usbc *u = dev_get_drvdata(dev);
	ssize_t ret;

	mutex_lock(&u->lock);
	ret = sysfs_emit(buf, "seconds=%u inhibited=%u dfp=%u host=%u error=%d\n",
			 u->idle_seconds, u->host_inhibited, u->host_routed,
			 usb_role_switch_get_role(u->role_sw) == USB_ROLE_HOST,
			 u->host_error);
	mutex_unlock(&u->lock);
	return ret;
}

static ssize_t host_window_store(struct device *dev, struct device_attribute *attr,
				 const char *buf, size_t count)
{
	struct max77705_usbc *u = dev_get_drvdata(dev);
	unsigned int secs;
	int ret;

	ret = kstrtouint(buf, 10, &secs);
	if (ret || (secs && (secs < 30 || secs > 1800)))
		return ret ?: -ERANGE;
	mutex_lock(&u->lock);
	if (u->suspended || u->halted) {
		ret = -EAGAIN;
		goto out;
	}
	/* 0 restores the ordinary automatic policy. */
	if (u->host_routed) {
		ret = s10_route(u, USB_ROLE_HOST);
		if (ret)
			goto out;
	}
	u->host_inhibited = false;
	u->idle_seconds = secs;
	u->no_device_since = jiffies;
	if (secs)
		mod_delayed_work(u->wq, &u->host_idle, HZ);
	else
		cancel_delayed_work(&u->host_idle);
out:
	mutex_unlock(&u->lock);
	return ret ? ret : count;
}
static DEVICE_ATTR_RW(host_window);
static struct attribute *s10_attrs[] = {
	&dev_attr_host_window.attr, NULL,
};
ATTRIBUTE_GROUPS(s10);

static void max77705_usbc_set_data_role(''')
change(usb,r'''	if (max77705_usbc_cmd_byte(u, MAX77705_OP_CTRL1_W, MAX77705_MUIC_COM_USB))
		dev_warn(u->dev, "cannot route D+/D- to USB\n");

	usb_role_switch_set_role(u->role_sw, role == TYPEC_HOST ?
				 USB_ROLE_HOST : USB_ROLE_DEVICE);''',r'''	int ret;

	u->host_routed = false;
	ret = max77705_usbc_cmd_byte(u, MAX77705_OP_CTRL1_W, MAX77705_MUIC_COM_USB);
	if (ret) {
		u->host_error = ret;
		dev_warn(u->dev, "cannot route D+/D- to USB: %d\n", ret);
	} else {
		u->host_routed = role == TYPEC_HOST;
		if (role == TYPEC_DEVICE)
			s10_route(u, USB_ROLE_DEVICE);
		else if (!u->host_inhibited)
			s10_route(u, USB_ROLE_HOST);
	}''')
change(usb,'\tusb_role_switch_set_role(u->role_sw, USB_ROLE_NONE);','''	u->host_routed = false;
	s10_route(u, USB_ROLE_NONE);''')
change(usb,'\tif (IS_ERR(u->role_sw)) {\n\t\tret = dev_err_probe(dev, PTR_ERR(u->role_sw),', '''	if (IS_ERR_OR_NULL(u->role_sw)) {
		ret = dev_err_probe(dev, u->role_sw ? PTR_ERR(u->role_sw) : -ENODEV,''')
change(usb,'\tINIT_WORK(&u->work, max77705_usbc_work);','\tINIT_DELAYED_WORK(&u->host_idle, s10_host_idle);\n\tINIT_WORK(&u->work, max77705_usbc_work);')
change(usb,'\tcancel_work_sync(&u->work);','\tcancel_delayed_work_sync(&u->host_idle);\n\tcancel_work_sync(&u->work);',2)
change(usb,'\tu->suspended = false;', '''	u->suspended = false;
	if (u->idle_seconds) {
		u->no_device_since = jiffies;
		mod_delayed_work(u->wq, &u->host_idle, HZ);
	}''')
change(usb,'\t\t.name = "max77705-usbc",','\t\t.name = "max77705-usbc",\n\t\t.dev_groups = s10_groups,')
for p,content in edited.items():
    (root/p).write_text(content,encoding='utf-8',newline='\n')
    print(hashlib.sha256(content.encode()).hexdigest(),p)
