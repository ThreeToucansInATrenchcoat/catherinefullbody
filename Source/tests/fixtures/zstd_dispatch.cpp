// Synthetic-stream QA for the actual included decoder, not game assets.
#include <cassert>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include "../../imports/base/third_party/zstd/zstddeclib.c"

#if !DYNAMIC_BMI2
#error This x86 fixture checks the dynamic decoder path.
#endif

static unsigned long long target_entries;
extern "C" __attribute__((no_instrument_function))
void __cyg_profile_func_enter(void* function, void*) {
#define TARGET(name) if (function == reinterpret_cast<void*>(name)) ++target_entries
    TARGET(HUF_readStats_body_bmi2);
    TARGET(HUF_decompress1X2_usingDTable_internal_bmi2);
    TARGET(HUF_decompress1X1_usingDTable_internal_bmi2);
    TARGET(HUF_decompress4X2_usingDTable_internal_fast);
    TARGET(HUF_decompress4X2_usingDTable_internal_bmi2);
    TARGET(HUF_decompress4X1_usingDTable_internal_fast);
    TARGET(HUF_decompress4X1_usingDTable_internal_bmi2);
    TARGET(ZSTD_decompressSequencesLong_bmi2);
    TARGET(ZSTD_decompressSequencesSplitLitBuffer_bmi2);
    TARGET(ZSTD_decompressSequences_bmi2);
    TARGET(ZSTD_buildFSETable_body_bmi2);
#undef TARGET
}
extern "C" __attribute__((no_instrument_function))
void __cyg_profile_func_exit(void*, void*) {}

static uint32_t read32(FILE* file) {
    unsigned char bytes[4];assert(fread(bytes, 1, 4, file) == 4);
    return uint32_t(bytes[0]) | uint32_t(bytes[1]) << 8 |
           uint32_t(bytes[2]) << 16 | uint32_t(bytes[3]) << 24;
}

int main(int argc, char** argv) {
    assert(argc == 2);
    FILE* file = fopen(argv[1], "rb");assert(file);
    ZSTD_DCtx* context = ZSTD_createDCtx();assert(context);
    const int automatic = ZSTD_DCtx_get_bmi2(context);
    unsigned frames = 0, errors = 0;
    unsigned long long native_entries = 0;
    const unsigned count = read32(file);
    for (unsigned i = 0; i < count; ++i) {
        const unsigned compressed_size = read32(file), size = read32(file);
        std::vector<unsigned char> compressed(compressed_size), reference(size), output(size ? size : 1);
        assert(fread(compressed.data(), 1, compressed_size, file) == compressed_size);
        assert(fread(reference.data(), 1, size, file) == size);
        for (int enabled = 0; enabled <= automatic; ++enabled) {
            context->bmi2 = enabled;
            target_entries = 0;
            const size_t result = ZSTD_decompressDCtx(context, output.data(), size, compressed.data(), compressed.size());
            assert(!ZSTD_isError(result) && result == size);
            assert(!size || !memcmp(output.data(), reference.data(), size));
            if (!enabled) assert(target_entries == 0);
            else native_entries += target_entries;
            ++frames;
            target_entries = 0;
            const size_t truncated = ZSTD_decompressDCtx(context, output.data(), size, compressed.data(), compressed.size() - 1);
            assert(ZSTD_isError(truncated));
            if (!enabled) assert(target_entries == 0);
            ++errors;
        }
    }
    assert(fgetc(file) == EOF);fclose(file);
    if (automatic) assert(native_entries > 0);
    ZSTD_freeDCtx(context);
    printf("{\"frames\":%u,\"truncations_rejected\":%u,\"native_enabled\":%d,\"native_entries\":%llu}\n",
           frames, errors, automatic, native_entries);
}
