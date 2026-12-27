# SPDX-License-Identifier: GPL-2.0-only
from pathlib import Path
import difflib,sys
base=Path(sys.argv[1]);dst=Path(sys.argv[2])
old=base.read_text()
a="""\tcase MIPI_DSI_DCS_SHORT_WRITE:
\tcase MIPI_DSI_COMPRESSION_MODE:
\t\tif (len != 1)
\t\t\treturn -EINVAL;
\t\tis_long = false;
\t\tbreak;"""
b="""\tcase MIPI_DSI_DCS_SHORT_WRITE:
\t\tif (len != 1)
\t\t\treturn -EINVAL;
\t\tis_long = false;
\t\tbreak;
\tcase MIPI_DSI_DCS_SHORT_WRITE_PARAM:
\t\tif (len != 2)
\t\t\treturn -EINVAL;
\t\tis_long = false;
\t\tbreak;
\tcase MIPI_DSI_COMPRESSION_MODE:
\t\t/* OEM sends one DSC/PRA byte, standard Linux sends two. */
\t\tif ((len != 1 && len != 2) || buf[0] > 1 ||
\t\t    (len == 2 && buf[1]))
\t\t\treturn -EINVAL;
\t\tis_long = false;
\t\tbreak;"""
assert old.count(a)==1
new=old.replace(a,b)
a="\t\thdr = type | buf[0] << 8;"
b="\t\thdr = type | (u32)buf[0] << 8;\n\t\tif (len == 2)\n\t\t\thdr |= (u32)buf[1] << 16;"
assert new.count(a)==1
new=new.replace(a,b)
(dst/"exynos9820-decon.c").write_text(new)
(dst/"0003-decon-mipi-standard-compression-review.patch").write_text("".join(difflib.unified_diff(old.splitlines(True),new.splitlines(True),fromfile="a/exynos9820-decon.c",tofile="b/exynos9820-decon.c")))
