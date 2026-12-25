#!/usr/bin/env python3
"""Classify only source-defined, resolved stock DHD log records supplied by the owner.
No device access, MAC/EFS/OTP reads, probing, firmware selection or installation.
Does not echo raw input or paths. Exact CID is stronger than path-only evidence.
"""
import argparse,json,re,pathlib,sys
CID={
 'murata_mur_1rh_es43':'nvram.txt_1rh_es43_b1',
 'semco_sem_e43_cs51':'nvram.txt_CS01_semco_b1',
 'semco_sem_e43_cs53':'nvram.txt_CS01_semco_b1',
}
FILES=set(CID.values())
CID_RE=re.compile(r'\bdhd_check_module_cid\s*:\s*CIS MATCH FOUND\s*:\s*([A-Za-z0-9_]+)\s*$')
CHECK_RE=re.compile(r'\bdhd_check_module\s*:\s*This module is\s+([A-Za-z0-9_]+)\s*$')
PATH_RE=re.compile(r'\bdhd_bus_download_firmware\s*:\s*firmware path=[^,\r\n]+,\s*nvram path=(?:/[^\s]+/)?(nvram\.txt_[A-Za-z0-9_]+)\s*$')
def classify(lines):
 cids=set();paths=set();unknown=False
 for line in lines:
  m=CID_RE.search(line) or CHECK_RE.search(line)
  if m:
   v=m.group(1)
   if v in CID:cids.add(v)
   else:unknown=True
  m=PATH_RE.search(line)
  if m:
   v=m.group(1)
   if v in FILES:paths.add(v)
   else:unknown=True
 variants={CID[x] for x in cids}
 if unknown or len(variants)>1 or len(paths)>1 or variants and paths and variants!=paths:
  return {'status':'CONFLICT_OR_UNKNOWN','candidate':None,'moduleIdentityProven':False,'installationAuthorized':False}
 if len(variants)==1:
  return {'status':'STOCK_RESOLVED_CID_MATCH','candidate':next(iter(variants)),'cids':sorted(cids),'pathCorroborated':bool(paths),'moduleIdentityProven':False,'reason':'exact stock log evidence, independent provenance/handset match needed','installationAuthorized':False}
 if len(paths)==1:
  return {'status':'STOCK_PATH_ONLY_NOT_MODULE_ID','candidate':next(iter(paths)),'moduleIdentityProven':False,'reason':'selected path can be manually overridden; require resolved CID or exact module marking','installationAuthorized':False}
 return {'status':'NO_EXACT_STOCK_EVIDENCE','candidate':None,'moduleIdentityProven':False,'installationAuthorized':False}
if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('input',nargs='?',help='owner-supplied stock DHD log file; default stdin');a=p.parse_args()
 if a.input:
  src=pathlib.Path(a.input);assert src.is_file() and not src.is_symlink() and src.stat().st_size<=32*1024*1024
  with src.open(encoding='utf-8',errors='replace') as f:r=classify(f)
 else:r=classify(sys.stdin)
 print(json.dumps(r,sort_keys=True))
