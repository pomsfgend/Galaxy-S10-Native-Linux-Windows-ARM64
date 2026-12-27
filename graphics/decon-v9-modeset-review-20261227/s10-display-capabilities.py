"""Offline capability check for exact beyond1lte stock modes; never changes display."""
import argparse, json, subprocess
MODES = {(1440,3040):(720,40), (1080,2280):(540,40)}
STOCK_GPU = {156:676,200:676,260:676,325:1014,377:1352,433:1352,572:1794,650:2093,702:2093}
def available(config, drm_modes):
    outputs = [o for o in config.get("outputs",[]) if o.get("name")=="DSI-1" and o.get("connected") is True]
    if len(outputs)!=1: raise ValueError("unique connected DSI-1 required")
    o=outputs[0]
    if o.get("enabled") is False: raise ValueError("display disabled")
    result={}
    for m in o.get("modes",[]):
        s=m.get("size",{})
        wh=s.get("width"),s.get("height")
        if wh not in MODES or wh not in drm_modes or abs(m.get("refreshRate",0)-60)>0.05: continue
        if wh in result: raise ValueError("ambiguous mode")
        if not isinstance(m.get("id"),str) or not m["id"]: raise ValueError("invalid mode ID")
        result[wh] = {"id":m["id"], "current":m["id"]==o.get("currentModeId")}
    return result
def validate_mode(wh):
    sw,sh=MODES[wh]
    return wh[0]==2*sw and wh[1]%sh==0
def gpu_candidate(mhz, *, mif_provider=False, lifecycle=False, cooling=False):
    if mhz not in STOCK_GPU: return False
    return mhz<=433 or all((mif_provider,lifecycle,cooling))
def main():
    from pathlib import Path
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument("--json",type=Path,help="saved KScreen JSON fixture")
    p.add_argument("--drm",type=Path,help="saved DRM modes list")
    a=p.parse_args()
    cfg=json.loads(a.json.read_text() if a.json else subprocess.check_output(["kscreen-doctor","-j"],text=True))
    files=list(Path("/sys/class/drm").glob("card*-DSI-1/modes")) if a.drm is None else [a.drm]
    if len(files)!=1: raise SystemExit("Expected exactly one DSI-1 DRM mode list")
    modes={tuple(map(int,s.split("x"))) for s in files[0].read_text().splitlines() if s.count("x")==1}
    print(json.dumps({f"{w}x{h}@60":v for (w,h),v in available(cfg,modes).items()},indent=2))
if __name__=="__main__": main()
