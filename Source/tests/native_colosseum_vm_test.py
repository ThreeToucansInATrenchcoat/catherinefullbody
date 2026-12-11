"""Execute actual terminal task/queue/VM callbacks and native WAIT arithmetic."""
from pathlib import Path
import argparse,hashlib,json,re,subprocess
ap=argparse.ArgumentParser();ap.add_argument('--root',type=Path);a=ap.parse_args();R=(a.root or Path(__file__).resolve().parents[2]).resolve();F=R/'Source/tests/fixtures';O=R/'Build/native-colosseum-vm-test';O.mkdir(parents=True,exist_ok=True)
d=json.loads((R/'Source/build-manifest.json').read_text());u17=next(u for u in d['units']if u['source'].endswith('/main17-vmnative60.c'));u15=next(u for u in d['units']if u['source'].endswith('/main15-pausedof.c'));s17=Path(u17['source']).read_text();s15=Path(u15['source']).read_text()
def fn(s,n):
 b=s.index('void f_7000'+n+'(Cpu *c) {');e=s.find('\nvoid ',b+30);return s[b:e if e>=0 else len(s)].strip()
vm=fn(s17,'272b10');queue=fn(s17,'2729b0');cleanup=fn(s17,'272a10');task=fn(s15,'2216c0');candidate='\n\n'.join((vm,queue,cleanup,task))
original=(F/'native_colosseum_vm_original.c').read_text().strip();original_task=(F/'native_colosseum_task_original.c').read_text().strip();opcodes=(F/'native_colosseum_vm_opcodes.c').read_text().strip()
assert vm.replace('    if (catherine_hold_colosseum_vm_boundary(c->x[0])) { c->x[0]=1; return; }\n','')==fn(original,'272b10')
assert task.replace('    if (catherine_hold_colosseum_task_boundary(c->x[0])) { c->x[0]=0;return; }\n','')==original_task
assert cleanup.replace('    catherine_colosseum_vm_delivery_release(x0);\n','')==fn(original,'272a10')
old_queue=queue.replace('    const uint64_t colosseum_queue=c->x[0];\n','');begin=old_queue.index('    { const uint64_t colosseum_vm=x0;');end=old_queue.index('    } }',begin)+7
old_queue=old_queue[:begin]+'    x30 = 0x70002729e4ull; c->x[30] = x30; f_7000272b10(c); x0 = c->x[0]; x8 = c->x[8]; x30 = c->x[30];'+old_queue[end:]
assert old_queue==fn(original,'2729b0')
for n in re.findall(r'void f_7000([0-9a-f]+)\(Cpu \*c\) \{',opcodes):assert fn(opcodes,n)==fn(s17,n)
header=R/'Source/native-motion/native_colosseum_terminal.h';h=header.read_text();(O/header.name).write_text(h);assert str(header).replace('\\','/')in u17['dependencies'] and str(header).replace('\\','/')in u15['dependencies']
original='\n\n'.join((original,original_task))
for n in ('272b10','2729b0','272a10','2216c0'):original=original.replace('f_7000'+n+'(', 'original_'+n+'(')
scheduler=(F/'native_colosseum_vm_scheduler.c').read_text().strip();u3=next(u for u in d['units']if u['source'].endswith('/main3-walknative60/candidate/main3-walknative60.c'));assert scheduler==fn(Path(u3['source']).read_text(),'09dfc0')
opcodes+='\n\n'+scheduler
actual_names=set(re.findall(r'void (f_7000[0-9a-f]+)\(Cpu \*c\) \{',candidate+'\n'+opcodes));called=set(re.findall(r'\b(f_7000[0-9a-f]+)\(c\)',candidate+'\n'+opcodes));stub_names=called-actual_names
bodies={'f_700009eeb0':'++refs;c->x[0]=LD64(LD64(c->x[0]+8)+0x10);','f_700009dad0':'++releases;c->x[0]=0;','f_7000272400':'++cleanup_all;if(c->x[0]==(uintptr_t)vm){++cleanup_calls;destroyed=true;}c->x[0]=0;','f_7000272540':'++entered;','f_70002725d0':'if(c->x[0]==(uintptr_t)vm)++ends;','f_7000272910':'','f_70002353a0':'c->x[0]=destroyed?1:0;'}
stubs='\n'.join('void '+n+'(Cpu*c){'+bodies.get(n,'c->x[0]=0;')+'}'for n in sorted(stub_names))
protos='\n'.join('void '+n+'(Cpu*);'for n in sorted(called|actual_names))
helpers='\n'.join('static int '+n+'(uint64_t){return 0;}'for n in sorted(set(re.findall(r'\b(catherine_hold_[a-z_]+)\(x19\)',vm))-{'catherine_hold_colosseum_vm_boundary'}))
base=(F/'native_colosseum_vm_harness.cpp').read_text().replace('/* PROTOTYPES */',protos).replace('/* HELPERS */',helpers).replace('/* STUBS */',stubs).replace('/* OPCODES */',opcodes).replace('/* ORIGINAL */',original)
def run(name,body,hh,expected=True):
 (O/header.name).write_text(hh);p=O/(name+'.cpp');p.write_text(base.replace('/* CANDIDATE */',body));exe=O/(name+'.exe');cmd=[d['compiler'],'-std=c++20','-O2','-ffp-contract=off','-march=x86-64-v3','-fno-strict-aliasing','-I'+str(R/'Source/imports/base/dev-start/runtime-nofn'),str(p),'-o',str(exe)];b=subprocess.run(cmd,capture_output=True,text=True);(O/(name+'-compile.log')).write_text(b.stdout+b.stderr);assert b.returncode==0,b.stderr[-4000:];v=subprocess.run([str(exe)],capture_output=True,text=True);(O/(name+'-run.log')).write_text(v.stdout+v.stderr);assert(v.returncode==0)==expected,(name,v.returncode,v.stdout,v.stderr);return v
v=run('accepted',candidate,h);negative=[]
for name,body,hh in [
 ('missing_entry_boundary',candidate.replace('    if (catherine_hold_colosseum_vm_boundary(c->x[0])) { c->x[0]=1; return; }\n',''),h),
 ('missing_completion_delivery',candidate.replace('x0=catherine_colosseum_vm_delivery_after(colosseum_queue,colosseum_vm,(uint32_t)x0);c->x[0]=x0;',''),h),
 ('missing_cleanup_release',candidate.replace('    catherine_colosseum_vm_delivery_release(x0);\n',''),h),
 ('repeated_end',candidate.replace('catherine_colosseum_vm_delivery_before(colosseum_queue,colosseum_vm)','0u'),h),
 ('missing_task_boundary',candidate.replace('    if (catherine_hold_colosseum_task_boundary(c->x[0])) { c->x[0]=0;return; }\n',''),h),
 ('wrong_identity',candidate,h.replace('LD32(stage+0x18)!=501u','LD32(stage+0x18)!=301u')),
 ('untyped_world_child_read',candidate,h.replace('if (!manager || LD64(manager)!=0x7000ad96e0ull) return 0;','if (!manager || (LD64(manager+0x668ull),LD64(manager))!=0x7000ad96e0ull) return 0;')),
 ('gated_wait_body',candidate,h.replace('return LD32(vm+0x18ull)==LD32(LD64(vm+0x1e0ull)+32ull*root+24ull);','return 1;')),
 ('ignored_pause_phase',candidate,h.replace('LD64(task)!=0x7000ad96b8ull || LD32(task+8)!=55u','LD64(task)!=0x7000ad96b8ull')),
 ('same_tick_delivery',candidate,h.replace('(catherine_timing_tick() && s->frame!=(catherine_announcement_frame_clock()>>32))','catherine_timing_tick()')),
 ('cleared_by_other_vm',candidate,h.replace('if (s->vm!=vm || !vm) continue;','if (s->vm!=vm || !vm) { *s=(CatherineColosseumVmDelivery){0};return 0; }')),
]:run(name,body,hh,False);negative.append(name)
(O/header.name).write_text(h)
report=dict(passed=True,accepted=json.loads(v.stdout),negative_controls=negative,hashes={str(p.resolve().relative_to(R)):hashlib.sha256(p.read_bytes()).hexdigest()for p in(header,Path(u17['source']),Path(u15['source']),F/'native_colosseum_vm_original.c',F/'native_colosseum_vm_opcodes.c',F/'native_colosseum_vm_harness.cpp')},scope='Actual task/queue/cleanup/interpreter and PROC/CALL/END/PUSH/WAIT callbacks. External COMM formatting, resource readiness and reference services stubbed; no GPU/full-match claim.')
(O/'result.json').write_text(json.dumps(report,indent=2));print(json.dumps(report,indent=2))
