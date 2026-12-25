#!/usr/bin/env python3
# Convert exact approved silent MP4 to bounded palette RLE, with no firmware/device operations.
import argparse, hashlib, json, pathlib, struct, subprocess
from PIL import Image
P=argparse.ArgumentParser(); P.add_argument('video',type=pathlib.Path); P.add_argument('output',type=pathlib.Path); P.add_argument('--width',type=int,choices=(180,360),default=180); P.add_argument('--colors',type=int,choices=(16,32,64,128),default=64); a=P.parse_args(); w=a.width; h=w*19//9
raw=subprocess.check_output(['ffmpeg','-v','error','-i',str(a.video),'-vf',f'fps=2,scale={w}:{h}:flags=lanczos','-f','rawvideo','-pix_fmt','rgb24','-']); n=w*h*3; assert len(raw)%n==0
frames=[]
for i in range(0,len(raw),n):
 im=Image.frombytes('RGB',(w,h),raw[i:i+n]).quantize(colors=a.colors,dither=Image.Dither.NONE)
 px=im.tobytes(); palette=bytes(im.getpalette()[:a.colors*3]); assert len(palette)==a.colors*3
 r=bytearray(); j=0
 while j<len(px):
  q=j+1
  while q<len(px) and q-j<255 and px[q]==px[j]: q+=1
  r.extend((q-j,px[j]));j=q
 frames.append(palette+bytes(r))
assert 1<=len(frames)<=10
header=struct.pack('<8sHHHHI',b'GSPLSH01',w,h,len(frames),a.colors,len(frames)*500)
off=len(header)+len(frames)*12; index=b''
for i,f in enumerate(frames): index+=struct.pack('<III',off,len(f),i*500);off+=len(f)
b=header+index+b''.join(frames); assert len(b)<=262144
assert not a.output.exists(), 'refusing overwrite'; a.output.write_bytes(b)
print(json.dumps(dict(width=w,height=h,colors=a.colors,frames=len(frames),duration_ms=len(frames)*500,bytes=len(b),sha256=hashlib.sha256(b).hexdigest(),approved_video_sha256=hashlib.sha256(a.video.read_bytes()).hexdigest()),indent=2))
