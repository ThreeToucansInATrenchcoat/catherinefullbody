#pragma once
#include <stddef.h>
#include <stdint.h>
#include <string.h>

/* Regional MailData uses 0x2278-byte (Chinese/Korean) or 0x1878-byte
 * (Japanese) records with big-endian UTF-16.
 * The recompiled phone expects 0x65d0-byte Western records. Convert into
 * its existing slots before it can copy with the Western stride. The
 * first 40 bytes and reply-control bytes retain their native meanings.
 * Keep the caller's native header conversion: its count is reused later.
 */
static void catherine_mail_utf16(uint8_t* to, const uint8_t* from, size_t bytes) {
    for (size_t i = 0; i < bytes; i += 2) {
        to[i] = from[i + 1];
        to[i + 1] = from[i];
    }
}

static int catherine_regional_phone_mail(void* manager, const void* source, size_t size) {
    enum { header = 132, western_stride = 0x65d0, slots = 128 };
    if (!manager || !source || size < header) return 0;
    const uint8_t* data = (const uint8_t*)source;
    const uint32_t count = ((uint32_t)data[0] << 24) | ((uint32_t)data[1] << 16)
        | ((uint32_t)data[2] << 8) | data[3];
    if (!count || count > slots || (size - header) % count) return 0;
    const size_t regional_stride = (size - header) / count;
    if (regional_stride != 0x2278 && regional_stride != 0x1878) return 0;
    const size_t reply_bytes = regional_stride == 0x2278 ? 60 : 40;
    const size_t reply_stride = 4 + reply_bytes;
    for (uint32_t row = 0; row < count; ++row) {
        const uint8_t* from = data + header + (size_t)row * regional_stride;
        uint8_t* to = (uint8_t*)manager + 8 + (size_t)row * western_stride;
        memset(to, 0, western_stride);
        memcpy(to, from, 40);
        catherine_mail_utf16(to + 0x28, from + 0x28, 40);  /* sender: 20 words */
        catherine_mail_utf16(to + 0x50, from + 0x50, 40);  /* subject: 20 -> 48 words */
        catherine_mail_utf16(to + 0xb0, from + 0x78, 512); /* body: 256 -> 400 words */
        for (unsigned reply = 0; reply < 128; ++reply) {
            const uint8_t* input = from + 0x278 + reply * reply_stride;
            uint8_t* output = to + 0x3d0 + reply * 0xc4;
            memcpy(output, input, 4);
            catherine_mail_utf16(output + 4, input + 4, reply_bytes); /* reply: 20/30 -> 96 words */
        }
    }
    return (int)count; /* Caller can localize each normalized private row. */
}
