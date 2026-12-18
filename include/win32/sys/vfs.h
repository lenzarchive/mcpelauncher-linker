#pragma once
struct statfs { long f_type; };
static inline int fstatfs(int fd, struct statfs* s) { s->f_type = 0; return 0; }
