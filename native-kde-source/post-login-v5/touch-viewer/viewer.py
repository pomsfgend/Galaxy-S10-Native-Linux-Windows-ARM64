#!/usr/bin/python3
"""Read a user-selected regular local text file only. Does not edit it."""
import json,pathlib,subprocess,tempfile,sys,stat
LIMIT=4*1024*1024

def render(template,title,text):
    # JSON string literals, never executable text. Replace placeholders before
    # insertion of file data so arbitrary report text cannot change QML source.
    a,b=template.split('__FILE_TITLE__',1)
    c,d=b.split('__FILE_TEXT__',1)
    return a+json.dumps(title,ensure_ascii=True)+c+json.dumps(text,ensure_ascii=True)+d

def load(path):
    with path.open('rb') as f:
        if not stat.S_ISREG(__import__('os').fstat(f.fileno()).st_mode): raise ValueError('not a regular file')
        data=f.read(LIMIT+1)
    if len(data)>LIMIT: raise ValueError('text exceeds 4 MiB')
    if b'\x00' in data: raise ValueError('not supported plain UTF-8 text')
    return data.decode('utf-8-sig',errors='strict')

if __name__=='__main__':
    if len(sys.argv)!=2: raise SystemExit('Select one local text file')
    path=pathlib.Path(sys.argv[1])
    try:
        text=load(path)
        template=pathlib.Path(__file__).with_name('viewer.qml.template').read_text(encoding='utf-8-sig')
        with tempfile.TemporaryDirectory(prefix='s10-text-viewer-') as td:
            qml=pathlib.Path(td)/'Viewer.qml';qml.write_text(render(template,path.name,text),encoding='utf-8')
            sys.exit(subprocess.run(['/usr/bin/qml6',str(qml)]).returncode)
    except (OSError,ValueError) as e:
        raise SystemExit('Cannot display selected UTF-8 text: '+str(e))
