static CatherineScriptedCameraFrame last_decision;static unsigned last_admitted,private_cpu_checks,matrix_sink_checks;
extern "C" unsigned scripted_real_finish(const Cpu*,CatherineScriptedCameraFrame*);
extern "C" unsigned catherine_scripted_boss_camera_finish(const Cpu*c,CatherineScriptedCameraFrame*f){Cpu before=*c;unsigned mx=__builtin_ia32_stmxcsr();unsigned result=scripted_real_finish(c,f);assert(!memcmp(&before,c,sizeof before));assert(__builtin_ia32_stmxcsr()==mx);++private_cpu_checks;last_admitted=result;last_decision=*f;return result;}
extern "C" void scripted_fixture_evaluate(const Cpu*,const uint32_t*,const uint32_t*,const uint32_t*,uint32_t,float,uint32_t*);
