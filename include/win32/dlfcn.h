#pragma once
#include <mcpelauncher/win32_dlfcn.h>
#ifdef __cplusplus
int do_dlclose(void* handle);
static inline void* dlopen(const char*, int) { return NULL; }
static inline void* dlsym(void*, const char*) { return NULL; }
static inline char* dlerror(void) { return (char*)"unsupported on windows"; }
static inline int dlclose(void* h) { return do_dlclose(h); }
#endif
