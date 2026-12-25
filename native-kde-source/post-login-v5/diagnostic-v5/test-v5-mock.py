import pathlib,tempfile,os,subprocess
root=pathlib.Path(__file__).parent
with tempfile.TemporaryDirectory() as t:
 h=pathlib.Path(t); b=h/'bin'; b.mkdir(); d=h/'.s10-diagnostics'; d.mkdir(); r=d/'reports';r.mkdir()
 (b/'pacman').write_text('#!/bin/sh\nexit 1\n'); (b/'pacman').chmod(0o755)
 (d/'audio-graphics-audit.sh').write_text('echo AUDIO; echo "===== END ====="\n')
 (d/'display-ownership-readonly.sh').write_text('echo DISPLAY; echo "===== END ====="\n')
 (d/'g973f-report.sh').write_text('echo "===== END =====" > "$HOME/.s10-diagnostics/reports/g973f-report.txt"\n')
 (d/'radio-sleep-audit.sh').write_text('echo "=== END ===" > "$HOME/.s10-diagnostics/reports/radio-sleep-audit.txt"\n')
 e=dict(os.environ,HOME=t,PATH=str(b)+':'+os.environ['PATH'])
 out=subprocess.run(['bash',str(root/'test.sh')],env=e,text=True,capture_output=True,timeout=10)
 assert out.returncode==0,out.stdout+out.stderr
 assert (r/'status.txt').read_text().startswith('COMPLETE: 4/4')
 assert 'COMPLETE: 4/4. Close this window.' in out.stdout
 assert 'DISPLAY' in (r/'display-ownership.txt').read_text()
 (d/'audio-graphics-audit.sh').write_text('echo incomplete; exit 1\n')
 out=subprocess.run(['bash',str(root/'test.sh')],env=e,text=True,capture_output=True,timeout=10)
 assert out.returncode==1,out.stdout+out.stderr
 assert (r/'status.txt').read_text().startswith('COMPLETE WITH ERRORS')
 assert 'AUDIO' in (r/'audio-graphics-audit.txt').read_text()
 assert 'incomplete' in (r/'audio-graphics-audit.txt.incomplete').read_text()
 print('PASS completion, explicit close, failure status, previous report preserved')
