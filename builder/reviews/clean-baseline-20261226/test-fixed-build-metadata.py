#!/usr/bin/env python3
"""Test fixed metadata adapter against existing clean kernel/toolchain outputs. No whole-kernel rebuild."""
import argparse,pathlib,sys,json,subprocess,tempfile,hashlib,os
p=argparse.ArgumentParser(description=__doc__)
p.add_argument('--builder-dir',type=pathlib.Path,required=True)
p.add_argument('--adapter-review',type=pathlib.Path,help='optional source-only review adapter before applying patch')
p.add_argument('--metadata',type=pathlib.Path,required=True)
p.add_argument('--kernel-build',type=pathlib.Path,required=True)
p.add_argument('--toolchain',type=pathlib.Path,required=True)
a=p.parse_args()
b=a.builder_dir.resolve();r=a.kernel_build.resolve();tc=a.toolchain.resolve()
sys.path.insert(0,str(b));ns={'__file__':str(b/'adapters.py'),'__name__':'metadata_review'}
code=(a.adapter_review or b/'adapters.py').read_text()
exec(compile(code,str(b/'adapters.py'),'exec'),ns)
lock,_=ns['b'].locked()
candidate=list((r/'source-archive').iterdir())
assert len(candidate)==1 and candidate[0].name.endswith(lock['kernel']['commit'])
src=candidate[0];obj=r/'object'
args=ns['kernel_args'](src,obj,tc,lock)
f=a.metadata.resolve()
env,compat,proof=ns['fixed_build_metadata'](f,lock,src,obj,tc,args)
assert env['SOURCE_DATE_EPOCH']=='1795961159' and env['KBUILD_BUILD_TIMESTAMP']=='Sun Nov 29 14:05:59 UTC 2026' and env['KBUILD_BUILD_VERSION']=='1'
assert compat.startswith('CC_COMPAT=') and '--target=arm-linux-gnueabi' in compat and '-fdebug-prefix-map=' in compat
print('EXACT_METADATA_RELEASE_EPOCH_AND_COMPAT_ARGS_PASS')
with tempfile.TemporaryDirectory(prefix='g973f-fixed-metadata-test-') as td:
 tmp=pathlib.Path(td)
 for tag,key,value in [('release','release','wrong'),('epoch','sourceDateEpoch',4294967296),('timestamp','kbuildBuildTimestamp','invalid'),('offset','sourceDateEpoch',1795950359),('canonical','debugPrefixRoot','/tmp/wrong')]:
  d=json.loads(f.read_text());d[key]=value;p=tmp/(tag+'.json');p.write_text(json.dumps(d))
  try: ns['fixed_build_metadata'](p,lock,src,obj,tc,args)
  except RuntimeError:print('INVALID_'+tag.upper()+'_REJECTED')
  else:raise AssertionError(tag)
 generator=obj/'usr/gen_init_cpio';assert generator.is_file()
 listing=tmp/'initramfs.list';listing.write_text('dir /dev 0755 0 0\ndir /root 0700 0 0\n')
 hashes=[]
 for n in ('a.cpio','b.cpio'):
  p=tmp/n;subprocess.run([str(generator),'-t',env['SOURCE_DATE_EPOCH'],'-o',str(p),str(listing)],check=True);hashes.append(hashlib.sha256(p.read_bytes()).hexdigest())
 assert hashes[0]==hashes[1]
 assert f"{int(env['SOURCE_DATE_EPOCH']):08X}".encode() in (tmp/'a.cpio').read_bytes()
 print('ACTUAL_CPIO_GENERATOR_FIXED_EPOCH_IDENTICAL',hashes[0])
 clang=tc/'llvm21-root/usr/lib/llvm-21/bin/clang'
 ce=ns['tool_env'](tc);ce.update({'SOURCE_DATE_EPOCH':env['SOURCE_DATE_EPOCH'],'LC_ALL':'C','TZ':'UTC'})
 for arch in ['aarch64-linux-gnu','arm-linux-gnueabi']:
  hashes=[]
  for suffix in ['one','two']:
   d=tmp/(arch+suffix);d.mkdir();srcd=d/'source';srcd.mkdir();od=d/'object';od.mkdir();c=srcd/'probe.c';c.write_text('int fixture(void) { return 7; }\n');o=od/'probe.o'
   subprocess.run([str(clang),'--target='+arch,'-g','-c','-fdebug-prefix-map='+str(d)+'=/usr/src/g973f-fixture',str(c),'-o',str(o)],cwd=od,env=ce,check=True)
   hashes.append(hashlib.sha256(o.read_bytes()).hexdigest())
  assert hashes[0]==hashes[1],(arch,hashes)
  print('PINNED_CLANG_DEBUG_PREFIX_MAP_FIXTURE_IDENTICAL',arch,hashes[0])
print('FIXED_METADATA_SOURCE_ONLY_TESTS_PASS; NO SECOND KERNEL BUILD')
