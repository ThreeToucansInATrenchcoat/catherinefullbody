"""Run one owned game at a time for comparable compatibility-build samples."""
from pathlib import Path
import argparse,json,subprocess,sys
r=Path(__file__).resolve().parents[2];b=r/'Build'
p=argparse.ArgumentParser();p.add_argument('--exe',default='Catherine-compatible-test.exe');p.add_argument('--prefix',required=True);p.add_argument('--phase',choices=['core','options','memory','repeat'],default='core');a=p.parse_args()
variants={'core':[('core',[])],
 'options':[('scalar',['CATHERINE_COMPAT_SIMD=0','CATHERINE_NATIVE_GATHER=0']),
            ('prefetch',['CATHERINE_NATIVE_GATHER=5']),
            ('cache',['CATHERINE_NATIVE_PALETTE_CACHE=1']),
            ('workers-off',['CATHERINE_PARALLEL80=0']),
            ('workers-light',['CATHERINE_PARALLEL80_HELPERS=1','CATHERINE_PARALLEL80_SPIN=0'])],
 'memory':[('lazy-tail',['NX_CPU_LAZY_TAIL=1']),('snapshots',['NX_SHADOW_SNAPSHOT_CACHE=1']),('memory-both',['NX_CPU_LAZY_TAIL=1','NX_SHADOW_SNAPSHOT_CACHE=1'])],
 'repeat':[('repeat',[])]}[a.phase]
for name,env in variants:
 for stage,level in [('bar',5100),('puzzle',10101)]:
  tag=a.prefix+'-'+name+'-'+stage
  command=[sys.executable,str(r/'Source/tools/cpu_gpu_bench.py'),'--exe',a.exe,'--fixture-root',str(b/'catherine-compat-performance'),'--tag',tag,'--level',str(level),'--seconds','20','--settle','5']
  if a.phase=='core':command+=['--profile','12','--capture']
  for value in env:command+=['--env',value]
  print('MEASURING '+tag,flush=True);subprocess.run(command,cwd=r,check=True)
print('Matrix phase complete',a.phase,flush=True)
