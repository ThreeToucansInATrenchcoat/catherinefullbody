// Exact texture identities select original, vector-drawn PC controller help.
// All state is protected by the renderer's GPU mutex, like texture upload state.
#include "nvn_controller_art.h"
#include "pc_localization.h"
#include "controller_art_raster.h"
#include "controller_asset_images.h"
#include "controller_prompt_policy.h"
#include "nvn_shaders.h"
#include "platform.h"
#include "catherine_keyboard.h"
#include <array>
#include <filesystem>
#include <fstream>

namespace nx::nvn {
using namespace nx::vk;
namespace {
struct Identity {
    unsigned kind, w, h;
    const char *sha1;
    std::array<size_t, 4> sample;
    uint64_t quick;
};
const Identity identities[] = {
#include "controller_art_catalog.inc"
#include "controller_art_russian_catalog.inc"
};
constexpr uint8_t phone_ps_icons[4][32 * 32] = {
#include "controller_art_phone_ps.inc"
};
static constexpr uint8_t advanced_heading_alpha[280*80]={
#include "advanced_heading_alpha.inc"
};
static constexpr uint8_t audio_heading_alpha[280*80]={
#include "audio_heading_alpha.inc"
};
struct Stored {
    std::vector<uint8_t> original, replacement;
    uint64_t version = 0;
    GpuImage hd;
    uint64_t hd_version = 0;
    bool hd_failed = false;
};
std::array<Stored, std::size(identities)> stored;
struct Configuration {
    bool ps = false, keyboard = false;
    unsigned layout=0,tutorial_layout=0;
    std::array<uint16_t,catherine::kKeyboardBindings> keys=catherine::kDefaultKeyboard;
    std::array<unsigned, 16> physical{};
    uint64_t version = 0;
};
const Configuration &configuration() {
    // Called only while the renderer GPU mutex is held. One atomic map snapshot
    // prevents mixing mappings if settings are changed concurrently.
    static Configuration cached;
    static uint64_t previous_map = 0, previous_keys = 0;
    static bool initialized = false;
    uint64_t map = 0xfedcba9876543210ull;
    bool ps = false;
    auto layout=plat::active_input_layout();
#ifdef CATHERINE_HIGH_REFRESH_BUILD
    map = plat::controller_binding_map();
    layout=plat::prompt_input_layout();
    ps = layout==plat::InputLayout::PlayStation||layout==plat::InputLayout::PS4;
#endif
    const bool keyboard=plat::prompt_input_layout()==plat::InputLayout::KeyboardMouse;
    const uint64_t key_version=plat::keyboard_binding_version();
    const unsigned tutorial_layout=catherine::resolve_tutorial_layout(unsigned(plat::active_input_layout()));
    if (!initialized || map != previous_map || ps != cached.ps || unsigned(layout)!=cached.layout || tutorial_layout!=cached.tutorial_layout || keyboard != cached.keyboard || key_version != previous_keys) {
        cached.layout=unsigned(layout);
        cached.tutorial_layout=tutorial_layout;
        for(unsigned i=0;i<cached.keys.size();++i)cached.keys[i]=uint16_t(plat::keyboard_binding(i));
        previous_keys=key_version;cached.keyboard=keyboard;
        for (unsigned i = 0; i < cached.physical.size(); ++i)
            cached.physical[i] = unsigned((map >> (i * 4)) & 15);
        cached.ps = ps;
        ++cached.version;
        previous_map = map;
        initialized = true;
    }
    return cached;
}
bool supported(const GpuImage &image, size_t size) {
    if(!image.levels || image.levels>16)return false;
    size_t expected=0;
    for(unsigned level=0;level<image.levels;++level)
        expected+=size_t((std::max(1u,image.width>>level)+3)/4)*((std::max(1u,image.height>>level)+3)/4)*16;
    return image.layers == 1 && image.depth == 1 && !image.rendered && !image.storage &&
           (image.format == VK_FORMAT_BC3_UNORM_BLOCK || image.format == VK_FORMAT_BC3_SRGB_BLOCK) &&
           (size == expected || size == size_t(image.width)*image.height);
}
uint64_t quick(const uint8_t *bytes, const Identity &id) {
    uint64_t hash = 1469598103934665603ull;
    for (auto offset : id.sample)
        for (unsigned k = 0; k < 32; ++k)
            hash = (hash ^ bytes[offset + k]) * 1099511628211ull;
    return hash;
}
struct Patch {
    unsigned button;
    int x, y, w, h;
};
std::vector<Patch> patches(unsigned kind,bool keyboard) {
    std::vector<Patch> p;
    auto add = [&](unsigned b, int x, int y, int w, int h) { p.push_back({b, x, y, w, h}); };
    auto row = [&](int x, int y) {
        for (unsigned i = 0; i < 4; ++i)
            add(std::array<unsigned, 4>{0, 2, 3, 1}[i], x + 40 * i, y, 32, 32);
    };
    if (kind == 5) {
        add(6, 684, 464, 40, 24);
        add(6, 684, 512, 40, 24);
        add(10, 684, 352, 36, 40);
        add(10, 684, 404, 36, 36);
        add(2, 1384, 608, 52, 52);
        add(2, 1384, 680, 52, 52);
    }
    if (kind == 6) {
        add(3, 624, 136, 52, 56);
        add(2, 712, 184, 52, 56);
    }
    if (kind == 7) {
        row(488, 520);
        row(488, 564);
        add(7, 12, 360, 44, 24);
        add(7, 248, 280, 40, 24);
        add(10, 12, 400, 40, 36);
        add(10, 248, 324, 36, 36);
        add(0, 156, 400, 44, 48);
    }
    if (kind == 8) {
        unsigned b[] = {2, 1, 2, 1, 0, 2, 3, 1, 1, 2};
        int x[] = {4, 44, 80, 120, 156, 196, 236, 276, 316, 356};
        for (unsigned i = 0; i < 10; ++i)
            add(b[i], x[i], 140, 32, 32);
        add(3, 588, 112, 36, 36);
        add(0, 628, 112, 36, 36);
        add(0, 692, 260, 32, 32);
        add(0, 732, 260, 32, 32);
        add(3, 692, 300, 32, 32);
        add(3, 732, 300, 32, 32);
        add(0, 668, 424, 32, 32);
        add(0, 668, 464, 32, 32);
        add(2, 720, 364, 32, 32);
        add(2, 720, 412, 32, 32);
        add(10, 252, 344, 40, 40);
        add(10, 416, 344, 40, 40);
    }
    if (kind == 9) {
        // Fixed binding-page shortcuts; these cells are unused in every Config atlas.
        add(28,512,512,64,48);add(29,592,512,96,48);
        row(40, 180);
        row(40, 224);
        // Fixed direction art; these are not remappable Menu/View actions.
        add(16, 316, 632, 48, 44);
        add(17, 316, 676, 48, 44);
    }
    if(kind==19){
        // Ideal Voice has its own pair of face-button rows.
        for(unsigned row=0;row<2;++row)
            for(unsigned i=0;i<4;++i)
                // Logical Npad X is the top face: Switch X / Xbox Y / PS
                // Triangle, and default keyboard Z. Y is the left face.
                add(std::array<unsigned,4>{0,2,3,1}[i],6+42*i,824+42*row,32,32);
    }
    if (kind == 10) {
        row(556, 100);
        row(556, 144);
    }
    if (kind == 11) {
        // The phone has two platform rows of the same four face buttons.
        constexpr int x[] = {212, 252, 288, 328};
        constexpr unsigned top[] = {0, 2, 1, 3};
        constexpr unsigned bottom[] = {1, 0, 2, 3};
        for (unsigned i = 0; i < 4; ++i) {
            add(top[i], x[i], 0, 32, 32);
            add(bottom[i], x[i], 36, 32, 32);
        }
    }
    if (kind == 16) {
        // Rin's drink selector uses a separate bar atlas. Both native rows
        // must follow the selected prompt family and current face bindings.
        // The active drink choices use the compact X/A/B/Y and X/B/A/Y
        // sprites near the labels, rather than the spare face rows below.
        constexpr unsigned compact_buttons[] = {2, 0, 1, 3, 2, 1, 0, 3};
        constexpr int compact_xs[] = {1080, 1111, 1143, 1174, 1206, 1237, 1269, 1300};
        for (unsigned i = 0; i < 8; ++i)
            add(compact_buttons[i], compact_xs[i], 67, 30, 30);
        constexpr unsigned buttons[] = {0, 2, 3, 1};
        constexpr int xs[] = {1305, 1347, 1389, 1431};
        for (int y : {617, 659})
            for (unsigned i = 0; i < 4; ++i)
                add(buttons[i], xs[i], y, 38, 38);
    }
    if (kind == 15) {
        // Character/stage selection has its own face-button atlas, with both
        // lettered and positional rows. Use the same CathAssets substitutions.
        constexpr unsigned buttons[] = {0, 2, 3, 1};
        constexpr int xs[] = {664, 704, 748, 788};
        for (int y : {216, 260})
            for (unsigned i=0; i<4; ++i) {
                const unsigned button = keyboard && buttons[i] < 2 ? 20 + buttons[i] : buttons[i];
                add(button, xs[i], y, 36, 36);
            }
    }
    if(kind==14){for(unsigned i=0;i<4;++i)add(i&1,276+40*i,640,32,36);}
    if (kind == 13) {
        // Question & Answer has its own Confirm badge and two platform rows.
        // Shoulder hints follow the same controller artwork and bindings as
        // the Confirm badge, including both native platform rows.
        // Use the complete native 40x40 sprite bounds, including transparent
        // padding. Patching only the centre left the old A/L/R outlines visible.
        add(0, 642, 684, 40, 40);
        add(0, 642, 726, 40, 40);
        for(int y:{685,727}){add(6,684,y,40,40);add(7,726,y,40,40);}
    }
    if(kind==17){
        // Rapunzel menu face buttons: two platform columns, including the
        // alternate Title/Quit and pause cards.
        for(int x:{1450,1486})for(unsigned i=0;i<4;++i)
            add(std::array<unsigned,4>{0,2,1,3}[i],x,1+36*i,34,34);
    }
    if(kind==18){
        // Help is baked into the cabinet background rather than drawn as badges.
        add(6,1610,502,52,40);
        add(27,1610,557,52,42); // Mouse camera / right stick.
        add(10,1610,615,52,42);
    }
    return p;
}


// Native artwork retains its dimensions and pixels. Each prompt gets a
// separate uncompressed cell populated from the original CathAssets image.
constexpr unsigned hd_cell=256,hd_pad=32;
struct HdLayout {unsigned width,height,columns;std::vector<Patch> edits;};
const HdLayout& hd_layout(unsigned index,bool keyboard) {
    static std::array<std::array<HdLayout,2>,std::size(identities)> layouts{};
    auto& result=layouts[index][keyboard?1:0];if(result.columns)return result;
    const auto& id=identities[index];result={id.w,id.h,id.w/hd_cell,{}};
    if(id.kind<5)return result;
    for(const auto& p:patches(id.kind,keyboard)) {
        if(id.kind==9&&(p.button==16||p.button==17))continue; // Native direction triangles.
        result.edits.push_back(p);
    }
    if(id.kind==5||id.kind==12)
        result.edits.push_back({keyboard?20u:0u,360,604,40,40});
    if(id.kind==18){result.width=id.w*2;result.height=id.h*2;return result;}
    result.height+=unsigned((result.edits.size()+result.columns-1)/result.columns)*hd_cell;
    return result;
}
Patch hd_slot(const HdLayout& layout,unsigned i,unsigned base_height) {
    const auto& p=layout.edits[i];const float scale=float(hd_cell-2*hd_pad)/std::max(p.w,p.h);
    const int w=std::max(1,int(p.w*scale+.5f)),h=std::max(1,int(p.h*scale+.5f));
    return {p.button,int((i%layout.columns)*hd_cell)+(int(hd_cell)-w)/2,
        int(base_height+(i/layout.columns)*hd_cell)+(int(hd_cell)-h)/2,w,h};
}
const supplied_art::Image* prompt_art(const Configuration& config,unsigned button) {
    if(button==28||button==29)
        return supplied_art::find(config.keyboard?supplied_art::keyboard(button==28?27:8):supplied_art::gamepad(config.layout,button==28?10:11));
    if(button==27){
        if(config.keyboard)return supplied_art::find("Keyboard_Mouse/White/T_Mouse_Simple_Key_White.png");
        return supplied_art::find(config.layout==2?"P5Gamepad/Default/T_P5_R.png":config.layout==4?"P4Gamepad/Default/T_P4_R.png":config.layout==3?"SGamepad/Default/T_S_R_2D.png":"XGamepad/Default/T_X_R.png");
    }
    return supplied_art::find(config.keyboard?supplied_art::keyboard(config.keys[button]):supplied_art::gamepad(config.layout,config.physical[button]));
}
void prompt_glyph(controller_art::Canvas& canvas,const Configuration& config,const Patch& p,int x,int y,int w,int h,bool opaque=false) {
    controller_art::Color matte{};
    if(opaque){const auto at=(size_t(y)*canvas.w+x)*4;matte={canvas.pixels[at],canvas.pixels[at+1],canvas.pixels[at+2],canvas.pixels[at+3]};}
    if(!supplied_art::draw(canvas,prompt_art(config,p.button),x,y,w,h)) {
        if(config.keyboard)controller_art::key_glyph(canvas,p.button==27?"MOUSE":catherine::keyboard_badge(p.button==28?27:p.button==29?8:config.keys[p.button]),x,y,w,h);
        else controller_art::glyph(canvas,p.button==27?5:p.button==28?10:p.button==29?11:config.physical[p.button],config.ps,x,y,w,h);
    }
    if(opaque)for(int j=y;j<y+h;++j)for(int i=x;i<x+w;++i){
        auto* q=&canvas.pixels[(size_t(j)*canvas.w+i)*4];const unsigned a=q[3];
        q[0]=uint8_t((unsigned(q[0])*a+unsigned(matte.r)*(255-a))/255);
        q[1]=uint8_t((unsigned(q[1])*a+unsigned(matte.g)*(255-a))/255);
        q[2]=uint8_t((unsigned(q[2])*a+unsigned(matte.b)*(255-a))/255);q[3]=matte.a;
    }
}
bool hd_supported(unsigned index){return identities[index].kind>=5&&!hd_layout(index,false).edits.empty();}
controller_art::Canvas hd_canvas(unsigned index,const Configuration& config) {
    const auto& id=identities[index];const auto& state=stored[index];
    const auto& layout=hd_layout(index,config.keyboard);
    controller_art::Canvas canvas(layout.width,layout.height);
    if(id.kind==18){
        // A single cabinet quad samples these baked controls. Keep normalized
        // UVs unchanged and render its replacement badges at double resolution.
        controller_art::Canvas base(id.w,id.h);bc_decode(0x44,state.replacement.data(),id.w,id.h,1,base.pixels.data());
        for(unsigned y=0;y<canvas.h;++y)for(unsigned x=0;x<canvas.w;++x)
            std::memcpy(&canvas.pixels[(size_t(y)*canvas.w+x)*4],&base.pixels[(size_t(y/2)*id.w+x/2)*4],4);
        for(const auto& p:layout.edits)prompt_glyph(canvas,config,p,p.x*2,p.y*2,p.w*2,p.h*2,true);
        return canvas;
    }

    // Use the existing replacement as the base so composite HUD sprites and
    // fixed direction arrows keep their established appearance as well.
    bc_decode(0x44,state.replacement.data(),id.w,id.h,1,canvas.pixels.data());
    for(unsigned i=0;i<layout.edits.size();++i) {
        const auto& p=layout.edits[i];const auto cell=hd_slot(layout,i,id.h);
        prompt_glyph(canvas,config,p,cell.x,cell.y,cell.w,cell.h);
    }
    return canvas;
}
bool make_hd_image(Stored& state,VkFormat original_format,const HdLayout& layout) {
    if(state.hd.image)return true;
    auto& img=state.hd;const VkDevice d=vk_device();
    VkImageCreateInfo ci{VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO};
    ci.imageType=VK_IMAGE_TYPE_2D;
    ci.format=original_format==VK_FORMAT_BC3_SRGB_BLOCK?VK_FORMAT_R8G8B8A8_SRGB:VK_FORMAT_R8G8B8A8_UNORM;
    ci.extent={layout.width,layout.height,1};ci.mipLevels=ci.arrayLayers=1;
    ci.samples=VK_SAMPLE_COUNT_1_BIT;ci.tiling=VK_IMAGE_TILING_OPTIMAL;
    ci.usage=VK_IMAGE_USAGE_SAMPLED_BIT|VK_IMAGE_USAGE_TRANSFER_DST_BIT;
    VkResult result=p_vkCreateImage(d,&ci,nullptr,&img.image);
    if(result==VK_SUCCESS) {
        VkMemoryRequirements req{};p_vkGetImageMemoryRequirements(d,img.image,&req);
        VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};
        ai.allocationSize=req.size;ai.memoryTypeIndex=memory_type(req.memoryTypeBits,VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);
        result=p_vkAllocateMemory(d,&ai,nullptr,&img.memory);
        if(result==VK_SUCCESS)result=p_vkBindImageMemory(d,img.image,img.memory,0);
    }
    if(result==VK_SUCCESS) {
        VkImageViewCreateInfo vi{VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO};
        vi.image=img.image;vi.viewType=VK_IMAGE_VIEW_TYPE_2D;vi.format=ci.format;
        vi.subresourceRange={VK_IMAGE_ASPECT_COLOR_BIT,0,1,0,1};
        result=p_vkCreateImageView(d,&vi,nullptr,&img.view);
    }
    if(result!=VK_SUCCESS) {
        if(img.image)p_vkDestroyImage(d,img.image,nullptr);
        if(img.memory)p_vkFreeMemory(d,img.memory,nullptr);
        img={};state.hd_failed=true;
        log("nvn: high-resolution button prompts unavailable (VkResult %d); retaining ordinary prompts",int(result));
        return false;
    }
    img.width=layout.width;img.height=layout.height;img.format=ci.format;img.usage=ci.usage;
    return true;
}
void refresh_hd(VkCommandBuffer cb,unsigned index,VkFormat format) {
    auto& state=stored[index];if(state.hd_failed||state.hd_version==state.version)return;
    const auto& layout=hd_layout(index,configuration().keyboard);
    if(!make_hd_image(state,format,layout))return;
    auto canvas=hd_canvas(index,configuration());auto staging=upload(canvas.pixels.data(),canvas.pixels.size(),16);
    if(!staging.ptr)return;
    transition(cb,state.hd,VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);
    VkBufferImageCopy copy{};copy.bufferOffset=staging.offset;
    copy.imageSubresource={VK_IMAGE_ASPECT_COLOR_BIT,0,0,1};copy.imageExtent={layout.width,layout.height,1};
    p_vkCmdCopyBufferToImage(cb,staging.buffer,state.hd.image,VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,1,&copy);
    transition(cb,state.hd,VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
    state.hd.uploaded=true;state.hd_version=state.version;
}

void replace_grab_mark(controller_art::Canvas &canvas, std::vector<uint8_t> &blocks, const Configuration &config) {
    const unsigned button = config.physical[0];

    // Grab uses a separate A mark baked into the puzzle HUD. Keep the badge's
    // original disk and alpha, which also supply the silhouette for its glow.
    constexpr unsigned left = 360, top = 604, width = 40, height = 40;
    constexpr controller_art::Color disk{60, 61, 60, 255}, ink{255, 255, 255, 255};
    canvas.rect(left, top, width, height, disk);
    const auto* supplied=supplied_art::find(config.keyboard?supplied_art::keyboard(config.keys[20]):supplied_art::gamepad(config.layout,button));
    if(supplied)supplied_art::draw(canvas,supplied,left,top,width,height);
    else if(config.keyboard){
        const char* label=catherine::keyboard_badge(config.keys[20]);
        const float height=std::min(23.f,34.f*7/(6*std::strlen(label)-1));
        controller_art::text(canvas,label,380.f-(6*std::strlen(label)-1)*height/14,624.f-height/2,height,ink);
    }else controller_art::mark(canvas, button, config.ps, 380.0f, 624.0f, 40.0f, ink, disk);
    for (unsigned y = top; y < top + height; y += 4) {
        for (unsigned x = left; x < left + width; x += 4) {
            uint8_t encoded[16];
            controller_art::encode_block(&canvas.pixels[(size_t(y) * canvas.w + x) * 4], canvas.w * 4, encoded);
            const size_t offset = (size_t(y / 4) * (canvas.w / 4) + x / 4) * 16;
            if(supplied)std::memcpy(blocks.data()+offset,encoded,16);
            else std::memcpy(blocks.data() + offset + 8, encoded + 8, 8);
        }
    }
}

// Russian atlases often include full mip chains. Update the prompt footprints
// in every mip, retaining the supplied translated artwork everywhere else.
void prompt_mips(Stored& state,const Identity& id,bool keyboard) {
    const size_t base=size_t(id.w)*id.h;
    if(state.original.size()<=base)return;
    if(state.replacement.size()<state.original.size())
        state.replacement.insert(state.replacement.end(),state.original.begin()+base,state.original.end());
    controller_art::Canvas source(id.w,id.h);
    bc_decode(0x44,state.replacement.data(),id.w,id.h,1,source.pixels.data());
    auto regions=patches(id.kind,keyboard);
    if(id.kind<=4)regions={{0,0,0,int(id.w),int(id.h)}};
    if(id.kind==5||id.kind==12)regions.push_back({0,360,604,40,40});
    if(id.kind==9)regions.push_back({0,740,944,284,80});
    if(id.kind==9&&catherine_regional_text_language())regions.push_back({0,740,624,284,80});
    size_t offset=base;
    for(unsigned level=1;offset<state.replacement.size()&&level<16;++level){
        const unsigned w=std::max(1u,id.w>>level),h=std::max(1u,id.h>>level),bx=(w+3)/4;
        const size_t length=size_t(bx)*((h+3)/4)*16;
        if(offset+length>state.replacement.size())break;
        std::vector<size_t> blocks;
        for(const auto& p:regions){
            const unsigned x0=unsigned(std::max(0,p.x))>>level,y0=unsigned(std::max(0,p.y))>>level;
            const unsigned x1=std::min(w,(unsigned(std::max(0,p.x+p.w))+(1u<<level)-1)>>level);
            const unsigned y1=std::min(h,(unsigned(std::max(0,p.y+p.h))+(1u<<level)-1)>>level);
            for(unsigned y=y0/4;y<(y1+3)/4;++y)for(unsigned x=x0/4;x<(x1+3)/4;++x)blocks.push_back(size_t(y)*bx+x);
        }
        std::sort(blocks.begin(),blocks.end());blocks.erase(std::unique(blocks.begin(),blocks.end()),blocks.end());
        for(size_t block:blocks){
            uint8_t pixels[64];
            for(unsigned y=0;y<4;++y)for(unsigned x=0;x<4;++x){
                const unsigned px=std::min(w-1,unsigned(block%bx)*4+x),py=std::min(h-1,unsigned(block/bx)*4+y);
                const unsigned left=px<<level,top=py<<level,right=std::min(id.w,(px+1)<<level),bottom=std::min(id.h,(py+1)<<level);
                uint64_t sum[4]={};unsigned count=0;
                for(unsigned sy=top;sy<bottom;++sy)for(unsigned sx=left;sx<right;++sx){
                    const auto* pixel=&source.pixels[(size_t(sy)*id.w+sx)*4];
                    for(unsigned c=0;c<4;++c)sum[c]+=pixel[c];++count;
                }
                for(unsigned c=0;c<4;++c)pixels[(y*4+x)*4+c]=uint8_t((sum[c]+count/2)/count);
            }
            controller_art::encode_block(pixels,16,state.replacement.data()+offset+block*16);
        }
        offset+=length;
    }
}

const std::vector<uint8_t> &replacement(unsigned index, const Configuration &config) {
    auto &state = stored[index];
    const auto &id = identities[index];
    if (state.version == config.version && !state.replacement.empty())
        return state.replacement;
    if (id.kind <= 4) {
        // Diagrams follow actual input, independently of the prompt preference.
        const auto &artwork = supplied_art::tutorial(config.tutorial_layout);
        if(!artwork.empty()) {
            const auto start=artwork.begin()+(id.kind-1)*id.w*id.h;
            state.replacement.assign(start,start+id.w*id.h);
        }else state.replacement=controller_art::encode(controller_art::controller(true,id.kind==2?6:id.kind==3?5:7,id.kind==1));
    } else {
        controller_art::Canvas canvas(id.w, id.h);
        bc_decode(0x44, state.original.data(), id.w, id.h, 1, canvas.pixels.data());
        state.replacement = state.original;
        const auto edits = patches(id.kind,config.keyboard);
        for (const auto &p : edits) {
            if(id.kind==18){prompt_glyph(canvas,config,p,p.x,p.y,p.w,p.h,true);continue;}
            if(id.kind==9&&p.button>=28){prompt_glyph(canvas,config,p,p.x,p.y,p.w,p.h);continue;}
            if (id.kind == 9 && (p.button == 16 || p.button == 17)) {
                // Reuse this native Config atlas's filled left triangle. Its
                // mirrored copy gives the right hint on every input device.
                for (int y = 0; y < p.h; ++y) for (int x = 0; x < p.w; ++x) {
                    const int source_x = 329 + (p.button == 16 ? x : p.w - 1 - x) * 83 / p.w;
                    const int source_y = 131 + y * 61 / p.h;
                    const auto *pixel = &canvas.pixels[(size_t(source_y) * id.w + source_x) * 4];
                    canvas.put(p.x + x, p.y + y, {pixel[0], pixel[1], pixel[2], pixel[3]});
                }
                continue;
            }
            // The original atlas includes a complete PS L1 mark. Keep its
            // compressed pixels and reuse them in the Switch L slot below.
            const auto* supplied=prompt_art(config,p.button);
            if(supplied_art::draw(canvas,supplied,p.x,p.y,p.w,p.h))continue;
            if (id.kind == 5 && p.button == 6 && config.ps && !config.keyboard && config.physical[6] == 6)
                continue;
            if(config.keyboard){
                controller_art::key_glyph(canvas,catherine::keyboard_badge(config.keys[p.button]),p.x,p.y,p.w,p.h);
            } else if (id.kind == 11 && config.ps) {
                if (config.physical[p.button] < 4) continue;
                const float x = p.x + 16.0f, y = p.y + 16.0f;
                canvas.circle(x, y, 12.0f, controller_art::white);
                controller_art::mark(canvas, config.physical[p.button], true, x, y, 21.0f,
                                     controller_art::black);
            } else {
                controller_art::glyph(canvas, config.physical[p.button], config.ps, p.x, p.y, p.w, p.h);
            }
        }
        // Re-encode only the bounded edited blocks; the remainder stays byte-for-byte original.
        for (const auto &p : edits) {
            const unsigned physical = p.button < 16 ? config.physical[p.button] : 0;
            const bool supplied=p.button<16&&supplied_art::find(config.keyboard?supplied_art::keyboard(config.keys[p.button]):supplied_art::gamepad(config.layout,physical));
            if (!supplied && id.kind == 11 && config.ps && !config.keyboard && physical < 4) {
                constexpr unsigned blocks_per_row = 32 / 4;
                constexpr unsigned bytes_per_row = blocks_per_row * 16;
                for (unsigned row = 0; row < blocks_per_row; ++row) {
                    const size_t offset = (size_t(p.y / 4 + row) * (id.w / 4) + p.x / 4) * 16;
                    std::memcpy(state.replacement.data() + offset,
                                phone_ps_icons[physical] + row * bytes_per_row, bytes_per_row);
                }
                continue;
            }
            if (!supplied && id.kind == 5 && p.button == 6 && config.ps && !config.keyboard && config.physical[6] == 6) {
                if (p.y == 512) {
                    for (unsigned y = 0; y < 24; y += 4)
                        std::memcpy(&state.replacement[(size_t((512 + y) / 4) * (id.w / 4) + 684 / 4) * 16],
                                    &state.original[(size_t((464 + y) / 4) * (id.w / 4) + 684 / 4) * 16],
                                    (40 / 4) * 16);
                }
                continue;
            }
            for (unsigned y = unsigned(p.y) & ~3u; y < (unsigned(p.y + p.h + 3) & ~3u); y += 4)
                for (unsigned x = unsigned(p.x) & ~3u; x < (unsigned(p.x + p.w + 3) & ~3u); x += 4)
                    controller_art::encode_block(
                        &canvas.pixels[(size_t(y) * id.w + x) * 4], id.w * 4,
                        &state.replacement[(size_t(y / 4) * (id.w / 4) + x / 4) * 16]);
        }
        if(id.kind==9){
            // The unused fourth heading cell belongs to the added Advanced tab.
            for(unsigned y=0;y<80;++y)for(unsigned x=0;x<280;++x)
                canvas.put(742+x,944+y,{255,255,255,advanced_heading_alpha[y*280+x]});
            for(unsigned y=944;y<1024;y+=4)for(unsigned x=740;x<1024;x+=4)
                controller_art::encode_block(&canvas.pixels[(size_t(y)*id.w+x)*4],id.w*4,
                    &state.replacement[(size_t(y/4)*(id.w/4)+x/4)*16]);
        }
        if(id.kind==9&&catherine_regional_text_language()){
            // The regional atlas reserves this unused heading cell. Populate it
            // with our generated lettering, without importing any game artwork.
            for(unsigned y=0;y<80;++y)for(unsigned x=0;x<280;++x)
                canvas.put(742+x,624+y,{255,255,255,audio_heading_alpha[y*280+x]});
            for(unsigned y=624;y<704;y+=4)for(unsigned x=740;x<1024;x+=4)
                controller_art::encode_block(&canvas.pixels[(size_t(y)*id.w+x)*4],id.w*4,
                    &state.replacement[(size_t(y/4)*(id.w/4)+x/4)*16]);
        }
        if (id.kind == 5 || id.kind == 12) replace_grab_mark(canvas, state.replacement, config);
    }
    prompt_mips(state,id,config.keyboard);
    state.version = config.version;
    return state.replacement;
}
} // namespace
void controller_art_identify(GpuImage &image, uint8_t *blocks, size_t size) {
    image.controller_art_id = 0;
    image.controller_art_version = 0;
#ifndef CATHERINE_HIGH_REFRESH_BUILD
    return;
#endif
    if (image.layers!=1 || image.depth!=1 || image.rendered || image.storage)return;
    if(std::getenv("CATHERINE_TRACE_PROMPT_MATCH")&&image.width>=512&&image.height>=128&&image.height<=2048&&size>=size_t(image.width)*image.height)
        log("Prompt texture: language=%d %ux%u levels=%u bytes=%zu format=%u supported=%d sha1=%s",catherine_text_language_index(),image.width,image.height,image.levels,size,unsigned(image.format),supported(image,size),sha1_hex(blocks,size_t(image.width)*image.height).c_str());
    if(const unsigned id=catherine_language_texture_match(blocks,unsigned(size),image.width,image.height)) {
        unsigned bytes=0;const auto* data=catherine_language_texture_data(id,&bytes);
        if(data && bytes>=size) {
            std::memcpy(blocks,data,size);image.controller_art_id=0x10000u+id;
            image.controller_art_version=uint64_t(catherine_text_language_index())+1;return;
        }
    }
    if(!supported(image,size))return;
    for (unsigned i = 0; i < std::size(identities); ++i) {
        const auto &id = identities[i];
        if (image.width != id.w || image.height != id.h || quick(blocks, id) != id.quick)
            continue;
        if (sha1_hex(blocks, size_t(id.w)*id.h) != id.sha1)
            continue;
        auto &state = stored[i];
        if (state.original.size()!=size) {
            state.original.assign(blocks, blocks + size);
            state.version=0;
        }
        const auto &config = configuration();
        const auto &data = replacement(i, config);
        std::memcpy(blocks, data.data(), size);
        image.controller_art_id = i + 1;
        image.controller_art_version = config.version;
        static bool logged[std::size(identities)]{};
        if (!logged[i]) {
            log("nvn: PC controller artwork recognized %u (%ux%u)", id.kind, id.w, id.h);
            logged[i] = true;
        }
        return;
    }
}
GpuImage* controller_art_hd_image(const GpuImage& image) {
    if(!image.controller_art_id||image.controller_art_id>std::size(identities)||image.rendered||image.storage)return nullptr;
    const unsigned i=image.controller_art_id-1;if(!hd_supported(i))return nullptr;
    auto& state=stored[i];return state.hd.uploaded&&state.hd_version==image.controller_art_version?&state.hd:nullptr;
}
namespace {bool hd_draw_enabled=false;}
void controller_art_hd_draw(bool enabled){hd_draw_enabled=enabled;}
GpuImage* controller_art_hd_sampled_image(const GpuImage& image){return hd_draw_enabled?controller_art_hd_image(image):nullptr;}
int controller_art_hd_region(const GpuImage& image,float u0,float v0,float u1,float v1) {
    if(!controller_art_hd_image(image))return -1;
    const unsigned index=image.controller_art_id-1;const auto& id=identities[index];
    if(id.kind==18)return -1;
    const auto& layout=hd_layout(index,configuration().keyboard);
    const float x0=std::min(u0,u1)*id.w,y0=std::min(v0,v1)*id.h;
    const float x1=std::max(u0,u1)*id.w,y1=std::max(v0,v1)*id.h;
    for(unsigned i=0;i<layout.edits.size();++i) {
        const auto& p=layout.edits[i];
        if(x0>=p.x-3&&x1<=p.x+p.w+3&&y0>=p.y-3&&y1<=p.y+p.h+3&&
           x1-x0>=p.w*.4f&&y1-y0>=p.h*.4f)return int(i);
    }
    return -1;
}
bool controller_art_hd_uv(const GpuImage& image,float& u,float& v,int region) {
    if(!controller_art_hd_image(image))return false;
    const unsigned index=image.controller_art_id-1;const auto& id=identities[index];
    if(id.kind==18)return true;
    const auto& layout=hd_layout(index,configuration().keyboard);const float x=u*id.w,y=v*id.h;
    if(region==-2)for(unsigned i=0;i<layout.edits.size();++i) {
        const auto& p=layout.edits[i];if(x>=p.x-.1f&&x<=p.x+p.w+.1f&&y>=p.y-.1f&&y<=p.y+p.h+.1f){region=int(i);break;}
    }
    if(region>=0&&unsigned(region)<layout.edits.size()) {
        const auto& p=layout.edits[region];
        const auto cell=hd_slot(layout,unsigned(region),id.h);
        u=(cell.x+(x-p.x)*cell.w/p.w)/layout.width;
        v=(cell.y+(y-p.y)*cell.h/p.h)/layout.height;
    }else v*=float(id.h)/layout.height;
    return true;
}
bool controller_art_changed(const GpuImage &image) {
    if(image.controller_art_id>=0x10000u)
        return !image.rendered && !image.storage && image.controller_art_version!=uint64_t(catherine_text_language_index())+1;
    const bool hd_pending=image.controller_art_id && image.controller_art_id<=std::size(identities) &&
        hd_supported(image.controller_art_id-1) && !stored[image.controller_art_id-1].hd_failed &&
        stored[image.controller_art_id-1].hd_version!=image.controller_art_version;
    return image.controller_art_id && !image.rendered && !image.storage &&
           (image.controller_art_version != configuration().version || hd_pending);
}
extern "C" const char* catherine_controller_prompt_label(unsigned button) {
    if(button>=16)return "BUTTON";
    const auto layout=plat::prompt_input_layout();
    if(layout==plat::InputLayout::KeyboardMouse)return catherine::keyboard_key_name(plat::keyboard_binding(button));
    const unsigned physical=unsigned((plat::controller_binding_map()>>(button*4))&15);
    static const char*const xbox[]={"B","A","Y","X","LS","RS","LB","RB","LT","RT","MENU","VIEW","LEFT","UP","RIGHT","DOWN"};
    static const char*const ps[]={"CIRCLE","CROSS","TRIANGLE","SQUARE","L3","R3","L1","R1","L2","R2","OPTIONS","SHARE","LEFT","UP","RIGHT","DOWN"};
    static const char*const sw[]={"A","B","X","Y","L","R","L","R","ZL","ZR","PLUS","MINUS","LEFT","UP","RIGHT","DOWN"};
    return (layout==plat::InputLayout::Switch?sw:layout==plat::InputLayout::PlayStation||layout==plat::InputLayout::PS4?ps:xbox)[physical];
}
void controller_art_refresh(VkCommandBuffer cb, GpuImage &image) {
    if (!controller_art_changed(image))
        return;
    const uint8_t* bytes=nullptr;size_t size=0;uint64_t version=0;
    if(image.controller_art_id>=0x10000u) {
        unsigned count=0;bytes=catherine_language_texture_data(image.controller_art_id-0x10000u,&count);
        size=count;version=uint64_t(catherine_text_language_index())+1;
    }else {
        const unsigned index=image.controller_art_id-1;if(index>=std::size(identities))return;
        const auto& config=configuration();const auto& data=replacement(index,config);
        bytes=data.data();size=data.size();version=config.version;
    }
    if(!bytes || !size)return;
    const bool bc1=image.format==VK_FORMAT_BC1_RGB_UNORM_BLOCK || image.format==VK_FORMAT_BC1_RGB_SRGB_BLOCK ||
        image.format==VK_FORMAT_BC1_RGBA_UNORM_BLOCK || image.format==VK_FORMAT_BC1_RGBA_SRGB_BLOCK;
    const bool bc23=image.format==VK_FORMAT_BC2_UNORM_BLOCK || image.format==VK_FORMAT_BC2_SRGB_BLOCK ||
        image.format==VK_FORMAT_BC3_UNORM_BLOCK || image.format==VK_FORMAT_BC3_SRGB_BLOCK;
    const unsigned block=bc1?8:bc23?16:0;if(!block || !image.levels || image.levels>16)return;
    std::vector<VkBufferImageCopy> copies;size_t total=0;
    for(unsigned level=0;level<image.levels;++level) {
        const unsigned width=std::max(1u,image.width>>level),height=std::max(1u,image.height>>level);
        VkBufferImageCopy copy{};copy.bufferOffset=total;copy.imageSubresource={image.aspect,level,0,1};copy.imageExtent={width,height,1};
        const size_t bytes=size_t((width+3)/4)*((height+3)/4)*block;
        // The native DDS loader also uploads level zero on its own after
        // allocating a mipmapped image. Refresh the supplied prefix only.
        if(total+bytes>size)break;
        copies.push_back(copy);total+=bytes;
    }
    if(copies.empty())return;
    Upload staging=upload(bytes,total,16);for(auto& copy:copies)copy.bufferOffset+=staging.offset;
    if (image.layout == VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL)
        transition(cb, image, VK_IMAGE_LAYOUT_GENERAL);
    transition(cb, image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);
    p_vkCmdCopyBufferToImage(cb,staging.buffer,image.image,VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,unsigned(copies.size()),copies.data());
    image.controller_art_version = version;
    image.uploaded = true;
    if(image.controller_art_id && image.controller_art_id<=std::size(identities) &&
       hd_supported(image.controller_art_id-1))refresh_hd(cb,image.controller_art_id-1,image.format);
    transition(cb, image, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
}
} // namespace nx::nvn
