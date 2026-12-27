#!/usr/bin/env python3
"""Local synthetic Linux functions; no input injection outside own Qt objects."""
import argparse, datetime, hashlib, json, os, re, shutil, subprocess, sys, tempfile, time
from pathlib import Path

MANUAL = ["physical swipe/select/double tap and OSK in real apps", "visible screen/rotation/resolution/logo", "audible sound and clarity", "physical dock/HDMI/charging", "hardware MFC/GPU ownership and HDR display"]
def sha(p): return hashlib.sha256(p.read_bytes()).hexdigest()
def outcome(status, **kw): return {"status": status, **kw}
def atom(path, obj):
    tmp=path.with_suffix(".tmp")
    with tmp.open("x", encoding="utf-8") as f: json.dump(obj,f,ensure_ascii=False,indent=2); f.flush(); os.fsync(f.fileno())
    tmp.replace(path)
def file_roundtrip(work):
    a=work/"original"; b=work/"copy"; c=work/"renamed"
    data=bytes(range(256))*4096
    with a.open("xb") as f: f.write(data); f.flush(); os.fsync(f.fileno())
    shutil.copyfile(a,b); b.rename(c)
    result=(a.read_bytes()==c.read_bytes()==data)
    a.unlink(); c.unlink()
    return outcome("PASS" if result else "FAIL", bytes=len(data), copy_rename_readback=result, scope="synthetic file in local private temporary directory; not Dolphin UI")
def command(argv, limit, work, env=None):
    if not shutil.which(argv[0]): return outcome("SKIP",reason="missing command"), ""
    try:
        # All called tools are bounded; no untrusted shell argument or network input.
        p=subprocess.run(argv,cwd=work,timeout=limit,stdout=subprocess.PIPE,stderr=subprocess.DEVNULL,
          text=True,encoding="utf-8",errors="replace",env={**os.environ,"LC_ALL":"C",**(env or {})})
        return outcome("PASS" if p.returncode==0 else "FAIL",exit_code=p.returncode),p.stdout
    except subprocess.TimeoutExpired: return outcome("FAIL",reason="timeout"),""
    except OSError: return outcome("SKIP",reason="could not execute"),""
def media(work):
    if not shutil.which("ffmpeg"): return outcome("SKIP",reason="missing ffmpeg")
    # Raw generated RGB frame sequence and uncompressed AVI; no copyrighted media or audio.
    src=work/"synthetic.rgb"; avi=work/"synthetic.avi"; out=work/"decoded.rgb"
    data=bytes((x+y+n)%256 for n in range(10) for y in range(48) for x in range(64*3))
    src.write_bytes(data)
    common=["ffmpeg","-nostdin","-hide_banner","-loglevel","error","-threads","1"]
    a,_=command(common+["-f","rawvideo","-pix_fmt","rgb24","-s","64x48","-r","10","-i",str(src),
      "-an","-c:v","rawvideo","-pix_fmt","bgr24","-frames:v","10",str(avi)],8,work)
    if a["status"]!="PASS": return outcome(a["status"],step="encode",detail=a)
    b,_=command(common+["-hwaccel","none","-i",str(avi),"-an","-f","rawvideo","-pix_fmt","rgb24","-frames:v","10",str(out)],8,work)
    if b["status"]!="PASS": return outcome(b["status"],step="decode",detail=b)
    match=out.is_file() and out.read_bytes()==data
    return outcome("PASS" if match else "FAIL",frames=10,dimensions=[64,48],exact_pixel_roundtrip=match,
      scope="ffmpeg software rawvideo path only; not H264/MFC/HDR/display")
def h264(work):
    if not shutil.which("ffmpeg"): return outcome("SKIP",reason="missing ffmpeg")
    common=["ffmpeg","-nostdin","-hide_banner","-loglevel","error"]
    a,x=command(common+["-encoders"],4,work)
    b,y=command(common+["-decoders"],4,work)
    if a["status"]!="PASS" or b["status"]!="PASS": return outcome("SKIP",reason="codec enumeration unavailable")
    if not re.search(r"\blibx264\b",x) or not re.search(r"\bh264\b",y):
        return outcome("SKIP",reason="software H264 encoder or decoder unavailable")
    src=work/"h264-source.yuv"; clip=work/"synthetic.h264"; dst=work/"h264-decoded.yuv"
    width,height,frames=160,96,12
    source=b"".join(bytes((24+((x//12+y//8+n)%8)*26) for y in range(height) for x in range(width))+
                     bytes([128])*(width*height//2) for n in range(frames))
    src.write_bytes(source)
    e,_=command(common+["-f","rawvideo","-pix_fmt","yuv420p","-s","160x96","-r","12","-i",str(src),
        "-an","-c:v","libx264","-threads","1","-preset","ultrafast","-crf","18","-frames:v","12","-f","h264",str(clip)],8,work)
    if e["status"]!="PASS":return outcome(e["status"],step="encode",detail=e)
    d,_=command(common+["-hwaccel","none","-c:v","h264","-threads","1","-i",str(clip),"-an","-pix_fmt","yuv420p",
        "-threads","1","-f","rawvideo","-frames:v","12",str(dst)],8,work)
    if d["status"]!="PASS":return outcome(d["status"],step="decode",detail=d)
    decoded=dst.read_bytes() if dst.is_file() else b""
    length_ok=len(decoded)==len(source)
    mae=round(sum(abs(a-b) for a,b in zip(decoded,source))/len(source),3) if length_ok else None
    return outcome("PASS" if length_ok and mae<=8 else "FAIL",frames=frames,dimensions=[width,height],
        decoded_size=len(decoded),mean_absolute_pixel_error=mae,scope="native software H264 codec, no MFC/hardware decoder or HDR claim")
def qt(work):
    script=Path(__file__).with_name("qt_own_widget.py").resolve()
    st,output=command([sys.executable,str(script)],7,work,{"QT_QPA_PLATFORM":"offscreen"})
    if st["status"]!="PASS": return st
    try:
        q=json.loads(output.strip())
        if q["status"] not in ("PASS","FAIL","SKIP"): raise ValueError()
        return q
    except (ValueError, KeyError, TypeError): return outcome("FAIL",reason="invalid widget result")
def graphics(work):
    # Explicit optional, not part of unattended baseline. Ordinary unprivileged Wayland benchmark.
    exe=shutil.which("glmark2-es2-wayland")
    if not exe: return outcome("SKIP",reason="missing native Wayland benchmark")
    if not os.environ.get("WAYLAND_DISPLAY"):return outcome("SKIP",reason="no authorized normal Wayland session")
    st,x=command([exe,"--size","320x240","--off-screen","--benchmark","build:duration=2.0"],12,work)
    score=re.search(r"glmark2 Score:\s*(\d+)",x)
    fps=re.search(r"FPS:\s*(\d+)",x)
    if st["status"]=="PASS" and not score: st=outcome("FAIL",reason="no completed score")
    return {**st,"score":int(score.group(1)) if score else None,"fps":int(fps.group(1)) if fps else None,
      "scope":"short offscreen EGL/GLES workload; no display, GPU ownership or maximum clock claim"}
def admitted():
    if sys.platform!="linux" or os.geteuid()==0:return False
    try:
        comp=Path("/sys/firmware/devicetree/base/compatible").read_bytes()
        return b"beyond1lte" in comp and b"exynos9820" in comp
    except OSError:return False
def main(argv=None):
    p=argparse.ArgumentParser(); p.add_argument("--graphics",action="store_true"); opt=p.parse_args(argv)
    if not admitted(): print("Target or ordinary user session not confirmed."); return 2
    base=Path.home()/".s10-diagnostics"/"reports"
    if not base.is_dir() or base.is_symlink() or base.parent.is_symlink():return 2
    os.umask(0o077)
    report=Path(tempfile.mkdtemp(prefix="functional-",dir=base))
    state={"started_utc":datetime.datetime.now(datetime.timezone.utc).isoformat(),"complete":False,"tests":{},"manual":MANUAL}
    atom(report/"report.json",state)
    try:
        with tempfile.TemporaryDirectory(prefix="synthetic-",dir=report) as d:
            work=Path(d)
            for name,fn in [("local_files",file_roundtrip),("software_media",media),("h264_software",h264),("qt_own_widget",qt)] + ([("graphics",graphics)] if opt.graphics else []):
                t=time.monotonic()
                try:r=fn(work)
                except (OSError,ValueError):r=outcome("FAIL",reason="local operation failed")
                state["tests"][name]={**r,"duration_s":round(time.monotonic()-t,3)}
                atom(report/"report.json",state)
        state["complete"]=True
        atom(report/"report.json",state)
    finally: print(report/"report.json")
    return 0 if all(r["status"]!="FAIL" for r in state["tests"].values()) else 1
if __name__=="__main__":sys.exit(main())
