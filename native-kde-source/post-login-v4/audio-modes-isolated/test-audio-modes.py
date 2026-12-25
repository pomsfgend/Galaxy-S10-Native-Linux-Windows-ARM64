#!/usr/bin/env python3
"""Offline verification of actual shipped filter-chain form and audio matrix only."""
import pathlib,json,hashlib,math
p=pathlib.Path(__file__).parent
x=json.loads((p/"s10-audio-modes.conf").read_text())
mods=x["context.modules"];assert len(mods)==2
physical="alsa_output.platform-soc_0_abox-speaker-card.stereo-fallback"
for m in mods:
 assert m["name"]=="libpipewire-module-filter-chain" and m["flags"]==["nofail"]
 a=m["args"];assert a["capture.props"]["audio.position"]==["FL","FR"]
 assert a["capture.props"]["priority.session"]==1
 pp=a["playback.props"];assert pp["target.object"]==physical and pp["node.dont-fallback"] and pp["node.dont-move"] and pp["stream.dont-remix"] and pp["node.passive"]
 assert all(0<=g<=1 for node in a["filter.graph"]["nodes"] for g in node["control"].values())
mono=mods[0]["args"];stereo=mods[1]["args"]
assert mono["playback.props"]["audio.position"]==["FR"] and mono["filter.graph"]["inputs"]==["mono:In 1","mono:In 2"] and mono["filter.graph"]["outputs"]==["mono:Out"]
assert list(mono["filter.graph"]["nodes"][0]["control"].values())==[.5,.5]
assert stereo["playback.props"]["audio.position"]==["FL","FR"]
assert stereo["filter.graph"]["inputs"]==["receiver:In 1","bottom:In 1"] and stereo["filter.graph"]["outputs"]==["receiver:Out","bottom:Out"]
k=stereo["filter.graph"]["nodes"][1]["control"]["Gain 1"];assert abs(20*math.log10(k)+14)<1e-8
assert stereo["filter.graph"]["nodes"][0]["control"]["Gain 1"]==1
for l in (-1,-.5,0,.5,1):
 for r in (-1,-.5,0,.5,1):
  mono_out=(0,.5*l+.5*r);stereo_out=(l,k*r)
  assert all(abs(n)<=1 for n in mono_out+stereo_out)
  assert mono_out[0]==0 and stereo_out[0]==l and abs(stereo_out[1])<=abs(r)
print("PASS 25 normalized sample pairs, mono FR only, stereo attenuation-only, exact target/no fallback. JSON parse and shipped filter-chain form verified; no runtime PipeWire graph test.")
