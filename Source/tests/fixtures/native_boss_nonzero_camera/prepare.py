from pathlib import Path
import re,json
D=Path(__file__).parent
base=(D/'base.cpp').read_text()
base=base.replace('static unsigned char* mem(uint64_t p){','static bool common_backend=false;static unsigned char* common_memory(uint64_t);static void common_virtual(Cpu*);\nstatic unsigned char* mem(uint64_t p){if(common_backend){auto*q=common_memory(p);if(q)return q;}')
base=base.replace('void rt_dispatch(Cpu*c){','void rt_dispatch(Cpu*c){if(common_backend){common_virtual(c);return;}')
base=base.replace('actor[0x800]','actor[0x8a00]').replace('stage[0x500]','stage[0x800]')
start=base.index('void f_700008b170(Cpu*c)');end=base.index('\n',start);base=base[:start]+(D/'8b170.source.c').read_text()+base[end:]
base=base.replace('#include \"simd.h\"','#include \"simd.h\"\nvoid f_70002e8b30(Cpu*);',1)
base=base.replace('static float action_clip;', 'static float action_clip;static unsigned action_finished;')
base=base.replace('c->x[0]=0;return;}ledger.push_back(0xfcc0ull)', 'c->x[0]=action_finished;return;}ledger.push_back(0xfcc0ull)')
start=base.index('void f_700019bed0(Cpu*c)');end=base.index('\n',start);base=base[:start]+(D/'19bed0.source.c').read_text()+base[end:]
base=re.sub(r'void f_70001bfc90\(Cpu\*c\)\{[^\n]+\}', 'void f_70001bfc90(Cpu*);',base)
base=base.replace('static bool action_backend;', 'static uint32_t*nz_clip_elapsed_bits;static bool action_backend;')
base=base.replace('void f_70001bfb30(Cpu*c){ledger.push_back(100);c->x[0]=1;}', 'void f_70001bfb30(Cpu*c){action_record(c,0x70001bfb30ull);if(nz_clip_elapsed_bits)*nz_clip_elapsed_bits=0;ledger.push_back(100);c->x[0]=1;}')
base=re.sub(r'void f_700008a870\(Cpu\*c\)\{[^\n]+\}', 'void f_700008a870(Cpu*);',base)
base=re.sub(r'void f_700008aa10\(Cpu\*c\)\{[^\n]+\}', 'void f_700008aa10(Cpu*);',base)
base=base.replace('#define ST32(p,v) (*(uint32_t*)mem(p)=(uint32_t)(v))', 'struct NZStore{unsigned profile,line,value;};static unsigned nz_active_producer;static std::vector<NZStore>nz_stores;static void nz_store32(uint64_t p,uint32_t v,unsigned line){*(uint32_t*)mem(p)=v;if(nz_active_producer&&p==(uintptr_t)boss+0x1a8&&(v==1||v==13))nz_stores.push_back({nz_active_producer,line,v});}\n#define ST32(p,v) nz_store32(p,(uint32_t)(v),__LINE__)')
base=base.replace('int main(', 'int frozen_baseline_main(',1)
# Keep action-mode leaf reset baseline separate from common-reset trial.
names=['22a650','8a870','8aa10','187700','1877d0','03e360','24f960','1a47d0','24f8a0','170500', '171520', '1740b0', '177260', '17b340', '17c310', '17ec70', '17fc70', '180230', '183410', '183a40', '1856e0', '16fc60', '1729a0', '175a20', '17aac0', '17e3b0', '181d30', '185660', '197220', '1bfc90', '89540', '2e71d0', '2af320', '2ad730']+['195df0','188f20','18bc90','191180','188c20','18b920','190dc0','18b160','18d860','1937b0','19bda0','138b60','138650','154d10','03e370','03e480','03e650']
bodies='\n'.join((D/(n+'.source.c')).read_text()for n in names)
orig=(D/'196010.authored.c').read_text().replace('void f_7000196010(','void common_original(',1)
trial=(D/'196010.source.c').read_text().replace('void f_7000196010(','void common_trial(',1)
leafs='\n'.join((D/(n+suffix+'.c')).read_text().replace('void f_7000'+n+'(', 'void action4_'+flavor+'_'+n+'(',1) for n in ['189880','18c190'] for suffix,flavor in [('.source','original'),('.candidate','candidate')])
allcode=base+bodies+orig+trial+leafs
existing=set(re.findall(r'void (f_7000[a-f0-9]+)\(Cpu\s*\*',allcode))
needed=set(re.findall(r'\b(f_7000[a-f0-9]+)\(c\)',bodies+orig+leafs))
wrappers={'f_7000196010','f_7000196850','f_7000188fa0','f_700018a880','f_700018bd10','f_700018d1d0','f_7000192dd0','f_7000189880','f_700018c190'}
missing=needed-existing-wrappers
protos='\n'.join('void '+n+'(Cpu*);'for n in sorted(needed|wrappers|{'f_7000'+n for n in names}))+'\nvoid action4_original_189880(Cpu*);void action4_candidate_189880(Cpu*);void action4_original_18c190(Cpu*);void action4_candidate_18c190(Cpu*);\nvoid common_original(Cpu*);void common_trial(Cpu*);\n'
# Definitions live after the inherited fixture declarations. Unknown service calls abort,
# except the named bounded leaf transports declared explicitly in common_services.cpp.
services='extern \"C\" void sdkqa_bind(const Cpu*,uint64_t);\n'+(D/'common_services.cpp').read_text()
defined=set(re.findall(r'void (f_7000[a-f0-9]+)\(',services))
for n in sorted(missing-defined):services+='\nvoid '+n+'(Cpu*){fputs("UNSUPPORTED '+n+'\\n",stderr);abort();}\n'
(D/'unexecuted-services.json').write_text(json.dumps(sorted(missing-defined),indent=2))
# Add declarations immediately before original callback definitions, after Cpu exists.
base=base.replace('static bool common_backend=false;',protos+'\nstatic bool common_backend=false;',1)
(D/'common.cpp').write_text(base+'\n'+services+'\n'+bodies+'\n'+leafs+'\n'+orig+'\n'+trial+'\n'+(D/'common_cases.cpp').read_text().replace('int main(){','void prior_common_main(){')+'\n'+(D/'action4_cases.cpp').read_text().replace('int main(int argc,char**argv){','int action4_saved_main(int argc,char**argv){')+'\n'+(D/'generic_cases.cpp').read_text())
print('Prepared only; no compiler or executable launched.')
