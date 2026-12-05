"""Keep actual face/horn correction while excluding door and lighting geometry."""
from pathlib import Path
import json,subprocess
R=Path(__file__).resolve().parents[2];D=R/'Build/boss-door-head/geometry-test';D.mkdir(parents=True,exist_ok=True)
s=(R/'Source/imports/graphics/src/nvn/character_pose_coherence.h').read_text().replace('class CharacterPoseCoherence {','class CharacterPoseCoherence {\npublic:')
(D/'coherence_under_test.h').write_text(s)
code=r'''#include "head_attachment_geometry.h"
#include "coherence_under_test.h"
#include <cassert>
#include <cstdio>
#include <limits>
using namespace catherine::visual;
static void identity(float* m,float x=0){for(unsigned i=0;i<16;++i)m[i]=0;m[0]=m[5]=m[10]=m[15]=1;m[3]=x;}
static void seed(CharacterPoseCoherence& c){c.active=true;c.actors.emplace_back(new CharacterPoseCoherence::Actor{});auto& a=*c.actors[0];a.id=1;a.frame=1;a.head_valid=true;identity(a.raw.data());identity(a.raw.data()+19*16,2);identity(a.rendered.data()+19*16,1);assert(inverse_affine(a.raw.data()+19*16,a.head_inverse.data()));multiply_affine(a.rendered.data()+19*16,a.head_inverse.data(),a.head_delta.data());}
static unsigned checks=0;
static void bounds(float lx,float ly,float lz,float hx,float hy,float hz,unsigned stride,bool expected){
 std::vector<uint8_t> vertices(stride*2);float lo[]={lx,ly,lz},hi[]={hx,hy,hz};memcpy(vertices.data(),lo,12);memcpy(vertices.data()+stride,hi,12);
 assert(head_attachment_geometry(vertices.data(),vertices.size(),stride)==expected);++checks;
 HeadAttachmentGeometryCache cache;
 for(unsigned key=1;key<1025;++key){assert(cache.candidate(key,vertices.data(),vertices.size(),stride)==expected);assert(cache.candidate(key,vertices.data(),vertices.size(),stride)==expected);checks+=2;}
 CharacterPoseCoherence old,guarded;seed(old);seed(guarded);float model[16];identity(model);
 auto* original=old.head_model((uint8_t*)model,1,0x1bf000000ull,123);
 assert(original); // Reproduces why world-origin scenery used to inherit head movement.
 auto* result=expected?guarded.head_model((uint8_t*)model,1,0x1bf000000ull,123):nullptr;
 if(expected)assert(result&&memcmp(result,original,64)==0);else assert(!result);++checks;
}
int main(){
 // Measured native face, eye, hair and horn bounds; large bind rotations remain
 // handled by the unchanged CharacterPoseCoherence implementation.
 bounds(-11.677428f,-13.496864f,-15.048970f,11.677432f,13.340028f,13.378992f,24,true);
 bounds(-18.089298f,-8.634249f,-1.216299f,18.089298f,6.092577f,14.56225f,24,true);
 bounds(-8.782558f,-8.181369f,-10.363597f,8.782871f,10.308373f,5.600222f,32,true);
 bounds(-7.792067f,-4.781832f,-10.243962f,7.803071f,10.196088f,5.738900f,32,true);
 // The boss-door ornament and lighting quad caught in the native trace.
 bounds(-26.18313f,-13.342217f,-65.641624f,26.18313f,10.046052f,31.522457f,36,false);
 bounds(-250,-250,0,250,250,0,36,false);
 // A small ornament far from the authored head origin is scenery too.
 bounds(0,180,0,10,190,10,24,false);
 bounds(-32,-32,-32,32,32,32,24,true);
 bounds(-33,0,0,33,0,0,24,false);
 uint8_t bytes[32]={};assert(!head_attachment_geometry(nullptr,24,24));assert(!head_attachment_geometry(bytes,24,8));assert(!head_attachment_geometry(bytes,23,24));assert(!head_attachment_geometry(bytes,25,24));checks+=4;
 float bad=std::numeric_limits<float>::quiet_NaN();memcpy(bytes,&bad,4);assert(!head_attachment_geometry(bytes,24,24));++checks;
 printf("%u actual-source head geometry and attachment cases passed.\n",checks);
}
'''
(D/'test.cpp').write_text(code)
compiler=json.loads((R/'Source/build-manifest.json').read_text())['compiler'];exe=D/'test.exe'
subprocess.run([compiler,'-std=c++20','-O2','-D_CRT_SECURE_NO_WARNINGS','-I'+str(R/'Source/imports/graphics/src/nvn'),str(D/'test.cpp'),'-o',str(exe)],check=True);subprocess.run([str(exe)],check=True)
assert 'head_geometry&&!(qa_options&1u)' in (R/'Source/native-renderer/puzzle_transform88.inc').read_text()
assert 'head_geometry.candidate(geometry,vertices,vertex_size,stride)' in (R/'Source/native-renderer/inactive_c3.inc').read_text()
