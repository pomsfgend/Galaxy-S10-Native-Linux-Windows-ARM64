import argparse, hashlib, json, pathlib, struct, zlib
TAGS={200:'exact GPT / #37 / #41',201:'BCD / BootMgr hashes',202:'Windows ACPI / GIC owner',203:'ordinary BDS boot option',204:'final exact recheck',205:'ordinary BootManager returned'}
def decode(p):
 if len(p)<48 or p[:8]!=b'G973FLOG':raise ValueError('bad header/magic')
 version,hs,rs,cap=struct.unpack_from('<HHHH',p,8)
 count,first,nxt,lost=struct.unpack_from('<IIII',p,16)
 token,crc_records,crc_header=struct.unpack_from('<QII',p,32)
 if (version,hs,rs,cap)!=(1,48,40,512) or not token or not 1<=count<=cap or not first or nxt-first!=count or lost!=first-1 or len(p)!=hs+rs*count:raise ValueError('bad header fields')
 if zlib.crc32(p[:44])!=crc_header or zlib.crc32(p[48:])!=crc_records:raise ValueError('header/records CRC mismatch')
 records=[]
 for i in range(count):
  off=hs+i*rs;seq,tag,phase,flags,tick,status,a,b,crc,commit=struct.unpack_from('<IHBBQQIIII',p,off)
  if seq!=first+i or not 1<=tag<=255 or commit!=0xc0dec0de or zlib.crc32(p[off:off+32])!=crc:raise ValueError(f'bad record {i}')
  if tag not in TAGS or phase!=(2 if tag==205 else 1):raise ValueError(f'not an R120 selected-Windows tag or phase: {tag}/{phase}')
  records.append(dict(seq=seq,tag=tag,step=TAGS[tag],phase=phase,tick=tick,status=f'0x{status:016X}',arg0=a,arg1=b))
 # prehandoff or failure logs contain ordered prefix 200..204; return has only tag205.
 t=[r['tag'] for r in records]
 if t!=[205] and t!=list(range(200,200+len(t))):raise ValueError('unexpected R120 record order')
 return dict(scope='R120 selected-Windows diagnostic; no OS runtime claim',sha256=hashlib.sha256(p).hexdigest(),token=f'{token:016X}',records=records,crc_verified=True)
if __name__=='__main__':
 arg=argparse.ArgumentParser();arg.add_argument('trace',type=pathlib.Path);a=arg.parse_args();print(json.dumps(decode(a.trace.read_bytes()),indent=2))
