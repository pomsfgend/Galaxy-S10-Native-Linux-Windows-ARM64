# SPDX-License-Identifier: MIT
"""Pure boot-options transformation, no writes or hardware commands."""
import sys
OLD="snd_soc_s10_abox.vol_factor=4194304"
NEW="snd_soc_s10_abox.vol_factor=8388608"
KEY="snd_soc_s10_abox.vol_factor="
def transform(options,rollback=False):
    a,b=(NEW,OLD) if rollback else (OLD,NEW)
    tokens=options.split()
    if any(t.startswith(KEY) and t!=a for t in tokens) or tokens.count(a)!=1:
        raise ValueError("expected exactly one matching source audio parameter")
    # Keep untouched options and original spacing, no replacement of substring.
    import re
    return re.sub(r"(?<!\S)"+re.escape(a)+r"(?!\S)",b,options,count=1)
def test():
    opts="quiet  splash "+OLD+" test-other=1"
    result=transform(opts)
    assert result=="quiet  splash "+NEW+" test-other=1"
    assert transform(result,True)==opts
    for invalid in ("quiet",OLD+" "+OLD,OLD+" "+NEW,NEW,KEY+"1","x"+OLD):
        try: transform(invalid)
        except ValueError: pass
        else: raise AssertionError(invalid)
    print("8/8 PASS; pure transformation, no writes")
if __name__=="__main__":
    if len(sys.argv)==2 and sys.argv[1]=="--test": test()
    elif len(sys.argv)==2 and sys.argv[1] in ("--unity","--rollback"):
        try: print(transform(sys.stdin.read(),sys.argv[1]=="--rollback"),end="")
        except ValueError as e: print(e,file=sys.stderr);raise SystemExit(2)
    else: raise SystemExit("use --test, --unity or --rollback; input options on stdin")
