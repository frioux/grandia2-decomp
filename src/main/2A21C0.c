/* Third-party library code (newlib): see THIRD_PARTY.md. */
#include "common.h"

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
extern char *__malloc_sbrk_base;
extern struct mallinfo __malloc_current_mallinfo;
void __malloc_lock(void *);
void __malloc_unlock(void *);
s64 __muldi3(s64, s64);
s32 _malloc_trim_r(void *, u32);
s32 _sbrk_r(s32 *, s32);
typedef struct malloc_chunk Chunk;
typedef s64 Long;
Long __udivdi3(Long, Long);
s32 _malloc_trim_r(void *reent, u32 pad) {
    Long top_size;
    Long extra;
    char *current_brk;
    char *new_brk;

    __malloc_lock(reent);
    top_size = (((Chunk *)((char *)&__malloc_av_[2] - 8))->fd)->size & ~3;
    extra = __muldi3(__udivdi3(top_size - pad - 16 + 4095, 4096) - 1, 4096);
    if (extra < 4096) {
        __malloc_unlock(reent);
        return 0;
    }
    current_brk = _sbrk_r(reent, 0);
    if (current_brk != (char *)(((Chunk *)((char *)&__malloc_av_[2] - 8))->fd) + top_size) {
        __malloc_unlock(reent);
        return 0;
    }
    new_brk = _sbrk_r(reent, -extra);
    if (new_brk == (char *)0xFFFFFFFF) {
        current_brk = _sbrk_r(reent, 0);
        top_size = current_brk - (char *)(((Chunk *)((char *)&__malloc_av_[2] - 8))->fd);
        if (top_size >= 16) {
            __malloc_current_mallinfo.arena = current_brk - __malloc_sbrk_base;
            (((Chunk *)((char *)&__malloc_av_[2] - 8))->fd)->size = top_size | 1;
        }
        __malloc_unlock(reent);
        return 0;
    }
    (((Chunk *)((char *)&__malloc_av_[2] - 8))->fd)->size = (top_size - extra) | 1;
    __malloc_current_mallinfo.arena -= extra;
    __malloc_unlock(reent);
    return 1;
}
