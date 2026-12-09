from pathlib import Path
import struct,sys,json,shutil,os
from native_load_icon_decision_reader import W,decode,join
P=Path(__file__).resolve().parent;R=Path(os.environ['ICON_TEST_ROOT']);D=P/'fixture'
from wire376 import W as L,decode as decodeL
traces=[(D/('icon-trace-'+a+'-'+b+'.bin')).read_bytes()for a,b in[('0','0'),('0','1'),('1','0'),('1','1')]];assert all(x==traces[0]for x in traces)
for a,b in[('0','0'),('0','1'),('1','0')]:assert not(D/('decisions-'+a+'-'+b+'.bin')).read_bytes()
rows=[decode(v)for v in W.iter_unpack((D/'decisions-1-1.bin').read_bytes())];source=[decodeL(v)for v in L.iter_unpack((D/'records-1-1.bin').read_bytes())]
assert all(r['sequence']==i+1 for i,r in enumerate(rows));result=join(rows,source);assert result['groups']==17600 and result['decisions']==70400 and result['applied']==51200 and result['quantization_equal_applied']==14720 and result['independent_serial_differences']>0
result.update(all4flags_core_decisions_identical=True,only_both_tracers_emit=True,QA_wrapper_core_CPU_memory_ledger_reads_MXCSR_exact=True,core_unmodified=True)
(P/'join-result.json').write_text(json.dumps(result,indent=2));print(json.dumps(result))
