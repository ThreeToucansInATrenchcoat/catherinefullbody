#pragma once

#include <math.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "native_menu_exit_localized.h"
#include "catherine_refresh.h"

#include "native_menu_exit_paint.h"

static void catherine_patch_piano_labels(uint64_t address, uint32_t size)
{
    enum { dds_header = 128, atlas_width = 1024, atlas_height = 4096, row_height = 152 };
    if (!address || size != dds_header + atlas_width * atlas_height ||
        LD32(address) != 0x20534444u || LD32(address + 12) != atlas_height ||
        LD32(address + 16) != atlas_width || LD32(address + 84) != 0x35545844u) {
        return;
    }
    uint8_t *pixels = (uint8_t *)(uintptr_t)(address + dds_header);
    uint32_t signature = 2166136261u;
    for (size_t i = 512 * atlas_width; i < 528 * atlas_width; ++i) {
        signature = (signature ^ pixels[i]) * 16777619u;
    }
    /* Localized E/F/G/I/S titlemenu.dds from the piano model. */
    switch (signature) {
    case 0xc3276f88u: // Japanese piano atlas.
    case 0x37ca186eu:
    case 0xd2c1c143u:
    case 0x8b3bd00eu:
    case 0x648f1bf0u:
    case 0x2ebe9c17u:
        /* Start on BC3 block rows above the tallest localized caption. */
        memcpy(pixels + 452 * atlas_width, pixels + 604 * atlas_width, row_height * atlas_width);
        const char* language=catherine_text_language_code();
        catherine_paint_exit_game(pixels + 604 * atlas_width,
            !strcmp(language,"fr")?1:!strcmp(language,"de")?2:
            !strcmp(language,"it")?3:!strcmp(language,"es")?4:0);
        break;
    }
}
