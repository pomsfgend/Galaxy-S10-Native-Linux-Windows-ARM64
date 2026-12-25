import importlib.util,pathlib
p=pathlib.Path(__file__).parent/'g973f-kde-latency-audit.py'
spec=importlib.util.spec_from_file_location('audit',p);m=importlib.util.module_from_spec(spec);spec.loader.exec_module(m)
assert m.cpu_interval({'cpu':[10,0,10,80,0,0,0,0]},{'cpu':[20,0,20,150,10,0,0,0]})=={'cpu':{'busy_pct':20.0,'iowait_pct':10.0}}
assert not m.cpu_interval({'cpu':[10,0,0,0,0,0,0,0]},{'cpu':[0,0,0,0,0,0,0,0]})
a='''From : To\n 156000000: 0 1 800\n*200000000: 0 0 200\nTotal transition : 1'''
b='''From : To\n 156000000: 0 2 1100\n*200000000: 1 0 700\nTotal transition : 3'''
assert m.trans_interval(m.transitions(a),m.transitions(b))=={'156000000':300,'200000000':500}
zero=dict.fromkeys(m.COUNTER_KEYS,0);d=dict(zero,read_ios=2,read_sectors=16,read_ticks_ms=6,write_ios=1,write_sectors=8,write_ticks_ms=2,io_ticks_ms=7)
r=m.disk_interval({'root':zero},{'root':d})['root'];assert r['read_bytes']==8192 and r['write_bytes']==4096 and r['read_completion_avg_ms']==3 and r['write_completion_avg_ms']==2
assert m.disk_interval({'root':d},{'root':zero})=={}
assert [sum(m.stage(x)==k for x in range(20)) for k in ('idle','menu','app','scroll_keyboard')]==[4,5,5,6]
assert m.transitions('Not Supported.')=={}
print('PASS CPU busy/iowait, reset rejection, devfreq residency, disk byte/completion counters, phase durations, missing data')