"""Named symbols and virtual controller for a private game QA session."""
import ctypes as C
import re
import struct
import math
from functools import lru_cache
import ultrawide_game_check as q

class NativeProbe(q.Probe):
    def __init__(self,session):
        super().__init__(session.state['pid'],session.folder/'Catherine.map')
        self.pad=q.Pad(session.state['pid'])
        self.text=(session.folder/'Catherine.map').read_text()
        self.preferred=int(re.search(r'Preferred load address is ([0-9A-Fa-f]+)',self.text)[1],16)
        modules=(C.c_void_p*1024)();needed=C.c_ulong()
        assert q.k.K32EnumProcessModules(self.handle,modules,C.sizeof(modules),C.byref(needed))
        self.base=modules[0]
        self.writer=q.k.OpenProcess(0x438,False,session.state['pid']);assert self.writer
        q.k.WriteProcessMemory.argtypes=[C.c_void_p,C.c_void_p,C.c_void_p,C.c_size_t,C.POINTER(C.c_size_t)]

    @lru_cache(None)
    def symbol(self,name):
        line=next(l for l in self.text.splitlines()if ' '+name+' 'in l)
        return self.base+int(line.split()[2],16)-self.preferred

    def value(self,name,fmt='<Q'):
        return struct.unpack(fmt,self.read(self.symbol(name),struct.calcsize(fmt)))[0]

    def write(self,name,value,fmt='<Q'):
        data=struct.pack(fmt,*(value if isinstance(value,tuple)else(value,)))
        buf=C.create_string_buffer(data);n=C.c_size_t()
        assert q.k.WriteProcessMemory(self.writer,self.symbol(name),buf,len(data),C.byref(n))and n.value==len(data)

    def clip(self,model):
        try:
            ctrl=self.q(self.q(model+0x468)+0x70)
            slot=struct.unpack('<H',self.read(ctrl+0x66,2))[0]
            if slot>=4:return None
            index=struct.unpack('<H',self.read(ctrl+0x24+slot*16,2))[0]
            if index>=4096:return None
            elapsed=struct.unpack('<f',self.read(self.q(ctrl+8)+index*32+4,4))[0]
            if not math.isfinite(elapsed)or not 0<=elapsed<3600:return None
            return dict(id=struct.unpack('<I',self.read(ctrl+0x20,4))[0],elapsed=elapsed)
        except OSError:return None

    def input(self,buttons=0,lx=0,ly=0,rx=0,ry=0):
        C.memset(self.pad.data,0,40)
        C.memmove(self.pad.data,struct.pack('<QiiiiII',buttons,lx,ly,rx,ry,2,0),32)

    def close(self):
        self.input();self.pad.close();q.k.CloseHandle(self.writer);super().close()
