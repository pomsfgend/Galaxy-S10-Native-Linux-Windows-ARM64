import pathlib,tempfile,os,subprocess
script=pathlib.Path(__file__).parent/"test.sh"
with tempfile.TemporaryDirectory(prefix="g973f-report-v4-mock-") as t:
 h=pathlib.Path(t); b=h/"bin"; b.mkdir(); d=h/".s10-diagnostics"; d.mkdir(); r=d/"reports";r.mkdir()
 for p,body in ((b/"pacman","#!/bin/sh\necho 'mock: package missing' >&2\nexit 1\n"),(d/"audio-graphics-audit.sh","#!/bin/sh\necho AUDIO_MOCK_PASS\n"),(d/"g973f-report.sh","#!/bin/sh\necho GENERAL_MOCK_PASS > \"$HOME/.s10-diagnostics/reports/g973f-report.txt\"\n"),(d/"radio-sleep-audit.sh","#!/bin/sh\necho RADIO_MOCK_PASS > \"$HOME/.s10-diagnostics/reports/radio-sleep-audit.txt\"\n")):
  p.write_text(body);p.chmod(0o755)
 e=dict(os.environ,HOME=t,PATH=str(b)+":"+os.environ["PATH"])
 out=subprocess.run(["bash",str(script)],env=e,text=True,capture_output=True,timeout=10)
 assert out.returncode==0,out.stderr
 assert "AUDIO_MOCK_PASS" in (r/"audio-graphics-audit.txt").read_text()
 assert "GENERAL_MOCK_PASS" in (r/"g973f-report.txt").read_text()
 assert "RADIO_MOCK_PASS" in (r/"radio-sleep-audit.txt").read_text()
 assert "mock: package missing" in (r/"test-log.txt").read_text()
 assert not list(h.glob("*.txt")) and not list(r.glob("*.backup.*"))
 print("HIDDEN_PATH_3_REPORTS_NO_VISIBLE_TEMP_FILES_PASS")