#include "common.h"

struct __sFILE;
struct _reent;
void func_002A1CF0(struct _reent *);
s32 func_002A3C40(struct __sFILE *);
void func_002A1EA0(struct _reent *, void *);
s32 func_002A3C20(void);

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

struct _glue {
    struct _glue *_next;
    int _niobs;
    FILE *_iobs;
};

struct _atexit {
    struct _atexit *_next;
    int _ind;
    void (*_fns[32])(void);
};

struct __tm {
    int __tm_sec;
    int __tm_min;
    int __tm_hour;
    int __tm_mday;
    int __tm_mon;
    int __tm_year;
    int __tm_wday;
    int __tm_yday;
    int __tm_isdst;
};
struct _Bigint;

struct _reent {
    int _errno;
    FILE *_stdin;
    FILE *_stdout;
    FILE *_stderr;
    int _inc;
    char _emergency[25];
    int _current_category;
    const char *_current_locale;
    int __sdidinit;
    void (*__cleanup)(struct _reent *);
    struct _Bigint *_result;
    int _result_k;
    struct _Bigint *_p5s;
    struct _Bigint **_freelist;
    int _cvtlen;
    char *_cvtbuf;
    union {
        struct {
            unsigned int _rand_next;
            char *_strtok_last;
            char _asctime_buf[26];
            struct __tm _localtime_buf;
            int _gamma_signgam;
        } _reent;
        struct {
            unsigned char *_nextf[30];
            unsigned int _nmalloc[30];
        } _unused;
    } _new;
    struct _atexit *_atexit;
    struct _atexit _atexit0;
    void (**_sig_func)(int);
    struct _glue __sglue;
    FILE __sf[3];
};
extern struct _reent *D_003FA2A4;
s32 func_002A1A20(FILE *);
s32 func_002A2708(struct _reent *, s32 (*)(FILE *));
void func_002A2890(FILE *);
s32 func_002A3C40(FILE *fp) {
    do {
        if (fp->_data == 0)
            fp->_data = D_003FA2A4;
        if (!fp->_data->__sdidinit)
            func_002A1CF0(fp->_data);
    } while (0);

    fp->_r = 0;
    if (fp->_flags & 0x20)
        return -1;
    if ((fp->_flags & 0x4) == 0) {
        if ((fp->_flags & 0x10) == 0)
            return -1;
        if (fp->_flags & 0x8) {
            if (func_002A1A20(fp))
                return -1;
            fp->_flags &= ~0x8;
            fp->_w = 0;
            fp->_lbfsize = 0;
        }
        fp->_flags |= 0x4;
    } else {
        if (fp->_ub._base != ((void *)0)) {
            if (fp->_ub._base != fp->_ubuf)
                func_002A1EA0(fp->_data, fp->_ub._base);
            fp->_ub._base = ((void *)0);
            if ((fp->_r = fp->_ur) != 0) {
                fp->_p = fp->_up;
                return 0;
            }
        }
    }

    if (fp->_bf._base == ((void *)0))
        func_002A2890(fp);

    if (fp->_flags & (0x1 | 0x2))
        (void)func_002A2708(fp->_data, func_002A3C20);
    fp->_p = fp->_bf._base;
    fp->_r = (*fp->_read)(fp->_cookie, (char *)fp->_p, fp->_bf._size);
    fp->_flags &= ~0x2000;
    if (fp->_r <= 0) {
        if (fp->_r == 0)
            fp->_flags |= 0x20;
        else {
            fp->_r = 0;
            fp->_flags |= 0x40;
        }
        return -1;
    }
    return 0;
}
