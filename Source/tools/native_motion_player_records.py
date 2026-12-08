"""Read coherent before/after player records from a private Beta QA process."""
import struct
ROW=struct.Struct('<4Q8I9f3i')
CAPACITY=4096
assert ROW.size==112

def read_player_records(probe,after):
 for _ in range(4):
  sequence=probe.value('qa_native_player_motion_sequence')
  if sequence&1:continue
  end=probe.value('qa_native_player_motion_count')
  assert end>=after,'Player record counter reset during a live session'
  start=max(after,end-CAPACITY);raw=[];at=start
  while at<end:
   count=min(end-at,CAPACITY-at%CAPACITY)
   raw.append(probe.read(probe.symbol('qa_native_player_motion_records')+(at%CAPACITY)*ROW.size,count*ROW.size));at+=count
  if probe.value('qa_native_player_motion_sequence')!=sequence:continue
  rows=[]
  for index,v in enumerate(ROW.iter_unpack(b''.join(raw)),start+1):
   assert v[0]==index,('Incoherent player record',v[0],index)
   rows.append(dict(sequence=v[0],actor=hex(v[1]),model=hex(v[2]),frame=v[3],event=v[4],
    state=v[5]&0x7fffffff,raw_state=v[5],flags=v[6],action=v[7],age=v[8],steps=v[9],clip=dict(id=v[10],elapsed=v[19]),tick=v[11],
    position=v[12:15],velocity=v[15:18],fall_step=v[18],delta=v[20],grid=v[21:24]))
  return dict(after=end,missed=start-after,records=rows)
 return None
