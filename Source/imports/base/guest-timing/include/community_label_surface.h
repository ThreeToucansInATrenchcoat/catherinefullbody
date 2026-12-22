#pragma once
// Small BC1/2/3 patches for signs where the ink crosses a drawing.
// Called only at texture load, only for the affected blocks. All paint
// samples come from this texture in the player's own game data.
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstring>

namespace catherine::community::labels::surface {
struct Pixel {
    int r,g,b,a;
    static Pixel from565(unsigned n) {
        return {int((n>>11)*255+15)/31,int(((n>>5)&63)*255+31)/63,int((n&31)*255+15)/31,255};
    }
    static Pixel rgb(unsigned n){return {int(n>>16&255),int(n>>8&255),int(n&255),255};}
    uint16_t packed()const {
        return uint16_t(((r*31+127)/255<<11)|((g*63+127)/255<<5)|((b*31+127)/255));
    }
    int distance(Pixel p)const {
        return (r-p.r)*(r-p.r)+(g-p.g)*(g-p.g)+(b-p.b)*(b-p.b);
    }
    static Pixel mix(Pixel p,Pixel q,int n,int d) {
        auto lerp=[&](int x,int y){return ((d-n)*x+n*y+d/2)/d;};
        return {lerp(p.r,q.r),lerp(p.g,q.g),lerp(p.b,q.b),lerp(p.a,q.a)};
    }
    void paint(Pixel ink,float alpha) {
        int n=int(255.f*std::clamp(alpha,0.f,1.f)+.5f);
        if(!n)return;
        // Both texture and BC palette use straight alpha.
        int total=n+(a*(255-n)+127)/255;
        *this=mix(*this,ink,n,total);
        a=total;
    }
};
inline Pixel read(const uint8_t* block,unsigned type,int i) {
    auto c=block+(type==1?0:8);
    unsigned x=c[0]|(c[1]<<8),y=c[2]|(c[3]<<8);
    unsigned pi=(c[4+i/4]>>(2*(i%4)))&3;
    bool three=type==1 && x<=y;
    Pixel lo=Pixel::from565(x),hi=Pixel::from565(y);
    Pixel p=pi==0?lo:pi==1?hi:Pixel::mix(lo,hi,pi-1,three?2:3);
    if(type==1){if(three&&pi==3)p={0,0,0,0};}
    else if(type==3)p.a=17*((block[i/2]>>(4*(i%2)))&15);
    else {
        uint64_t bits;std::memcpy(&bits,block,8);
        unsigned index=unsigned((bits>>(16+3*i))&7);
        int a=block[0],b=block[1];
        if(index<2)p.a=block[index];
        else if(a<=b&&index>=6)p.a=index==7?255:0;
        else {
            int d=a>b?7:5,j=int(index)-1;
            p.a=(a*(d-j)+b*j+d/2)/d;
        }
    }
    return p;
}
inline void write(uint8_t* block,unsigned type,const Pixel (&tile)[16]) {
    bool cutout=false;
    uint64_t bits=type==5?255:0;
    int best=-1;uint16_t x=0,y=0;
    for(int i=0;i<16;++i) {
        const auto p=tile[i];
        if(type==5) {
            unsigned v=unsigned((p.a*7+127)/255);
            bits|=uint64_t(v==7?0:v==0?1:8-v)<<(16+3*i);
        } else if(type==3)bits|=uint64_t((p.a+8)/17)<<(4*i);
        else if(p.a<128)cutout=true;
        if(p.a<(type==1?128:2))continue;
        for(int j=0;j<=i;++j) {
            if(tile[j].a<(type==1?128:2))continue;
            int spread=p.distance(tile[j]);
            if(spread>best){best=spread;x=p.packed();y=tile[j].packed();}
        }
    }
    if(type!=1){std::memcpy(block,&bits,8);block+=8;}
    if(cutout?x>y:x<y)std::swap(x,y);
    Pixel a=Pixel::from565(x),b=Pixel::from565(y);
    const Pixel palette[]={a,b,Pixel::mix(a,b,1,cutout?2:3),Pixel::mix(a,b,2,3)};
    uint32_t indices=0;
    for(int i=0;i<16;++i){
        unsigned id=0;
        if(cutout&&tile[i].a<128)id=3;
        else {
            int nearest=tile[i].distance(a);
            for(unsigned j=1;j<(cutout?3u:4u);++j) {
                int d=tile[i].distance(palette[j]);
                if(d<nearest){id=j;nearest=d;}
            }
        }
        indices|=id<<(2*i);
    }
    std::memcpy(block,&x,2);std::memcpy(block+2,&y,2);std::memcpy(block+4,&indices,4);
}

// Fill the strip between two lines using clean paint above or below it.
// Clamping all source coordinates here also covers the coarsest mip levels.
inline void restore(uint8_t* pixels,unsigned type,int width,int height,const uint8_t* cmd,
                    int x,int y,int w,int h,float scale) {
    auto u=[&](int i){return cmd[i]|(cmd[i+1]<<8);};
    const int mode=u(14)&31;
    const int sx=int(u(8)*scale+.5f),sy=int(u(10)*scale+.5f);
    const int stride=(width+3)/4,bytes=type==1?8:16;
    auto ptr=[&](int px,int py){return pixels+(size_t(py/4)*stride+px/4)*bytes;};
    auto at=[&](int px,int py) {
        px=std::clamp(px,0,width-1);py=std::clamp(py,0,height-1);
        return read(ptr(px,py),type,(py%4)*4+px%4);
    };
    auto edge=[&](int offset,int dx) {
        float t=(dx+.5f)/w;
        return scale*(int16_t(u(offset))*(1-t)+int16_t(u(offset+2))*t)/8;
    };
    for(int by=y&~3;by<y+h&&by<height;by+=4)
        for(int bx=x&~3;bx<x+w&&bx<width;bx+=4) {
            auto dst=ptr(bx,by);
            Pixel tile[16];bool changed=false;
            for(int k=0;k!=16;++k) {
                int dx=bx+k%4-x,dy=by+k/4-y;
                auto& p=tile[k];p=read(dst,type,k);
                if(dx<0||dx>=w||dy<0||dy>=h)continue;
                float cover=std::clamp((std::min)(float(dy+1),edge(20,dx))-
                                       (std::max)(float(dy),edge(16,dx)),0.f,1.f);
                if(cover<=0.f)continue;
                Pixel sample;
                if(mode&8) {
                    // Blend two mirrored border strips to carry the full
                    // light gradient across a scratched metal plaque.
                    int band=(std::max)(1,sy),j=dy%(2*band);
                    j=j<band?j:2*band-1-j;
                    sample=Pixel::mix(at(x+dx,y-1-j),at(x+dx,y+h+band-1-j),2*dy+1,2*h);
                } else if(mode&4)sample=at(sx,sy);
                else {
                    int j=mode&2?dy%(std::max)(1,int(8*scale)):dy;
                    sample=at(sx+(mode&16?-dx:dx),sy+(mode&1?-j:j));
                }
                p=Pixel::mix(p,sample,int(cover*255+.5f),255);
                changed=true;
            }
            if(changed)write(dst,type,tile);
        }
}
} // namespace catherine::community::labels::surface
