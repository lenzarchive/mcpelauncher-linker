#pragma once

#include <unordered_map>
#include <string>
#ifdef _WIN32
#include <mcpelauncher/win32_dlfcn.h>
#else
#include <dlfcn.h>
#endif
#ifndef __BEGIN_DECLS
#define __BEGIN_DECLS extern "C" {
#endif
#ifndef __END_DECLS
#define __END_DECLS }
#endif
#ifndef __INTRODUCED_IN
#define __INTRODUCED_IN(...)
#endif

#ifdef __APPLE__
typedef off_t off64_t;
#endif
#include "../bionic/libc/include/android/dlext.h"
#include "../bionic/linker/loader_tls_api.h"

extern "C" {
    void* __loader_dlopen(const char* filename, int flags, const void* caller_addr);
    void* __loader_dlsym(void* handle, const char* symbol, const void* caller_addr);
    int __loader_dladdr(const void* addr, Dl_info* info);
    int __loader_dlclose(void* handle);
    char* __loader_dlerror();
    int __loader_dl_iterate_phdr(int (*cb)(struct dl_phdr_info* info, size_t size, void* data), void* data);
    void __loader_android_update_LD_LIBRARY_PATH(const char* ld_library_path);
    void* __loader_android_dlopen_ext(const char* filename,
                           int flags,
                           const android_dlextinfo* extinfo,
                           const void* caller_addr);
}

namespace linker {

    inline void *dlopen(const char* filename, int flags) {
        return __loader_dlopen(filename, flags, nullptr);
    }

    inline void *dlopen_ext(const char* filename, int flags, const android_dlextinfo* extinfo) {
        return __loader_android_dlopen_ext(filename, flags, extinfo, nullptr);
    }

    inline void *dlsym(void *handle, const char *symbol) {
        return __loader_dlsym(handle, symbol, nullptr);
    }

    inline int dladdr(const void* addr, Dl_info* info) {
        return __loader_dladdr(addr, info);
    }

    inline int dlclose(void* handle) {
        return __loader_dlclose(handle);
    }

    inline char *dlerror() {
        return __loader_dlerror();
    }

    inline int dl_iterate_phdr(int (*cb)(struct dl_phdr_info* info, size_t size, void *data), void *data) {
        return __loader_dl_iterate_phdr(cb, data);
    }

    inline void update_LD_LIBRARY_PATH(const char *ld_library_path) {
        __loader_android_update_LD_LIBRARY_PATH(ld_library_path);
    }

    void init();
    void init(void (*patch_libdl)(std::unordered_map<std::string, void*> &));

    void *load_library(const char *name, const std::unordered_map<std::string, void*> &symbols);
    int unload_library(void *);

    void relocate(void *handle, const std::unordered_map<std::string, void *> &symbols);

#if defined(_WIN32)
    // Register a callback invoked after each library is relocated, before its
    // constructors run. Used to repair PairIP-stripped PLT relocations.
    void set_library_relocated_callback(void (*cb)(const char* soname, const char* realpath,
                                                   uintptr_t base, uintptr_t load_bias, size_t size));
#endif

    size_t get_library_base(void *handle);

    void get_library_code_region(void *handle, size_t &base, size_t &size);

    int dlclose_unlocked(void* handle);

}
