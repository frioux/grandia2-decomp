#include "common.h"

struct __sFILE;
struct _reent;
s32 func_0029C140(void);
s32 func_0029C148(const char *, const char *, ...);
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
extern struct _reent *D_003FA2A4;
s32 func_0029C6E4(const char *);
s32 func_0029F8C0(FILE *, const char *, va_list);
s32 func_0029C148(const char *str, const char *fmt, ...) {
    s32 ret;
    va_list ap;
    FILE f;

    f._flags = 0x0004;
    f._bf._base = f._p = (unsigned char *)str;
    f._bf._size = f._r = func_0029C6E4(str);
    f._read = func_0029C140;
    f._ub._base = ((void *)0);
    f._lb._base = ((void *)0);
    f._data = D_003FA2A4;
    (ap = ((va_list)__builtin_next_arg( fmt) -                                                (__builtin_args_info(2) < 8 ? (8 - __builtin_args_info(2)) * 8 : 0)));
    ret = func_0029F8C0(&f, fmt, ap);
    return ret;
}
