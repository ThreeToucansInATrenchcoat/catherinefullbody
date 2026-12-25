#include "../imports/base/guest-timing/include/regional_phone_mail.h"
#include <cassert>
#include <vector>
#include <cstdio>

static void check(size_t regional, size_t reply_bytes) {
    constexpr size_t western = 0x65d0, guard = 32, count = 2;
    std::vector<uint8_t> source(132 + count * regional);
    source[3] = count;
    for (size_t i = 132; i < source.size(); ++i) source[i] = uint8_t(i * 37 + i / 256);
    const auto original = source;
    std::vector<uint8_t> storage(guard + 8 + 128 * western + guard, 0xa5);
    auto* manager = storage.data() + guard;
    assert(catherine_regional_phone_mail(manager, source.data(), source.size()) == count);
    assert(source == original); // The package buffer stays in its original byte order.
    auto text = [](const uint8_t* to, const uint8_t* from, size_t input, size_t capacity) {
        for (size_t i = 0; i < input; i += 2) {
            assert(to[i] == from[i + 1]);
            assert(to[i + 1] == from[i]);
        }
        for (size_t i = input; i < capacity; ++i) assert(to[i] == 0);
    };
    for (size_t row = 0; row < count; ++row) {
        const auto* from = source.data() + 132 + row * regional;
        const auto* to = manager + 8 + row * western;
        assert(!memcmp(to, from, 40));
        text(to + 0x28, from + 0x28, 40, 40);
        text(to + 0x50, from + 0x50, 40, 96);
        text(to + 0xb0, from + 0x78, 512, 800);
        for (unsigned reply = 0; reply < 128; ++reply) {
            const auto* in = from + 0x278 + reply * (4 + reply_bytes);
            const auto* out = to + 0x3d0 + reply * 0xc4;
            assert(!memcmp(in, out, 4));
            text(out + 4, in + 4, reply_bytes, 192);
        }
    }
    for (size_t i = 0; i < guard + 8; ++i) assert(storage[i] == 0xa5);
    for (size_t i = guard + 8 + count * western; i < storage.size(); ++i) assert(storage[i] == 0xa5);
    const auto loaded = storage;
    assert(!catherine_regional_phone_mail(manager, nullptr, source.size()));
    assert(!catherine_regional_phone_mail(nullptr, source.data(), source.size()));
    assert(!catherine_regional_phone_mail(manager, source.data(), 131));
    assert(!catherine_regional_phone_mail(manager, source.data(), source.size() - 1));
    source[3] = 129;
    assert(!catherine_regional_phone_mail(manager, source.data(), source.size()));
    source[3] = 0;
    assert(!catherine_regional_phone_mail(manager, source.data(), source.size()));
    std::vector<uint8_t> western_source(132 + count * western);
    western_source[3] = count;
    assert(!catherine_regional_phone_mail(manager, western_source.data(), western_source.size()));
    assert(storage == loaded);
}

int main() {
    check(0x2278, 60);
    check(0x1878, 40);
    std::puts("PASS: regional mail fields, replies, byte order, bounds and Western passthrough");
}
