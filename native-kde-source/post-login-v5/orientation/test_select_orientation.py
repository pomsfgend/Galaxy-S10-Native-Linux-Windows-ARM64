import copy
from select_orientation import select
p=[{'name':'outputs','data':[{'connectorName':'Unknown-1','transform':'Normal','scale':2.25}]},{'name':'setups','data':[{'lidClosed':False,'outputs':[{'enabled':True,'outputIndex':0}]}]}]
q='Unknown-1 connected primary 1440x3040+0+0 normal\nHDMI-1 disconnected\n'
for transform,expected in [('Normal','normal'),('Rotated90','left'),('Rotated180','inverted'),('Rotated270','right')]:
    p[0]['data'][0]['transform']=transform
    assert select(p,q)==['xrandr','--output','Unknown-1','--rotate',expected]
    assert p[0]['data'][0]['scale']==2.25
assert select(p,q.replace('Unknown-1','X11-1'),('Unknown-1','X11-1'))[-1]=='right'
for bad, query in [(p,q+'HDMI-2 connected\n'),(p,q.replace('Unknown-1','X11-1')),(p,''),([],q),(p+[p[0]],q)]:
    try: select(bad,query)
    except ValueError: pass
    else: raise AssertionError('must reject')
for patch in [{'transform':'Flipped90'},{'connectorName':'--unsafe'},{'transform':'other'}]:
    m=copy.deepcopy(p);m[0]['data'][0].update(patch)
    if patch.get('connectorName')=='--unsafe':
        # unknown connector still fails against genuine query
        pass
    try: select(m,q)
    except ValueError: pass
    else: raise AssertionError('must reject')
m=copy.deepcopy(p); m[1]['data'][0]['outputs'][0]['outputIndex']=9
try: select(m,q)
except ValueError: pass
else: raise AssertionError('must reject')
print('PASS: 14 checks, four transforms, 225% preserved, ambiguous output refused')
