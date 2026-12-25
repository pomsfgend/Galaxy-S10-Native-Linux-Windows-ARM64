#!/usr/bin/env python3
"""Read only existing current snapshots; write separate guarded compact candidate, never mutate inputs."""
import argparse,hashlib,json,pathlib,re
P='[PlasmaViews][Panel 22]'; D=P+'[Defaults]'; C='[Containments][22]'; TRAY=C+'[Applets][27][General]'
KEYBOARD='org.kde.plasma.manage-inputmethod'
ORIGINAL=[23,24,25,26,27,37,38]
TYPES=['org.kde.plasma.kickoff','org.kde.plasma.pager','org.kde.plasma.icontasks','org.kde.plasma.marginsseparator','org.kde.plasma.systemtray','org.kde.plasma.digitalclock','org.kde.plasma.showdesktop']
def digest(b):return hashlib.sha256(b).hexdigest()
class Doc:
    def __init__(self,B):
        self.lines=B.decode('utf-8').splitlines(keepends=True)
        self.eol='\r\n' if b'\r\n' in B else '\n'
        self.allowed=[];self.index()
    def index(self):
        self.groups={}
        for i,line in enumerate(self.lines):
            key=line.rstrip('\r\n')
            if key.startswith('[') and key.endswith(']'):
                if key in self.groups:raise ValueError('duplicate configuration group')
                self.groups[key]=i
    def keys(self,g):
        if g not in self.groups:raise ValueError('missing group '+g)
        start=self.groups[g]+1;end=min((i for i in self.groups.values() if i>=start),default=len(self.lines))
        result={}
        for i in range(start,end):
            line=self.lines[i].rstrip('\r\n')
            if '=' in line and not line.startswith(('#',';')):
                k,v=line.split('=',1)
                if k in result:raise ValueError('duplicate key '+g+'/'+k)
                result[k]=(i,v)
        return result
    def get(self,g,k,default=None):
        keys=self.keys(g)
        if any(x.startswith(k+'[') for x in keys):raise ValueError('immutable/special configuration key '+k)
        return keys[k][1] if k in keys else default
    def set(self,g,k,v):
        old=self.get(g,k)
        if old==v:return
        keys=self.keys(g)
        if k in keys:
            i=keys[k][0];line=self.lines[i]
            eol='\r\n' if line.endswith('\r\n') else '\n' if line.endswith('\n') else ''
            self.lines[i]=k+'='+v+eol
        else:
            start=self.groups[g]+1;end=min((i for i in self.groups.values() if i>=start),default=len(self.lines))
            while end>start and not self.lines[end-1].strip():end-=1
            if end>0 and not self.lines[end-1].endswith('\n'):self.lines[end-1]+=self.eol
            self.lines.insert(end,k+'='+v+self.eol);self.index()
        self.allowed.append((g,k))
    def data(self):return ''.join(self.lines).encode('utf-8')
def split_klist(raw):
    if raw is None or raw=='':return []
    parts=[];start=0;esc=False
    for i,c in enumerate(raw):
        if esc:esc=False
        elif c=='\\':esc=True
        elif c==',':parts.append(raw[start:i]);start=i+1
    if esc:raise ValueError('truncated KConfig list escape')
    parts.append(raw[start:]);return parts
def plugin(g,id):return C+f'[Applets][{id}]'
def plan(pbytes,abytes,receipt):
    p,a=Doc(pbytes),Doc(abytes)
    panels=[g for g in a.groups if re.fullmatch(r'\[Containments\]\[\d+\]',g) and a.get(g,'plugin')=='org.kde.panel']
    if panels!=[C]:raise ValueError('expected only original Panel22')
    if a.get(C,'location')!='3' or a.get(C,'lastScreen')!='0':raise ValueError('expected actual top panel on screen0')
    if p.get(P,'panelLengthMode','0')!='0' or p.get(P,'floating','0')!='0':raise ValueError('expected full-width nonfloating')
    if p.get(D,'thickness')!='92':raise ValueError('expected actual previous height92, no other height mutation')
    if receipt.get('panel')!=22 or receipt.get('initialRotation')!=8:
        raise ValueError('need actual successful rotation8 receipt')
    created=receipt.get('created',[]);desired=receipt.get('desired',[])
    if len(created)!=4 or len(set(created))!=4 or any(i in ORIGINAL for i in created):
        raise ValueError('receipt spacer IDs invalid')
    exact=[created[0],23,24,created[1],25,created[2],26,27,37,38,created[3]]
    if desired!=exact or a.get(C+'[General]','AppletOrder')!=';'.join(map(str,exact)):
        raise ValueError('current exact order not candidate order')
    for id,t in zip(ORIGINAL,TYPES):
        if a.get(plugin(C,id),'plugin')!=t:raise ValueError('original applet changed')
    for i,id in enumerate(created):
        g=plugin(C,id)
        if a.get(g,'plugin')!='org.kde.plasma.panelspacer':raise ValueError('spacer type changed')
        conf=g+'[Configuration][General]'
        # Fixed spacers must match approved landscape 68/24. Expanding default true can be absent.
        if i in (0,3):
            if a.get(conf,'expanding','true').lower() not in ('false','0') or a.get(conf,'length')!=str(68 if i==0 else 24):
                raise ValueError('fixed spacer changed')
        elif conf in a.groups and a.get(conf,'expanding','true').lower() not in ('true','1'):
            raise ValueError('expanding spacer changed')
    k=plugin(C,27)+'[Applets][33]'
    if a.get(k,'plugin')!=KEYBOARD:raise ValueError('existing keyboard tray identity changed')
    if KEYBOARD not in split_klist(a.get(TRAY,'extraItems')):raise ValueError('keyboard tray plugin not enabled')
    shown=split_klist(a.get(TRAY,'shownItems'));hidden=split_klist(a.get(TRAY,'hiddenItems'))
    if KEYBOARD not in shown:a.set(TRAY,'shownItems',','.join(shown+[KEYBOARD]))
    if KEYBOARD in hidden:a.set(TRAY,'hiddenItems',','.join(v for v in hidden if v!=KEYBOARD))
    p.set(D,'thickness','46')
    assert set(p.allowed)=={(D,'thickness')}
    assert set(a.allowed)<={(TRAY,'shownItems'),(TRAY,'hiddenItems')}
    assert KEYBOARD in split_klist(a.get(TRAY,'shownItems')) and KEYBOARD not in split_klist(a.get(TRAY,'hiddenItems'))
    assert a.get(C+'[General]','AppletOrder')==';'.join(map(str,exact)) and p.get(P,'panelLengthMode','0')=='0'
    return p.data(),a.data(),p.allowed+a.allowed
def safe_read(p):
    p=pathlib.Path(p)
    if p.is_symlink() or not p.is_file():raise ValueError('not a regular input snapshot')
    return p.read_bytes()
def main():
    q=argparse.ArgumentParser()
    q.add_argument('--plasmashellrc',required=True);q.add_argument('--appletsrc',required=True);q.add_argument('--receipt',required=True);q.add_argument('--out',required=True)
    arg=q.parse_args(); pb=safe_read(arg.plasmashellrc);ab=safe_read(arg.appletsrc);r=json.loads(safe_read(arg.receipt).decode('utf-8-sig'))
    newp,newa,changes=plan(pb,ab,r)
    out=pathlib.Path(arg.out);out.mkdir(exist_ok=False)
    for name,data in [('plasmashellrc',newp),('plasma-org.kde.plasma.desktop-appletsrc',newa)]:
        with (out/name).open('xb') as f:f.write(data)
    proof={'sourceBefore':{'plasmashellrc':digest(pb),'appletsrc':digest(ab)},'candidate':{'plasmashellrc':digest(newp),'appletsrc':digest(newa)},'changes':changes,'panel':22,'oldHeight':92,'newHeight':46,'existingKeyboardTray':33,'noPanelWidthOrAppletOrderChange':True,'deviceWrite':False}
    (out/'proof.json').write_text(json.dumps(proof,indent=2),encoding='utf-8');print(json.dumps(proof))
if __name__=='__main__':main()
