"""Exercise the shipped boss-camera sampler with the real 30 Hz/render clock."""
from pathlib import Path
import json,subprocess

ROOT=Path(__file__).resolve().parents[2]
CAMERA=ROOT/'Source/imports/timing-audit/frame-advance-audit-2026-11-20/boss-camera-presentation-proposal-1795286701673929800'
CLOCK=ROOT/'Source/imports/timing-audit/boss-cadence-evidence/practical-rocket-camera-interpolation-release'
code=r'''
#include <assert.h>
#include <stdio.h>
#include "boss_camera_presentation.h"
static unsigned high=1;
int catherine_high_refresh_active(void){return high;}
/* Exercise the authored presentation fallback in this comparison fixture. */
int catherine_native_walk_sample(void){return 0;}
#include "timing-ticks.c"
static CatherineBossCameraKey key(unsigned layout){
    return (CatherineBossCameraKey){.owner=1,.component=2,.stage=3,
        .vptr=0x7000ac2220ull,.generation=1,.stage_id=2,.floor=3,.layout=layout};
}
static uint64_t clock_at(unsigned epoch,float fraction){
    uint32_t b;memcpy(&b,&fraction,4);return ((uint64_t)epoch<<32)|b|0x80000000u;
}
static void row_at(uint32_t row[6],float x){
    float f[6]={x,10.f,-20.f,x,0.f,0.f};memcpy(row,f,sizeof f);
}
static void cadence(unsigned layout,unsigned fps){
    CatherineBossCameraPresentation s={0};CatherineBossCameraKey k=key(layout);
    uint32_t dt;float delta=1.f/fps;memcpy(&dt,&delta,4);
    high=0;catherine_timing_publish(0);high=fps>30;
    float raw=0,previous=-1;unsigned changes=0;
    for(unsigned frame=0;frame<fps;++frame){
        catherine_timing_publish(dt);if(catherine_timing_tick())raw+=1.f;
        uint32_t row[6];row_at(row,raw);
        int sampled=catherine_boss_camera_sample(&s,&k,catherine_camera_render_clock(),high,0,0x10,750.f,row);
        if(sampled!=(fps>30)){
            fprintf(stderr,"layout %u at %u FPS: sampler accepted=%d\n",layout,fps,sampled);exit(2);
        }
        float x;memcpy(&x,row,4);assert(isfinite(x));
        if(frame>fps/4){assert(x>=previous);if(x>previous)++changes;}
        if(sampled)assert(x>=raw-1.001f&&x<=raw);
        previous=x;
    }
    // A moving controller camera must produce intermediate render positions,
    // not merely 30 repeated authored poses per second.
    assert(changes>fps/2);
}
static void boundaries(void){
    uint32_t row[6];CatherineBossCameraPresentation s={0};CatherineBossCameraKey k=key(4);
    row_at(row,0);assert(catherine_boss_camera_sample(&s,&k,clock_at(1,0),1,0,0x10,750,row));
    row_at(row,1);assert(catherine_boss_camera_sample(&s,&k,clock_at(2,.5f),1,0,0x10,750,row));
    float x;memcpy(&x,row,4);assert(x==.5f);
    uint32_t same[6];row_at(same,1);assert(catherine_boss_camera_sample(&s,&k,clock_at(2,.5f),1,0,0x10,750,same));assert(!memcmp(row,same,sizeof row));
    // New owners, mode changes, large jumps and skipped ticks seed fresh history.
    k.owner=4;row_at(row,40);assert(catherine_boss_camera_sample(&s,&k,clock_at(2,.75f),1,0,0x10,750,row));memcpy(&x,row,4);assert(x==40);
    k.mode=3;row_at(row,50);assert(catherine_boss_camera_sample(&s,&k,clock_at(3,.5f),1,0,0x10,750,row));memcpy(&x,row,4);assert(x==50);
    row_at(row,5000);assert(catherine_boss_camera_sample(&s,&k,clock_at(4,.5f),1,0,0x10,750,row));memcpy(&x,row,4);assert(x==5000);
    row_at(row,5001);assert(catherine_boss_camera_sample(&s,&k,clock_at(8,.5f),1,0,0x10,750,row));memcpy(&x,row,4);assert(x==5001);
    for(unsigned layout=0;layout<7;++layout)if(!layout||layout>4){
        k=key(layout);row_at(row,1);assert(!catherine_boss_camera_sample(&s,&k,clock_at(9,.5f),1,0,0x10,750,row));assert(!s.valid);
    }
    k=key(1);row_at(row,1);assert(!catherine_boss_camera_sample(&s,&k,clock_at(10,.5f),1,0,0x30,750,row));
    row_at(row,1);assert(!catherine_boss_camera_sample(&s,&k,clock_at(10,.5f),1,1,0x10,750,row));
    k.vptr=99;row_at(row,1);assert(!catherine_boss_camera_sample(&s,&k,clock_at(10,.5f),1,0,0x10,750,row));
    k=key(1);k.floor=1;row_at(row,1);assert(!catherine_boss_camera_sample(&s,&k,clock_at(10,.5f),1,0,0x10,750,row));
}
int main(void){
    for(unsigned layout=1;layout<=4;++layout)for(unsigned fps=30;fps<=240;fps*=2)cadence(layout,fps);
    boundaries();puts("Boss camera: Xbox, PS5, Switch and PS4 at 30/60/120/240 FPS, ownership and camera-cut guards passed.");
}
'''
out=ROOT/'Build/boss-camera-test';out.mkdir(exist_ok=True)
fixture=out/'camera.c';fixture.write_text(code,encoding='utf-8');exe=out/'camera.exe'
compiler=json.loads((ROOT/'Source/build-manifest.json').read_text())['compiler']
subprocess.run([compiler,'-O2','-I'+str(CAMERA),'-I'+str(CLOCK),str(fixture),'-o',str(exe)],check=True)
subprocess.run([str(exe)],check=True)
