import pathlib,tempfile,os,subprocess
script=pathlib.Path(__file__).parent/"test-v2.sh"
with tempfile.TemporaryDirectory(prefix="g973f-report-mock-") as t:
 h=pathlib.Path(t); b=h/"bin"; b.mkdir()
 for p,body in ((b/"pacman","#!/bin/sh\necho 'mock: package missing' >&2\nexit 1\n"),(h/"audio-graphics-audit.sh","#!/bin/sh\necho AUDIO_MOCK_PASS\n"),(h/"g973f-report.sh","#!/bin/sh\necho GENERAL_MOCK_PASS > \"$HOME/g973f-report.txt\"\n")):
  p.write_text(body);p.chmod(0o755)
 for name in ("audio-graphics-audit.txt","g973f-report.txt"): (h/name).write_text("OLD_PROOF")
 e=dict(os.environ,HOME=t,PATH=str(b)+":"+os.environ["PATH"])
 r=subprocess.run(["bash",str(script)],env=e,text=True,capture_output=True,timeout=10)
 assert r.returncode==0,r.stderr
 assert "AUDIO_MOCK_PASS" in (h/"audio-graphics-audit.txt").read_text()
 assert "GENERAL_MOCK_PASS" in (h/"g973f-report.txt").read_text()
 assert "mock: package missing" in (h/"test-log.txt").read_text()
 assert len(list(h.glob("*.backup.*")))==2
 print("KEYBOARD_FREE_MISSING_PACKAGE_BOTH_REPORTS_BACKUP_LOG_PASS")