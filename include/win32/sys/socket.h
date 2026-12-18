#pragma once
#define PF_UNIX 1
#define AF_UNIX 1
#define SOCK_DGRAM 2
#define SOCK_CLOEXEC 0
#define SOCK_NONBLOCK 0
struct sockaddr { unsigned short sa_family; char sa_data[14]; };
static inline int socket(int d, int t, int p) { return -1; }
static inline int connect(int f, const struct sockaddr* a, unsigned l) { return -1; }
