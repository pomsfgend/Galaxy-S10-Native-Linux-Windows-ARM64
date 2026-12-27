import copy,json,math,unittest,sys
from pathlib import Path
base=Path(__file__).resolve().parent
contract=json.loads((base/'schema-contract.json').read_text(encoding='utf-8'))
preset=json.loads((base/'S10-speakers-clear-voice.json').read_text(encoding='utf-8'))
def require(x,m):
    if not x: raise ValueError(m)
def props(o,s):
    require(set(o)==set(s),'unexpected/missing keys')
    for k,d in s.items():
        v=o[k];t=d['type']
        if t=='Bool':require(type(v) is bool,k)
        elif t=='Enum':require(v in d['labels'],k)
        elif t in ('Int','Double'):
            require(type(v) in (int,float) and math.isfinite(v),k)
            if t=='Int':require(type(v) is int,k)
            if 'min' in d:require(v>=float(d['min']),k)
            if 'max' in d:require(v<=float(d['max']),k)
        else:raise ValueError('unknown schema type')
def validate(p):
    require(set(p)=={'output'},'only output pipeline')
    o=p['output'];require(set(o)=={'blocklist','plugins_order','equalizer#0','limiter#0'},'pipeline keys')
    require(o['blocklist']==[] and o['plugins_order']==['equalizer#0','limiter#0'],'chain order')
    e=o['equalizer#0'];l=o['limiter#0']
    props({k:v for k,v in e.items() if k not in ('left','right')},contract['equalizer'])
    props(l,contract['limiter'])
    require(e['num-bands']==5 and e['left']==e['right'] and not e['split-channels'],'matched channels')
    require(set(e['left'])==set(contract['bands']),'bands')
    for k,s in contract['bands'].items():props(e['left'][k],s);props(e['right'][k],s)
    require(e['input-gain']==-4 and e['output-gain']==0 and not e['bypass'],'headroom')
    require(e['mode']=='IIR' and e['decramp']=='Off' and e['balance']==0 and e['pitch-left']==0 and e['pitch-right']==0,'no pitch/balance')
    require(l['threshold']==-2 and not l['gain-boost'] and not l['alr'] and not l['bypass'],'limiter')
    require(l['sidechain-type']=='Internal' and l['input-gain']==0 and l['output-gain']==0 and l['stereo-link']==100,'no extra gain or external sidechain')
    require(l['lookahead']==5 and all(l[k]==-80.01 for k in ('input-to-sidechain','input-to-link','sidechain-to-input','sidechain-to-link','link-to-input','link-to-sidechain')),'no linked routes')
    want=[('Hi-pass',150,0,.707),('Bell',280,-1.5,.9),('Bell',1200,1,.8),('Bell',3000,1,1.1),('Bell',7500,-1.5,.8)]
    for i,(ty,f,g,q) in enumerate(want):
        b=e['left'][f'band{i}'];require((b['type'],b['frequency'],b['gain'],b['q'])==(ty,f,g,q), 'exact prior APO')
        require(b['mode']=='APO (DR)' and b['slope']=='x1' and not b['solo'] and not b['mute'],'band state')
    return True
class Cases(unittest.TestCase):
    def failcase(self,change):
        p=copy.deepcopy(preset);change(p)
        with self.assertRaises((ValueError,KeyError)):validate(p)
    def test_exact(self):self.assertTrue(validate(preset))
    def test_input(self):self.failcase(lambda p:p.update(input={}))
    def test_chain(self):self.failcase(lambda p:p['output'].update(plugins_order=['limiter#0','equalizer#0']))
    def test_unsafe_gain(self):self.failcase(lambda p:p['output']['limiter#0'].update({'output-gain':2}))
    def test_boost(self):self.failcase(lambda p:p['output']['limiter#0'].update({'gain-boost':True}))
    def test_alr(self):self.failcase(lambda p:p['output']['limiter#0'].update(alr=True))
    def test_bad_enum(self):self.failcase(lambda p:p['output']['limiter#0'].update(mode='Invalid'))
    def test_differing_channels(self):self.failcase(lambda p:p['output']['equalizer#0']['left']['band1'].update(gain=12))
    def test_missing_band(self):self.failcase(lambda p:p['output']['equalizer#0']['left'].pop('band4'))
    def test_external(self):self.failcase(lambda p:p['output']['limiter#0'].update({'sidechain-type':'External'}))
    def test_range(self):self.failcase(lambda p:p['output']['limiter#0'].update(lookahead=999))
    def test_blocklist(self):self.failcase(lambda p:p['output'].update(blocklist=['unknown']))
if __name__=='__main__':unittest.main(verbosity=2)
