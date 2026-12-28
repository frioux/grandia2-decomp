/* Third-party library code (newlib): see THIRD_PARTY.md. */
#include "common.h"

struct __sFILE;
struct _reent;
s32 sprintf(char *, const char *, ...);
s32 vfprintf(struct __sFILE *, s32, s32);
typedef char *va_list;
struct _reent;
struct __sbuf {
    unsigned char *_base;
    int _size;
};
typedef struct __sFILE {
    unsigned char *_p;
    int _r;
    int _w;
    short _flags;
    short _file;
    struct __sbuf _bf;
    int _lbfsize;
    void *_cookie;
    int (*_read)(void *, char *, int);
    int (*_write)(void *, const char *, int);
    s32 (*_seek)(void *, s32, int);
    int (*_close)(void *);
    struct __sbuf _ub;
    unsigned char *_up;
    int _ur;
    unsigned char _ubuf[3];
    unsigned char _nbuf[1];
    struct __sbuf _lb;
    int _blksize;
    int _offset;
    struct _reent *_data;
} FILE;
extern struct _reent *_impure_ptr;
s32 sprintf(char *str, const char *fmt, ...) {
    s32 ret;
    va_list ap;
    FILE f;

    f._flags = 0x0008 | 0x0200;
    f._bf._base = f._p = (unsigned char *)str;
    f._bf._size = f._w = 0x7fffffff;
    f._data = _impure_ptr;
    (ap = ((va_list)__builtin_next_arg( fmt) - (__builtin_args_info(2) < 8 ? (8 - __builtin_args_info(2)) * 8 : 0)));
    ret = vfprintf(&f, fmt, ap);
    *f._p = 0;
    return ret;
}
