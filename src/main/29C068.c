#include "common.h"

struct __sFILE;
s32 func_0029C068(s32, u8 *, const char *, ...);
s32 func_0029E0A0(struct __sFILE *, s32, s32);
typedef struct {
    u8 *p;
    s32 r;
    s32 w;
    s16 flags;
    s16 file;
    u8 *base;
    s32 size;
    u8 pad18[0x54 - 0x18];
    s32 data;
    u8 pad58[0x60 - 0x58];
} File;
s32 func_0029C068(s32 arg0, u8 *buf, const char *fmt, ...) {
    File f;
    s32 ret;
    void *ap;

    f.data = arg0;
    f.flags = 0x208;
    f.p = buf;
    f.w = 0x7FFFFFFF;
    f.base = buf;
    f.size = 0x7FFFFFFF;
    ap = (u8 *)__builtin_next_arg(fmt) - 5 * 8;
    ret = func_0029E0A0(&f, fmt, ap);
    *f.p = 0;
    return ret;
}
