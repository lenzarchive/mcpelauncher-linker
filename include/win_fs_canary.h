#pragma once

#include <stddef.h>

static inline size_t win_patch_fs_canary(unsigned char *p, size_t len) {
    size_t n = 0;
    if (len < 9)
        return 0;
    for (size_t i = 0; i + 9 <= len; i++) {
        if (p[i] != 0x64)
            continue;
        unsigned char rex = p[i + 1], op = p[i + 2], modrm = p[i + 3];
        if ((rex == 0x48 || rex == 0x4C) && (op == 0x8B || op == 0x33 || op == 0x2B || op == 0x3B) &&
            (modrm & 0xC7) == 0x04 && p[i + 4] == 0x25 && p[i + 5] == 0x28 && p[i + 6] == 0 && p[i + 7] == 0 && p[i + 8] == 0) {
            p[i] = 0x65;
            n++;
        }
    }
    return n;
}
