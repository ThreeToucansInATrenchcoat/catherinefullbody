"""Strict completed CF368 reader. CPU guest observation; no GPU/decision claim."""
import struct, math
WIRE=struct.Struct('<14Q20I12Q20I')
assert WIRE.size==368
S64='sequence frame serial generation c p h resource palette quad vertex0 vertex1 vertex2 vertex3'.split()
S32='kind scope_flags bank index rng pre delta post sine color fpcr tick progress guest_dt owner_phase owner_age alpha0 alpha1 alpha2 alpha3'.split()
P64='sequence frame token batch core_frame core_generation core_serial model_phase_bits app_holder app app_vtable expected_app_vtable'.split()
P32='post_alpha0 post_alpha1 post_alpha2 post_alpha3 version rate post color have armed core_flags pure_high pure_native legacy app_flags app_type_ok batch_factor_bits batch_factor_valid fpcr join_flags'.split()
def f32(b): return struct.unpack('<f',struct.pack('<I',b))[0]
def decode(raw):
 if len(raw)!=WIRE.size: raise ValueError('row size')
 vals=WIRE.unpack(raw);s=dict(zip(S64+S32,vals[:34]));r=dict(zip(P64+P32,vals[34:]));r['source']=s
 if r['version']!=1: raise ValueError('version')
 if not r['sequence'] or not r['token'] or not r['batch']: raise ValueError('row identity')
 if not s['sequence'] or not s['serial'] or not s['generation'] or s['kind']!=1 or s['scope_flags']!=1: raise ValueError('source join')
 if r['join_flags']&~31 or r['join_flags']&7!=7: raise ValueError('join flags')
 if s['frame']!=r['frame']>>32 or s['guest_dt']!=r['frame']&0xffffffff or s['fpcr']!=r['fpcr']:raise ValueError('clock/FPCR join')
 if not s['c'] or s['p']!=s['c']+0x300 or s['h']!=s['p']+0x38 or not s['resource'] or not s['quad'] or s['bank']>1 or s['index']>=64:raise ValueError('source binding')
 if s['palette']!=s['h']+(0x324 if s['bank'] else 0x11c):raise ValueError('palette')
 v=[s[f'vertex{k}'] for k in range(4)]
 if not all(v) or len(set(v))!=4:raise ValueError('vertices')
 if any(r[k] not in (0,1) for k in ('pure_high','pure_native','app_type_ok','batch_factor_valid','armed')):raise ValueError('boolean')
 if r['legacy']>255:raise ValueError('legacy raw byte')
 if r['have'] not in (0,1,3) or r['core_flags']&~63:raise ValueError('core flags')
 if bool(r['join_flags']&16)!=bool(r['app_type_ok']):raise ValueError('app join')
 if r['app_type_ok']:
  if not r['app_holder'] or not r['app'] or not r['expected_app_vtable'] or r['app_vtable']!=r['expected_app_vtable'] or r['app_flags']>255:raise ValueError('app type')
 elif r['app_flags']!=0xffffffff:raise ValueError('untyped app')
 if r['batch_factor_valid'] and (not r['join_flags']&8 or r['batch_factor_bits']>0x3f800000):raise ValueError('batch factor')
 if not r['join_flags']&8 and (r['batch_factor_valid'] or r['batch_factor_bits']):raise ValueError('untyped batch')
 if r['core_flags']&1:
  if r['core_frame']!=r['frame']:raise ValueError('stale model context')
  if r['core_flags']&32 and (r['rate']!=s['delta'] or r['post']!=s['post'] or r['color']!=s['color']):raise ValueError('model source match')
  phase=struct.unpack('<d',struct.pack('<Q',r['model_phase_bits']))[0]
  if not math.isfinite(phase):raise ValueError('model phase')
 elif any(r[k] for k in ('core_serial','model_phase_bits','rate','post','color','have','armed')):raise ValueError('unbound model slot')
 for k in range(4):
  if not 0<=f32(s[f'alpha{k}'])<=1 or not 0<=f32(r[f'post_alpha{k}'])<=1:raise ValueError('alpha')
 return r

def read_snapshot(read,addresses,cursor):
 """read(address,n)->bytes; no cursor advance on rejected batch/gap."""
 e,c,f,a=(addresses[k] for k in ('epoch','sequence','faults','records'))
 def u64(p):return struct.unpack('<Q',read(p,8))[0]
 e0=u64(e);n=u64(c);fault=struct.unpack('<I',read(f,4))[0]
 if e0&1 or fault:raise ValueError('producer busy/fault')
 if n<cursor:raise ValueError('sequence rewind')
 if n-cursor>4096:raise ValueError('ring gap')
 out=[]
 for seq in range(cursor+1,n+1):
  r=decode(read(a+(seq&4095)*WIRE.size,WIRE.size))
  if r['sequence']!=seq:raise ValueError('overwritten sequence')
  out.append(r)
 if u64(e)!=e0 or u64(c)!=n or struct.unpack('<I',read(f,4))[0]:raise ValueError('publication changed')
 return n,out
