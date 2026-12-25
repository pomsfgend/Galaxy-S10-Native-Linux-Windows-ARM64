import configparser, importlib.util, pathlib, tempfile
spec=importlib.util.spec_from_file_location('preset',pathlib.Path(__file__).with_name('g973f-kde-performance.py'));m=importlib.util.module_from_spec(spec);spec.loader.exec_module(m);m.time.sleep=lambda _: None
class Mock:
    def __init__(self,config,active=True,fail=None):self.config=config;self.active=active;self.fail=fail;self.loaded=True;self.writes=[]
    def cfg(self,file):
        c=configparser.ConfigParser(interpolation=None);c.optionxform=str;c.read(self.config/file);return c
    def read(self,t):
        file,group,key,default,_=t;return self.cfg(file).get(group,key,fallback=default)
    def write(self,t):
        file,group,key,_default,v=t
        if self.fail==key:raise RuntimeError('mock writer failed')
        c=self.cfg(file)
        if not c.has_section(group):c.add_section(group)
        c.set(group,key,v)
        with (self.config/file).open('w') as f:c.write(f)
        self.writes.append(key)
    def effects(self):return {'blurLoaded':self.loaded,'blurActive':self.loaded and self.active}
    def reload(self):self.loaded=self.read(m.TARGETS['blur']).lower()!='false'

def fixture(p,factor='1',active=True,fail=None):
    c=p/'config';c.mkdir();(c/'kdeglobals').write_text('[KDE]\nAnimationDurationFactor='+factor+'\n[General]\nTouchMode=true\n');(c/'kwinrc').write_text('[Plugins]\nblurEnabled=true\n[Wayland]\nInputMethod=keep\n[Other]\nUnrelated=keep\n');return c,Mock(c,active,fail)

def rejects(fn):
    try:fn()
    except RuntimeError:return
    raise AssertionError('unsafe overwrite accepted')

with tempfile.TemporaryDirectory() as d:
    p=pathlib.Path(d);c,s=fixture(p);original={x.name:x.read_bytes() for x in c.iterdir()};r=m.apply(c,p/'backup',s);assert r['stage']=='applied' and set(r['changes'])=={'animation','blur'} and not s.loaded
    assert s.read(m.TARGETS['animation'])=='0.5' and s.cfg('kwinrc').get('Wayland','InputMethod')=='keep' and s.cfg('kdeglobals').get('General','TouchMode')=='true'
    assert m.rollback(c,p/'backup',s)['stage']=='rolled-back' and {x.name:x.read_bytes() for x in c.iterdir()}==original
with tempfile.TemporaryDirectory() as d:
    p=pathlib.Path(d);c,s=fixture(p,active=False);old=(c/'kwinrc').read_bytes();r=m.apply(c,p/'backup',s);assert list(r['changes'])==['animation'] and (c/'kwinrc').read_bytes()==old
with tempfile.TemporaryDirectory() as d:
    p=pathlib.Path(d);c,s=fixture(p,factor='0.25',active=False);r=m.apply(c,p/'backup',s);assert not r['changes'] and not s.writes
with tempfile.TemporaryDirectory() as d:
    p=pathlib.Path(d);c,s=fixture(p);m.apply(c,p/'backup',s);(c/'kwinrc').write_text((c/'kwinrc').read_text()+'\n# external change\n');changed=(c/'kwinrc').read_bytes();rejects(lambda:m.rollback(c,p/'backup',s));assert (c/'kwinrc').read_bytes()==changed
with tempfile.TemporaryDirectory() as d:
    p=pathlib.Path(d);c,s=fixture(p,fail='blurEnabled');original={x.name:x.read_bytes() for x in c.iterdir()};rejects(lambda:m.apply(c,p/'backup',s));assert m.rollback(c,p/'backup',s)['stage']=='rolled-back' and {x.name:x.read_bytes() for x in c.iterdir()}==original
assert m.cpu_delta({'total':100,'idle':50,'iowait':5},{'total':200,'idle':120,'iowait':10})=={'busyPercent':25.0,'iowaitPercent':5.0}
assert m.cpu_delta({'total':100,'idle':50,'iowait':5},{'total':100,'idle':50,'iowait':5}) is None
print('PASS: 7 isolated mock cases, exact backup/rollback, inactive blur unchanged, faster animation preserved, concurrent-edit rejection, partial-failure rollback and CPU-counter calculation. No actual KDE/session or device changed.')
