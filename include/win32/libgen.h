#pragma once
#include <string.h>
static inline char* basename(char* p) {
    char* a = strrchr(p, 0x2f);
    char* b = strrchr(p, 0x5c);
    if (b > a) a = b;
    return a ? a + 1 : p;
}
#ifdef __cplusplus
static inline const char* basename(const char* p) { return basename(const_cast<char*>(p)); }
#endif
static inline char* dirname(char* p) {
    char* a = strrchr(p, 0x2f);
    char* b = strrchr(p, 0x5c);
    if (b > a) a = b;
    if (!a) return (char*)".";
    if (a == p) return (char*)"/";
    *a = 0;
    return p;
}
