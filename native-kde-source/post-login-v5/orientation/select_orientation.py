"""Pure SDDM orientation selection, not installed or executed by greeter."""
import re
ROTATION = {"Normal":"normal", "Rotated90":"left", "Rotated180":"inverted", "Rotated270":"right"}

def select(profile, xrandr_query, observed_pair=None):
    if not isinstance(profile,list): raise ValueError('not KWin output configuration')
    def section(name):
        records=[item.get('data') for item in profile if isinstance(item,dict) and item.get('name')==name]
        if len(records)!=1 or not isinstance(records[0],list): raise ValueError('ambiguous '+name)
        return records[0]
    outputs=section('outputs'); setups=section('setups')
    indices=set()
    for setup in setups:
        if not isinstance(setup,dict) or setup.get('lidClosed') is not False: continue
        entries=setup.get('outputs')
        if not isinstance(entries,list) or len(entries)!=1: continue
        e=entries[0]
        if isinstance(e,dict) and e.get('enabled') is True and type(e.get('outputIndex')) is int:
            index=e['outputIndex']
            if not 0 <= index < len(outputs): raise ValueError('invalid output index')
            indices.add(index)
    if len(indices)!=1: raise ValueError('no unique one-panel setup')
    output=outputs[indices.pop()]
    if not isinstance(output,dict): raise ValueError('invalid output')
    connector=output.get('connectorName'); transform=output.get('transform')
    if not isinstance(connector,str) or not re.fullmatch(r'[A-Za-z0-9_.-]+',connector) or transform not in ROTATION:
        raise ValueError('unknown output or transform')
    names=re.findall(r'^([A-Za-z0-9_.-]+) connected(?:\s|$)',xrandr_query,re.MULTILINE)
    if len(names)!=1: raise ValueError('X11 has no unique connected output')
    if names[0]!=connector and observed_pair!=(connector,names[0]): raise ValueError('X11/Wayland identity not verified')
    return ['xrandr','--output',names[0],'--rotate',ROTATION[transform]]
