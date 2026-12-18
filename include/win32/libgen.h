#pragma once
#include <string.h>
static inline char* basename(char* p) {
    char* a = strrchr(p, 0x2f);
    char* b = strrchr(p, 0x5c);
    if (b > a) a = b;
    return a ? a + 1 : p;
}
