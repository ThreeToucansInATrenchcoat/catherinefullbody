#pragma once
#include <cstdint>
#include <cstddef>
#include <vector>

// Community packs overlay English at presentation time. The guest still has
// exactly its original language indices, so its tables never see a new index.
namespace catherine::community {
constexpr int first = 9;
constexpr const char* codes[] = {"pt-BR","pt-PT","hi","ar","tr","bn","pa-Guru","es-MX","ur","ru"};
constexpr int turkish = 13, russian = 18;
constexpr int end = first + int(sizeof(codes)/sizeof(codes[0]));
inline bool valid(int language) { return language>=first && language<end; }
int selected();
// Scaled lettering is generated once in the high-resolution prompt image.
// Commands reference the validated, immutable pack for this process.
struct LabelSlot {
    const uint8_t* command;
    const void* owner;
    unsigned x,y,w,h,left,top,scale;
};
void arrange_labels(const void* plan,std::vector<LabelSlot>& slots,unsigned width,unsigned& height);
void paint_labels(const std::vector<LabelSlot>& slots,uint8_t* rgba,unsigned width,unsigned height);
uint64_t message(uint64_t source,uint64_t bank);
bool mute_question_voice(uint64_t command);
uint64_t raw_text(uint64_t source);
uint64_t confessional_text(uint64_t source,unsigned cell);
uint64_t movie_table(uint64_t table);
bool live_sheets_available();
bool read_sheet_asset(uint64_t offset,unsigned stored,unsigned unpacked,std::vector<uint8_t>& output);
uint64_t texture_identity(const uint8_t* pixels,size_t size,unsigned width,unsigned height);
const void* find_texture(const uint8_t* pixels,size_t size,unsigned width,unsigned height);
void apply_texture(const void* plan,uint8_t* pixels,size_t size,unsigned width,unsigned height);
}
