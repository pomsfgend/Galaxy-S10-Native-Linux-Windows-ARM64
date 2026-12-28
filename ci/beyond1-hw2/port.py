#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-2.0-only
"""Apply on a fresh DriverLab combined kernel source copy only."""
import hashlib,sys,subprocess
from pathlib import Path
here=Path(__file__).resolve().parent
def need(test,msg):
    if not test:raise ValueError(msg)
def write(path,s):path.write_bytes(s.encode())
def one(s,a,b):
    need(s.count(a)==1,a)
    return s.replace(a,b)
def port(root,patch):
    folder=root/'arch/arm64/boot/dts/exynos'
    main=folder/'exynos9820-beyond1lte.dts'
    media=folder/'exynos9820-beyond1lte-media.dts'
    for p,h in [(main,'1467406e262c63f22a5efe0c775e93b42c7887f012c3370ae6542aebaab074da'),
                (media,'c3aeb43bf8ba88a1ba67affe54bd6d7843231356ec562b9e26de88de0f11dfaf')]:
        need(hashlib.sha256(p.read_bytes()).hexdigest()==h,str(p))
    b=patch.read_bytes()
    need(hashlib.sha1(b'blob '+str(len(b)).encode()+b'\0'+b).hexdigest()=='d0b16d09c8b62f1feae25f567a30d6523e0ab689','public v9 patch')
    target=root/'drivers/iio/common/bcm4773'
    need(not target.exists(),'already integrated')
    for n in ('Kconfig','Makefile'):
        need((target.parent/n).is_file(),n)
    # The 7.3.8 SoC already supplies USI16. Import only the standalone sensor.
    subprocess.run(['git','-c','core.autocrlf=false','apply','--include=drivers/iio/common/bcm4773/*',str(patch.resolve())],cwd=root,check=True)
    for k,j in [('Kconfig','source "drivers/iio/common/bcm4773/Kconfig"'),('Makefile','obj-y += bcm4773/')]:
        path=target.parent/k
        write(path,path.read_text().rstrip()+'\n'+j+'\n')
    s=target/'bcm4773_hub.c'
    v=s.read_text()
    start=v.index('static void bcm4773_request_irqs(')
    end=v.index('\n}',start)+2
    v=v[:start]+r'''static int bcm4773_request_irqs(struct bcm4773_hub *hub)
{
	struct device_node *np = hub->dev->of_node;
	int ret;

	hub->host_irq = of_irq_get_byname(np, "host-req");
	if (hub->host_irq <= 0)
		return hub->host_irq ? hub->host_irq : -ENXIO;
	hub->hub_irq = of_irq_get_byname(np, "shub-int");
	if (hub->hub_irq <= 0)
		return hub->hub_irq ? hub->hub_irq : -ENXIO;
	if (hub->host_irq == hub->hub_irq)
		return -EINVAL;
	ret = request_threaded_irq(hub->host_irq, NULL, bcm4773_irq_handler,
				   IRQF_TRIGGER_HIGH | IRQF_ONESHOT | IRQF_NO_AUTOEN,
				   "bcm4773-host-req", hub);
	if (ret)
		return ret;
	hub->host_irq_requested = true;
	ret = request_threaded_irq(hub->hub_irq, NULL, bcm4773_irq_handler,
				   IRQF_TRIGGER_FALLING | IRQF_ONESHOT | IRQF_NO_AUTOEN,
				   "bcm4773-shub-int", hub);
	if (ret) {
		bcm4773_free_irqs(hub);
		return ret;
	}
	hub->hub_irq_requested = true;
	return 0;
}'''+v[end:]
    v=one(v,'\tbcm4773_request_irqs(hub);','''	ret = bcm4773_request_irqs(hub);
	if (ret) {
		release_firmware(fw);
		return dev_err_probe(hub->dev, ret, "required IRQ pair unavailable\\n");
	}''')
    v=one(v,'\tdev_info(&spi->dev, "bcm4773: sensor hub', '''	enable_irq(hub->hub_irq);
	enable_irq(hub->host_irq);
	dev_info(&spi->dev, "bcm4773: sensor hub''')
    start=v.index('\tif (IS_ERR(hub->vdd)) {')
    end=v.index('\n\t}',start)+3
    v=v[:start]+'''	if (IS_ERR(hub->vdd))
		return dev_err_probe(&spi->dev, PTR_ERR(hub->vdd),
				     "required vdd supply unavailable\\n");'''+v[end:]
    v=one(v,'\thub = devm_kzalloc(&spi->dev, sizeof(*hub), GFP_KERNEL);','''	if (!np || !of_machine_is_compatible("samsung,beyond1lte") ||
	    !of_property_present(np, "vdd-supply") ||
	    !of_property_present(np, "interrupts-extended"))
		return -ENODEV;
	hub = devm_kzalloc(&spi->dev, sizeof(*hub), GFP_KERNEL);''')
    v=one(v,'\tspi->mode = SPI_MODE_3;','''	if (hub->ap_rev != 26 || !spi->max_speed_hz ||
	    spi->max_speed_hz > 25000000)
		return -EINVAL;
	spi->mode = SPI_MODE_3;''')
    v=one(v,'\tif (!spi->max_speed_hz)\n\t\tspi->max_speed_hz = BCM4773_SPI_MAX_SPEED_HZ;\n','')
    v=one(v,'MODULE_LICENSE("GPL");','MODULE_FIRMWARE(BCM4773_FIRMWARE_NAME);\nMODULE_LICENSE("GPL");')
    # No IRQ producer may race the final cancellation.
    start=v.index('static void bcm4773_remove(')
    end=v.index('static int bcm4773_suspend(',start)
    remove=v[start:end].replace('\tbcm4773_free_irqs(hub);\n','')
    remove=one(remove,'\tcancel_work_sync(&hub->irq_work);','\tbcm4773_free_irqs(hub);\n\tcancel_work_sync(&hub->irq_work);')
    v=v[:start]+remove+v[end:]
    write(s,v)
    for path in (main,media):
        new=path.with_name(path.stem+'-sensor.dts')
        write(new,path.read_text().rstrip()+'\n\n'+(here/'rev26.dtsi').read_text())
    print('G973F rev26 native BCM4773: separate sensor profiles only')
if __name__=='__main__':port(Path(sys.argv[1]),Path(sys.argv[2]))
