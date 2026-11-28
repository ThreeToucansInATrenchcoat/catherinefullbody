"""Capture fault addresses from one owned QA process; never suppress its exceptions."""
import argparse,ctypes as C,struct,time,json
from ctypes import wintypes as W
from pathlib import Path
import ultrawide_game_check as q
ap=argparse.ArgumentParser();ap.add_argument('--pid',type=int,required=True);ap.add_argument('folder',type=Path);ap.add_argument('--seconds',type=int,default=180);a=ap.parse_args()
k=q.k;k.DebugActiveProcess.argtypes=[W.DWORD];k.DebugActiveProcess.restype=W.BOOL;k.WaitForDebugEvent.argtypes=[C.c_void_p,W.DWORD];k.WaitForDebugEvent.restype=W.BOOL;k.ContinueDebugEvent.argtypes=[W.DWORD,W.DWORD,W.DWORD];k.OpenThread.argtypes=[W.DWORD,W.BOOL,W.DWORD];k.OpenThread.restype=W.HANDLE;k.GetThreadContext.argtypes=[W.HANDLE,C.c_void_p];k.DebugActiveProcessStop.argtypes=[W.DWORD]
p=q.Probe(a.pid,a.folder/'Catherine.map');mods=(C.c_void_p*64)();needed=W.DWORD();k.K32EnumProcessModules(p.handle,mods,C.sizeof(mods),C.byref(needed));base=mods[0]
assert k.DebugActiveProcess(a.pid),C.get_last_error();k.DebugSetProcessKillOnExit(False);rows=[];end=time.monotonic()+a.seconds
try:
 while time.monotonic()<end:
  event=C.create_string_buffer(256)
  if not k.WaitForDebugEvent(event,100):continue
  kind,pid,tid=struct.unpack_from('<III',event.raw);status=0x10002
  if kind==1:
   code,flags=struct.unpack_from('<II',event.raw,16);address=struct.unpack_from('<Q',event.raw,32)[0];status=0x10002 if code==0x80000003 else 0x80010001
   if code==0xc0000005:
    h=k.OpenThread(0x8|0x40,False,tid);raw=C.create_string_buffer(1250);pointer=(C.addressof(raw)+15)&~15;C.memset(pointer,0,1232);C.memmove(pointer+48,struct.pack('<I',0x100003),4);assert k.GetThreadContext(h,pointer);context=C.string_at(pointer,1232);rsp=struct.unpack_from('<Q',context,152)[0];row=dict(code=hex(code),address=hex(address),module_base=hex(base),offset=hex(address-base),first_chance=struct.unpack_from('<I',event.raw,168)[0],registers={n:hex(struct.unpack_from('<Q',context,off)[0]) for n,off in [('rax',120),('rcx',128),('rdx',136),('r8',184),('r9',192),('rsp',152),('rip',248)]})
    try:row['stack']=[hex(x)for x in struct.unpack('<64Q',p.read(rsp,512))]
    except OSError:pass
    rows.append(row);(a.folder/'fault-addresses.json').write_text(json.dumps(rows,indent=2));print(json.dumps(row),flush=True);k.CloseHandle(h)
  k.ContinueDebugEvent(pid,tid,status)
  if kind==5:break
finally:
 k.DebugActiveProcessStop(a.pid);p.close()
