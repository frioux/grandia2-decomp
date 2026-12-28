/* Third-party library code (libgcc, GPL with the GCC runtime library exception): see THIRD_PARTY.md. */
#include "common.h"

struct __sFILE;
struct _reent;
void _free_r(struct _reent *, void *);
s32 _sbrk_r(s32 *, s32);
void malloc_extend_top(void *, u32);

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

struct mallinfo {
    int arena;
    int ordblks;
    int smblks;
    int hblks;
    int hblkhd;
    int usmblks;
    int fsmblks;
    int uordblks;
    int fordblks;
    int keepcost;
};

struct malloc_chunk {
    u32 prev_size;
    u32 size;
    struct malloc_chunk *fd;
    struct malloc_chunk *bk;
};
extern struct malloc_chunk *__malloc_av_[128 * 2 + 2];
extern unsigned long __malloc_top_pad;
extern char *__malloc_sbrk_base;
extern unsigned long __malloc_max_sbrked_mem;
extern unsigned long __malloc_max_total_mem;
extern struct mallinfo __malloc_current_mallinfo;
typedef struct malloc_chunk *mchunkptr;
void malloc_extend_top(void *reent_ptr, u32 nb) {
    char *brk;
    u32 front_misalign;
    u32 correction;
    char *new_brk;
    u32 top_size;
    mchunkptr old_top = (__malloc_av_[2]);
    u32 old_top_size = old_top->size & ~3;
    char *old_end = (char *)old_top + old_top_size;
    u32 sbrk_size = nb + __malloc_top_pad + 16;
    u64 pagesz = 4096;

    if (__malloc_sbrk_base != (char *)-1) {
        sbrk_size = (sbrk_size + (pagesz - 1)) & ~(pagesz - 1);
    }

    brk = _sbrk_r(reent_ptr, sbrk_size);

    if (brk == (char *)-1 || (brk < old_end && old_top != ((mchunkptr)__malloc_av_))) {
        return;
    }

    __malloc_current_mallinfo.arena += sbrk_size;

    if (brk == old_end) {
        top_size = sbrk_size + old_top_size;
        (__malloc_av_[2])->size = top_size | 1;
    } else {
        if (__malloc_sbrk_base == (char *)-1) {
            __malloc_sbrk_base = brk;
        } else {
            __malloc_current_mallinfo.arena += brk - old_end;
        }

        front_misalign = (u32)(brk + 8) & 15;
        if (front_misalign > 0) {
            correction = 16 - front_misalign;
            brk += correction;
        } else {
            correction = 0;
        }

        correction += pagesz - ((u32)(brk + sbrk_size) & (pagesz - 1));

        new_brk = _sbrk_r(reent_ptr, correction);
        if (new_brk == (char *)-1) {
            return;
        }

        __malloc_current_mallinfo.arena += correction;

        (__malloc_av_[2]) = (mchunkptr)brk;
        top_size = new_brk - brk + correction;
        (__malloc_av_[2])->size = top_size | 1;

        if (old_top != ((mchunkptr)__malloc_av_)) {
            if (old_top_size < 16) {
                (__malloc_av_[2])->size = 1;
                return;
            }
            old_top_size = (old_top_size - 12) & ~15;
            old_top->size = (old_top->size & 1) | old_top_size;
            ((mchunkptr)((char *)old_top + old_top_size))->size = 5;
            ((mchunkptr)((char *)old_top + old_top_size + 4))->size = 5;
            if (old_top_size >= 16) {
                _free_r(reent_ptr, (char *)old_top + 8);
            }
        }
    }

    if ((u64)__malloc_current_mallinfo.arena > __malloc_max_sbrked_mem) {
        __malloc_max_sbrked_mem = __malloc_current_mallinfo.arena;
    }
    if ((u64)__malloc_current_mallinfo.arena > __malloc_max_total_mem) {
        __malloc_max_total_mem = __malloc_current_mallinfo.arena;
    }
}
