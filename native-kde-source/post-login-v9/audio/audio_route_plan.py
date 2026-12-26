#!/usr/bin/env python3
"""Read-only, offline plan for verified S10 virtual speaker gain. Never executes pactl."""
from __future__ import annotations
import argparse, json, math, re, shlex
from pathlib import Path

class Unqualified(ValueError):
    pass

def sid(v):
    if isinstance(v,bool) or v is None:
        raise Unqualified("missing object identity")
    return str(v)

def one(rows, predicate, label):
    hits=[r for r in rows if predicate(r)]
    if len(hits)!=1:
        raise Unqualified(f"{label}: expected exactly one, found {len(hits)}")
    return hits[0]

def db_max(node):
    if node.get("mute") is not False:
        raise Unqualified("mute state unknown or muted")
    vol=node.get("volume")
    if not isinstance(vol,dict) or not vol:
        raise Unqualified("missing volume")
    dbs=[]; percents=[]
    for channel,v in vol.items():
        d=re.fullmatch(r"([+-]?\d+(?:\.\d+)?)\s*dB",str(v.get("db","")).strip())
        p=re.fullmatch(r"(\d+)%",str(v.get("value_percent","")))
        if not (d and p):
            raise Unqualified("unknown dB/percentage")
        db=float(d.group(1)); pct=int(p.group(1))
        if not math.isfinite(db) or not (1<=pct<=150):
            raise Unqualified("invalid/excessive percent")
        dbs.append(db); percents.append(pct)
    # A single scalar must not erase a channel balance.
    if max(dbs)-min(dbs)>0.05 or min(percents)!=max(percents):
        raise Unqualified("unequal channel volumes; preserve balance")
    # Standard Pulse percentage is cubic software amplitude. Verify reported dB.
    if abs(max(dbs)-60*math.log10(max(percents)/100))>0.4:
        raise Unqualified("reported volume is not ordinary cubic dB scale")
    return max(dbs),max(percents)

def make_plan(sinks,inputs,modules,virtual_name,physical_name,cap_db=6.0):
    if not 0<=cap_db<=6.0:
        raise Unqualified("cap may not exceed 6dB")
    v=one(sinks,lambda s:s.get("name")==virtual_name,"virtual sink")
    h=one(sinks,lambda s:s.get("name")==physical_name,"physical sink")
    if sid(v["index"])==sid(h["index"]) or not physical_name.startswith("alsa_output."):
        raise Unqualified("not a distinct ALSA sink")
    owner=sid(v.get("owner_module"))
    mod=one(modules,lambda m:sid(m.get("index"))==owner,"virtual owner module")
    if mod.get("name")!="module-remap-sink":
        raise Unqualified("unsupported virtual sink or shared-volume topology")
    args={}
    for token in shlex.split(mod.get("argument","")):
        k,sep,val=token.partition("=")
        if sep:
            if k in args:raise Unqualified("duplicate module argument")
            args[k]=val
    if args.get("sink_name")!=virtual_name or args.get("master")!=physical_name:
        raise Unqualified("module parameters do not identify exact sink pair")
    bridge=one(inputs,lambda i:sid(i.get("owner_module","-1") or "-1")==owner
                and sid(i.get("sink"))==sid(h["index"]),"virtual playback bridge")
    if bridge.get("corked") not in (True,False):
        raise Unqualified("bridge cork state unavailable")
    # Treat a direct extra playback stream as an uncertain mix, not a single chain.
    if any(sid(i.get("sink"))==sid(h["index"]) and sid(i.get("index"))!=sid(bridge["index"])
           and i.get("corked") is not True for i in inputs):
        raise Unqualified("another active stream on physical sink")
    upfront=[i for i in inputs if sid(i.get("sink"))==sid(v["index"]) and i.get("corked") is not True]
    if len(upfront)>1:
        raise Unqualified("multiple active virtual input streams")
    vd,vp=db_max(v); hd,hp=db_max(h); bd,bp=db_max(bridge)
    # With no app, the plan is only for the upcoming controlled unity input.
    sd=db_max(upfront[0])[0] if upfront else 0.0
    existing=vd+hd+bd+sd
    max_v_db=cap_db-hd-bd-sd
    # Round down on the standard cubic scale. Never increase current virtual gain.
    planned=min(vp,130,math.floor(100*10**(max_v_db/60)+1e-8))
    if planned<1:
        raise Unqualified("background gain too high to qualify")
    return {"schema":1,"status":"software-virtual-only-plan-not-applied",
            "virtual_sink":virtual_name,"physical_sink":physical_name,
            "current":{"virtual_pct":vp,"virtual_db":vd,"physical_pct":hp,"physical_db":hd,
                       "bridge_pct":bp,"bridge_db":bd,"input_db":sd,"estimated_sum_db":round(existing,2)},
            "recommendation":{"virtual_pct":planned,"estimated_sum_db":round(hd+bd+sd+60*math.log10(planned/100),2),
                              "argv":["pactl","set-sink-volume",virtual_name,f"{planned}%"] if planned<vp else None},
            "rollback_argv":["pactl","set-sink-volume",virtual_name,f"{vp}%"],
            "scope":"No ALSA/physical mixer changes. No command executed. Explicitly verified remap topology only.",
            "limitations":"Nominal dB estimate, not protection or clipping proof. Retest only one spoken input at unity. Other streams, mixers, DSP and later state restoration not qualified."}

def main():
    parser=argparse.ArgumentParser(description=__doc__)
    for n in ("sinks","sink_inputs","modules"):
        parser.add_argument(n,type=Path)
    parser.add_argument("--virtual",required=True)
    parser.add_argument("--physical",required=True)
    a=parser.parse_args()
    try:
        r=make_plan(*(json.loads(p.read_text()) for p in (a.sinks,a.sink_inputs,a.modules)),a.virtual,a.physical)
    except (Unqualified,ValueError,TypeError,KeyError,OSError) as exc:
        print(json.dumps({"status":"unqualified-no-changes","reason":str(exc)}))
        return 2
    print(json.dumps(r,indent=2))
    return 0
if __name__=="__main__":
    raise SystemExit(main())
