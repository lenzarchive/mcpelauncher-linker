#pragma once
#define PR_SET_VMA 0x53564d41
#define PR_SET_VMA_ANON_NAME 0
static inline int prctl(int o, ...) { return -1; }
