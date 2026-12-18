#pragma once
#include <stddef.h>
#define RTLD_LOCAL 0
#define RTLD_LAZY 1
#define RTLD_NOW 2
#define RTLD_NOLOAD 4
#define RTLD_GLOBAL 0x100
#define RTLD_NODELETE 0x1000
#define RTLD_DEFAULT ((void*)0)
#define RTLD_NEXT ((void*)-1)
typedef struct {
    const char* dli_fname;
    void* dli_fbase;
    const char* dli_sname;
    void* dli_saddr;
} Dl_info;
#ifdef __cplusplus
int do_dlclose(void* handle);
static inline void* dlopen(const char*, int) { return NULL; }
static inline void* dlsym(void*, const char*) { return NULL; }
static inline char* dlerror(void) { return (char*)"unsupported on windows"; }
static inline int dlclose(void* h) { return do_dlclose(h); }
#endif
