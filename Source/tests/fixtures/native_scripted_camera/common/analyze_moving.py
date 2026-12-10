from pathlib import Path
import struct,json,hashlib,argparse,collections
p=argparse.ArgumentParser();p.add_argument('--expect-fixed',action='store_true');args=p.parse_args();D=Path(__file__).parent;raw=(D/'moving-vectors.bin').read_bytes();assert len(raw)%216==0;groups=collections.defaultdict(list)
for frame,*w in struct.iter_unpack('<Q52I',raw):
 assert len(w)==52 and w[-1]==0
 groups[tuple(w[:3])].append({'frame':frame,'tick':w[3],'admitted':w[4],'p':w[5],'logical':w[6],'physical':w[7:10],'cells':w[10:13],'before':w[13:17],'after':w[17:21],'logicalwords':w[21:28],'matrix':w[28:44],'desired':w[44:51]})
counts=[]
for (profile,moving,rate),rows in groups.items():
 assert len(rows)==12
 assert all((b['frame']>>32)==(a['frame']>>32)+1 for a,b in zip(rows,rows[1:]))
 c={'profile':profile,'moving':bool(moving),'rate':rate,'rows':len(rows),'source_desired_changes':sum(a['desired']!=b['desired']for a,b in zip(rows,rows[1:])),'actual_default_changed310':sum(r['before']!=r['after']for r in rows),'admitted':sum(r['admitted']for r in rows),'positive_fraction':sum(bool(r['p']&0x7fffffff)for r in rows),'held_admitted':sum(r['admitted']and not r['tick']for r in rows),'held_matrix_changes':sum(not b['tick']and a['matrix']!=b['matrix']for a,b in zip(rows,rows[1:])),'held_source_words_changed':sum(not b['tick']and a['logicalwords']!=b['logicalwords']for a,b in zip(rows,rows[1:])),'cell_changes':sum(a['cells']!=b['cells']for a,b in zip(rows,rows[1:]))}
 assert c['held_source_words_changed']==0
 if profile==0 and moving and rate>30:
  assert c['source_desired_changes']==11 and c['admitted']==12
  if args.expect_fixed:assert c['positive_fraction']>0 and c['held_matrix_changes']>0
  else:assert c['positive_fraction']==0 and c['held_matrix_changes']==0
 counts.append(c)
result={'passed':True,'expect_fixed':args.expect_fixed,'wire_stride':216,'rows':len(raw)//216,'sha256':hashlib.sha256(raw).hexdigest(),'counts':counts,'limits':['controlledCPU/SDK Source pipeline; no live/GPU','ordinary tested request flags do not activate VT160 profile write','same Source-used current actor transform, no direct310 writes']}
(D/'moving-replay.json').write_text(json.dumps(result,indent=2)+'\n');print(json.dumps({'passed':True,'rows':result['rows'],'expect_fixed':args.expect_fixed}))
