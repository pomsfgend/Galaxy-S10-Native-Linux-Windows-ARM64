#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-2.0-only
from pathlib import Path
import sys,hashlib
root=Path(sys.argv[1])
board=root/'arch/arm64/boot/dts/exynos/exynos9820-beyond1lte.dts'
decon=root/'drivers/gpu/drm/tiny/exynos9820-decon.c'
b=decon.read_bytes()
assert hashlib.sha1(b'blob '+str(len(b)).encode()+b'\0'+b).hexdigest()=='319b5df27201bda81712a538c8748938790f3701'
assert hashlib.sha256(board.read_bytes()).hexdigest()=='cdca5b2c2ca019a25cda7ff9a6d870219b75fe0f15140daf604a77d773390872'
s=b.decode()
before='\tpriv->boot_fb_addr = boot_fb->base;'
assert s.count(before)==1
s=s.replace(before,r'''	/* G973F command-mode takeover depends on the inherited framebuffer.
	 * Fail before the aperture handoff if either geometry or owner differs.
	 */
	if (of_machine_is_compatible("samsung,beyond1lte") &&
	    (priv->mode.hdisplay != 1440 || priv->mode.vdisplay != 3040 ||
	     boot_fb->size != 1440U * 3040U * 4U ||
	     readl(priv->dma + IDMA_IN_BASE_ADDR_Y) != boot_fb->base))
		return dev_err_probe(dev, -ENODEV, "G973F framebuffer handoff mismatch\n");
''' +before)
before='\t\treturn MODE_ONE_SIZE;\n\treturn MODE_OK;'
assert s.count(before)==1
s=s.replace(before,'''		return MODE_ONE_SIZE;
	/* This takeover driver cannot reprogram the TE/DSI clock. */
	if (of_machine_is_compatible("samsung,beyond1lte") &&
	    !drm_mode_equal(mode, &priv->mode))
		return MODE_BAD;
	return MODE_OK;''')
decon.write_text(s,newline='\n')
display='''
/* One owner for DSIM brightness. Keep simple-framebuffer until takeover. */
&dsim0_aor_backlight {
	status = "disabled";
};

&decon0 {
	memory-region = <&framebuffer_region>;
	width-mm = <66>;
	height-mm = <140>;
	status = "okay";
};
'''
media='''
&mif_devfreq {
	status = "okay";
};

&mfc {
	status = "okay";
};

&smfc {
	status = "okay";
};
'''
dts=board.read_text()
board.write_text(dts+display,newline='\n')
board.with_name('exynos9820-beyond1lte-media.dts').write_text(dts+display+media,newline='\n')
