#pragma once
// Small vector labels for lettering baked into legacy texture atlases.
// Geometry uses 2048 units per em. Positioning and shaping happen offline.
// At run time rasterize only the changed slots, keeping the original UVs.
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <map>
#include "community_label_surface.h"
#include <vector>

namespace catherine::community::labels {
struct Span {const uint8_t* data;unsigned size;};
using Alphabet=std::map<unsigned,Span>;
inline uint16_t u16(const uint8_t* p){return uint16_t(p[0]|unsigned(p[1])<<8);}
inline int s16(const uint8_t* p){return int16_t(u16(p));}
inline uint32_t u32(const uint8_t* p){return u16(p)|(uint32_t(u16(p+2))<<16);}
inline void store16(uint8_t* p,unsigned n){p[0]=uint8_t(n);p[1]=uint8_t(n>>8);}
inline bool valid_shape(Span s) {
    if(!s.size||s.size>65536)return false;
    for(size_t i=0;i<s.size;) {
        if(i+2>s.size)return false;
        const unsigned points=u16(s.data+i);
        i+=2;
        if(points<3||points*4>s.size-i)return false;
        for(unsigned j=0;j<points*2;++j)if(std::abs(s16(s.data+i+2*j))>16384)return false;
        i+=4*points;
    }
    return true;
}
inline bool valid_text(Span s,unsigned width,unsigned height,unsigned bytes,const Alphabet& glyphs) {
    if(width>8192||height>8192||s.size<4)return false;
    const unsigned type=s.data[0],levels=s.data[1];
    if(type==0) {
        if(width!=1320 || height!=472 || bytes!=width*height*4 || levels!=1)return false;
    } else if((type!=1&&type!=3&&type!=5)||!levels||levels>14||
       bytes!=((width+3)/4)*((height+3)/4)*(type==1?8u:16u))return false;
    size_t cells=0,edges=0;
    for(size_t i=4;i<s.size;) {
        if(i+24>s.size)return false;
        const auto* t=s.data+i;
        unsigned x=u16(t),y=u16(t+2),w=u16(t+4),h=u16(t+6),n=u16(t+12);
        if(x+w>width||y+h>height||!w||!h||w>4096||h>1024||n>512||
           u16(t+8)>16384||u16(t+10)>16384||i+24+6*n>s.size)return false;
        if(u16(t+14)&1024u) {
            if(!type || n || (u16(t+14)&~1055u))return false;
        }
        if(u16(t+14)&256u) {
            // Rebuild an obscured part of a sign from a clean piece of the
            // same atlas. No pixels from the original ship in the pack.
            const unsigned from_x=u16(t+8),from_y=u16(t+10);
            if(!type || n || (x|y|w|h|from_x|from_y)%4 || from_x+w>width || from_y+h>height)return false;
        }
        i+=24;
        cells+=size_t(w)*h;
        if(cells>size_t(width)*height*3)return false;
        for(unsigned j=0;j<n;++j){
            auto it=glyphs.find(u16(s.data+i));
            if(it==glyphs.end())return false;
            edges+=it->second.size/4;
            if(edges>1500000)return false;
            i+=6;
        }
    }
    return true;
}
struct Edge {float x,slope;int first,last,direction;};
struct Crossing {float x;int direction;};
struct Raster {
    std::vector<Edge> edges;
    std::vector<Crossing> line;
    std::vector<float> coverage;
    static constexpr int samples=4;
    void edge(float x0,float y0,float x1,float y1,int height) {
        if(y0==y1)return;
        const int dir=y1>y0?1:-1;
        if(dir<0){std::swap(x0,x1);std::swap(y0,y1);}
        int lo=(std::max)(0,int(std::ceil(y0*samples-.5f)));
        int hi=(std::min)(height*samples,int(std::ceil(y1*samples-.5f)));
        if(hi<=lo)return;
        const float slope=(x1-x0)/(y1-y0);
        edges.push_back({x0+((lo+.5f)/samples-y0)*slope,slope/samples,lo,hi,dir});
    }
    void shape(Span s,float x,float y,float sx,float sy,int height,int arc_width=0,bool ring=false) {
        // The difficulty stamp follows the curve around the circular seal.
        // Bend the whole baseline so joined letters and marks stay together.
        auto bend=[&](float& a,float& b) {
            if(!arc_width)return;
            // Rotate the incoming-mail text along the phone's round emblem.
            // Shape connected scripts before bending their outlines as a run.
            if(ring) {
                const float angle=2.68f*(a/arc_width-.5f);
                const float radius=.905f*height-b;
                a=arc_width*.5f+std::sin(angle)*radius;
                b=height*.5f-std::cos(angle)*radius;
                return;
            }
            const float radian=1.89f*a/arc_width-1.78f;
            const float radius=float(height)*1.1064f-b;
            a=float(arc_width)*.7548f+std::sin(radian)*radius;
            b=float(height)*.7713f-std::cos(radian)*radius;
        };
        for(unsigned pos=0;pos<s.size;){
            unsigned n=u16(s.data+pos);pos+=2;
            const auto* points=s.data+pos;
            float px=x+sx*s16(points+4*(n-1)),py=y+sy*s16(points+4*(n-1)+2);
            bend(px,py);
            for(unsigned j=0;j<n;++j) {
                float xx=x+sx*s16(points+4*j),yy=y+sy*s16(points+4*j+2);
                bend(xx,yy);
                edge(px,py,xx,yy,height);px=xx;py=yy;
            }
            pos+=4*n;
        }
    }
    void fill(int width,int height) {
        coverage.assign(size_t(width)*height,0.f);
        std::sort(edges.begin(),edges.end(),[](const Edge& a,const Edge& b){return a.first<b.first;});
        size_t start=0,end=0;
        for(int y=0;y<height*samples;++y){
            while(end<edges.size()&&edges[end].first<=y)++end;
            line.clear();
            for(size_t j=start;j<end;++j){
                Edge& e=edges[j];
                if(y>=e.last){std::swap(e,edges[start++]);continue;}
                line.push_back({e.x,e.direction});e.x+=e.slope;
            }
            std::sort(line.begin(),line.end(),[](const Crossing& a,const Crossing& b){return a.x<b.x;});
            int winding=0;float x=0;
            for(auto v:line){
                const float next=std::clamp(v.x,0.f,float(width));
                if(winding)for(int px=int(x);px<next;++px)
                    coverage[size_t(y/samples)*width+px]+=((std::min)(next,float(px+1))-(std::max)(x,float(px)))/samples;
                winding+=v.direction;x=next;
            }
        }
    }
    // One position program can be drawn either as ink or as a grid of
    // the animated phone sprites. It always uses the same shaped outlines.
    void word(const uint8_t* cmd,float scale,int w,int h,const Alphabet& glyphs) {
        float sx=scale*u16(cmd+8)/(8.f*2048.f),sy=scale*u16(cmd+10)/(8.f*2048.f);
        const auto flags=u16(cmd+14);
        const bool ring=(flags&512)!=0;
        edges.clear();
        for(unsigned i=0;i<u16(cmd+12);++i){
            const auto* cursor=cmd+24+6*i;
            auto it=glyphs.find(u16(cursor));
            if(it!=glyphs.end())shape(it->second,scale*s16(cursor+2)/8.f,scale*s16(cursor+4)/8.f,sx,sy,h,(ring||(flags&128))?w:0,ring);
        }
        fill(w,h);
        if(ring) {
            // Repeat the same arc on the opposite side without storing
            // or tessellating a second copy of the word.
            for(size_t i=0;i<coverage.size()/2;++i) {
                auto& a=coverage[i];
                auto& b=coverage[coverage.size()-1-i];
                a=b=(std::max)(a,b);
            }
        }
    }
    // Transparent word sprites go directly into the renderer's RGBA sheet.
    // Re-rasterize the paths at the target size rather than enlarging a
    // compressed sprite. Keep RGB under transparent pixels for bilinear taps.
    void word_rgba(const Alphabet& glyphs,const uint8_t* cmd,unsigned scale,
                   uint8_t* pixels,unsigned stride) {
        const int w=int(scale*u16(cmd+4)),h=int(scale*u16(cmd+6));
        word(cmd,float(scale),w,h,glyphs);
        const unsigned ink=u32(cmd+16),paper=u32(cmd+20),flags=u16(cmd+14);
        const int r=(flags&1)?int(scale*(1+((flags>>1)&3))):0;
        // Two one-dimensional max filters reproduce the original outline
        // thickness without a quadratic search for each pixel.
        std::vector<float> cols;
        if(r) {
            cols.resize(coverage.size());
            for(int y=0;y<h;++y)for(int x=0;x<w;++x){
                float v=0;
                for(int i=(std::max)(0,x-r);i<=(std::min)(w-1,x+r);++i)
                    v=(std::max)(v,coverage[size_t(y)*w+i]);
                cols[size_t(y)*w+x]=v;
            }
        }
        for(int y=0;y<h;++y)for(int x=0;x<w;++x) {
            const float fill=std::clamp(coverage[size_t(y)*w+x],0.f,1.f);
            float a=fill;
            if(r)for(int j=(std::max)(0,y-r);j<=(std::min)(h-1,y+r);++j)
                a=(std::max)(a,cols[size_t(j)*w+x]);
            a=(std::min)(a,1.f);
            auto* p=pixels+4*(size_t(y)*stride+x);
            const float mix=r?(a>0?fill/a:0.f):1.f;
            for(unsigned c=0;c<3;++c){
                const unsigned shift=16-8*c;
                p[c]=uint8_t(float((ink>>shift)&255)*mix+float((paper>>shift)&255)*(1.f-mix)+.5f);
            }
            p[3]=uint8_t(a*float(ink>>24)+.5f);
        }
    }
    static unsigned rgb565(uint32_t color){
        return ((color>>8)&0xf800)|((color>>5)&0x7e0)|((color>>3)&0x1f);
    }
    // A few signs are painted directly on a panel. Estimate the local paint
    // colour from the player's BC endpoints, skipping untouched blocks. This
    // keeps the native gradient and texture without packaging a clean plate.
    static bool sample_background(const uint8_t* block,unsigned type,uint32_t reference,unsigned& background) {
        const uint8_t* colors=block+(type==1?0:8);
        unsigned best=65535;bool clean=true;
        for(int i=0;i!=2;++i) {
            const unsigned c=u16(colors+2*i);
            const int dr=int((reference>>16)&255)-int(((c>>11)*255+15)/31);
            const int dg=int((reference>>8)&255)-int((((c>>5)&63)*255+31)/63);
            const int db=int(reference&255)-int(((c&31)*255+15)/31);
            const unsigned distance=unsigned(dr*dr+dg*dg+db*db);
            if(distance>=1800)clean=false;
            if(distance<best && distance<2400) {best=distance;background=c;}
        }
        return clean;
    }
    // All lettering in one run has a single ink colour. In transparent slots
    // BC3 keeps eight coverage levels; opaque cutouts use the colour palette.
    void block(uint8_t* dst,unsigned type,int tx,int ty,int w,int h,uint32_t ink,uint32_t paper,unsigned effects){
        const unsigned fg=rgb565(ink);
        unsigned bg=rgb565(paper);
        // The status boards are angled. Leave the original barbed wire alone.
        if((effects&16) && std::abs((ty+2-h*.5f)+.071f*(tx+2-w*.5f))>h*.303f)return;
        // The tiny tutorial signs share an atlas with the surrounding scene.
        // Retain the unlettered wood, nails and irregular edges of each board.
        // Reusing BC endpoints on a dark, flat sign can leave a ghost of
        // a light letter. Repaint the interior, leaving its border untouched.
        if(effects&16)effects&=~8u;
        bool skip=(effects&64)!=0;
        if((effects&32) && (paper>>24)!=0) {
            const uint8_t* colors=dst+(type==1?0:8);
            skip=true;
            for(int i=0;i<2;++i){
                const auto c=u16(colors+2*i);
                int r=c>>11,g=(c>>6)&31,b=c&31;
                if(r>g+4 && r>b+3 && g<16)skip=false;
            }
        }
        if(skip || ((effects&8) && (paper>>24)!=0 && sample_background(dst,type,paper,bg))) {
            bool marked=(effects&65)==65;
            for(int y=(std::max)(ty,0);y<(std::min)(ty+4,h)&&!marked;++y)
                for(int x=(std::max)(tx,0);x<(std::min)(tx+4,w);++x)
                    if(coverage[size_t(y)*w+x]>.001f){marked=true;break;}
            if(!marked)return;
        }
        const bool overlay=(effects&64)!=0;
        surface::Pixel tile[16];
        bool touched=false;
        const bool opaque=(paper>>24)!=0 || type==1;
        const bool outline=(effects&1)!=0 && !opaque;
        uint64_t alpha=0;uint32_t color=0;
        for(int n=0;n<16;++n){
            int x=tx+n%4,y=ty+n/4;float v=0.f,border=0.f;
            if(x>=0&&x<w&&y>=0&&y<h){
                v=std::clamp(coverage[size_t(y)*w+x],0.f,1.f);
                if(outline){
                    const int r=1+int((effects>>1)&3);
                    for(int j=(std::max)(0,y-r);j<=(std::min)(h-1,y+r);++j)
                        for(int i=(std::max)(0,x-r);i<=(std::min)(w-1,x+r);++i)
                        {
                            float v1=coverage[size_t(j)*w+i];
                            if(overlay) {
                                const int d=(x-i)*(x-i)+(y-j)*(y-j);
                                const float fade=(std::max)(0.f,1.f-d/float((r+1)*(r+1)));
                                v1*=fade*fade;
                            }
                            border=(std::max)(border,v1);
                        }
                    border=std::clamp(border,0.f,1.f);
                }
            }
            if(overlay) {
                auto& p=tile[n];p=surface::read(dst,type,n);
                if(outline && border>0.f)p.paint(surface::Pixel::rgb(paper),border);
                if(v>0.f)p.paint(surface::Pixel::rgb(ink),v);
                touched|=border>0.f||v>0.f;
                continue;
            }
            float a=opaque?1.f:(std::max)(v,border)*((ink>>24)/255.f);
            if(type==5) {
                unsigned level=unsigned(a*7.f+.5f);
                alpha|=uint64_t(level==0?1:level==7?0:8-level)<<(3*n);
            } else if(type==3)alpha|=uint64_t(a*15.f+.5f)<<(4*n);
            if(opaque||outline){
                unsigned intensity=unsigned((outline&&a>0?std::clamp(v/a,0.f,1.f):v)*3.f+.5f);
                if(fg<bg)intensity=3-intensity;
                color|=(intensity==3?0u:intensity==0?1u:4-intensity)<<(n*2);
            }
        }
        if(overlay) {
            if(touched)surface::write(dst,type,tile);
            return;
        }
        if(type!=1) {
            if(type==5)alpha=(alpha<<16)|255;
            std::memcpy(dst,&alpha,8);dst+=8;
        }
        store16(dst,(std::max)(fg,bg));store16(dst+2,opaque||outline?(std::min)(fg,bg):fg);
        std::memcpy(dst+4,&color,4);
    }
    void draw(const Alphabet& glyphs,Span program,uint8_t* pixels,size_t bytes,unsigned width,unsigned height) {
        const unsigned type=program.data[0],block_bytes=type==1?8:16;
        // Preserve the HD board and redraw only its type, using the same
        // glyph and layout commands as the game's block-compressed artwork.
        if(type==0){
            if(width!=1320 || height!=472 || bytes<size_t(width)*height*4)return;
            for(int x=258;x<1080;++x){
                const int start=188-int(.078f*x),stop=371-int(.048f*x);
                for(int y=start;y<stop;++y){
                    auto* rgba=pixels+(size_t(y)*width+x)*4;
                    if(rgba[0]>36 || rgba[0]<24) {
                        const int sample=212+(x%40);
                        const int line=std::clamp(y,188,350);
                        std::memcpy(rgba,pixels+(size_t(line)*width+sample)*4,4);
                    }
                }
            }
        }
        for(unsigned level=0;level<program.data[1];level++){
            const unsigned stride=(width+3)/4,rows=(height+3)/4;
            const size_t need=type?size_t(stride)*rows*block_bytes:size_t(width)*height*4;
            if(need>bytes)break;
            const float scale=1.f/float(1u<<level);
            for(unsigned pos=4;pos<program.size;){
                const auto* cmd=program.data+pos;
                int x=int(u16(cmd)*scale+.5f),y=int(u16(cmd+2)*scale+.5f);
                int w=(std::max)(1,int(u16(cmd+4)*scale+.5f)),h=(std::max)(1,int(u16(cmd+6)*scale+.5f));
                unsigned n=u16(cmd+12),flags=u16(cmd+14),ink=u32(cmd+16),paper=u32(cmd+20);
                pos+=24+6*n;
                if((flags&1024) && type!=0) {
                    surface::restore(pixels,type,int(width),int(height),cmd,x,y,w,h,scale);
                    continue;
                }
                if((flags&256) && type!=0) {
                    const unsigned sx=unsigned(u16(cmd+8)*scale+.5f)/4, sy=unsigned(u16(cmd+10)*scale+.5f)/4;
                    const unsigned dx=x/4,dy=y/4;
                    if((std::max)(sx,dx)>=stride || (std::max)(sy,dy)>=rows)continue;
                    const unsigned columns=(std::min)(unsigned(w+3)/4,stride-(std::max)(sx,dx));
                    const unsigned lines=(std::min)(unsigned(h+3)/4,rows-(std::max)(sy,dy));
                    for(unsigned j=0;j<lines;++j) {
                        const unsigned r=sy<dy?lines-1-j:j;
                        std::memmove(pixels+((dy+r)*size_t(stride)+dx)*block_bytes,
                            pixels+((sy+r)*size_t(stride)+sx)*block_bytes,columns*block_bytes);
                    }
                    continue;
                }
                word(cmd,scale,w,h,glyphs);
                if(type==0){
                    for(int dy=0;dy<h;++dy)for(int dx=0;dx<w;++dx){
                        float v=std::clamp(coverage[size_t(dy)*w+dx],0.f,1.f);
                        if(v<=0.f)continue;
                        auto* p=pixels+(size_t(y+dy)*width+x+dx)*4;
                        for(unsigned c=0;c<3;++c)p[c]=uint8_t(p[c]*(1.f-v)+float(ink>>(16-8*c)&255)*v+.5f);
                    }
                    continue;
                }
                for(int by=y/4;by*4<y+h&&unsigned(by)<rows;++by)
                    for(int bx=x/4;bx*4<x+w&&unsigned(bx)<stride;++bx)
                        block(pixels+(size_t(by)*stride+bx)*block_bytes,type,bx*4-x,by*4-y,w,h,ink,paper,flags);
            }
            pixels+=need;bytes-=need;width=(std::max)(1u,width>>1);height=(std::max)(1u,height>>1);
        }
    }
};
} // namespace catherine::community::labels
