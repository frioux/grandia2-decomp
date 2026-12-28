/* Third-party library code (newlib): see THIRD_PARTY.md. */
#include "common.h"

struct _reent;
void __malloc_lock(void *);
void __malloc_unlock(void *);
void _free_r(struct _reent *, void *);
s32 _malloc_trim_r(void *, u32);
typedef u32 INTERNAL_SIZE_T;
struct malloc_chunk {
    INTERNAL_SIZE_T prev_size;
    INTERNAL_SIZE_T size;
    struct malloc_chunk *fd;
    struct malloc_chunk *bk;
};
typedef struct malloc_chunk *mchunkptr;
typedef struct malloc_chunk *mbinptr;
struct _reent;
extern mbinptr __malloc_av_[128 * 2 + 2];
extern unsigned long __malloc_trim_threshold;
extern unsigned long __malloc_top_pad;
void _free_r(struct _reent *reent_ptr, void *mem) {
    mchunkptr p;
    INTERNAL_SIZE_T hd;
    INTERNAL_SIZE_T sz;
    s32 idx;
    mchunkptr next;
    INTERNAL_SIZE_T nextsz;
    INTERNAL_SIZE_T prevsz;
    mchunkptr bck;
    mchunkptr fwd;
    s32 islr;

    if (mem == 0)
        return;

    __malloc_lock(reent_ptr);

    p = ((mchunkptr)((char *)(mem) - 2 * (sizeof(INTERNAL_SIZE_T))));
    hd = p->size;

    sz = hd & ~0x1;
    next = ((mchunkptr)(((char *)(p)) + ( sz)));
    nextsz = ((next)->size & ~((0x1 | 0x2)));

    if (next == (((mbinptr)((char *)&(__malloc_av_[2 * (0) + 2]) - 2 * (sizeof(INTERNAL_SIZE_T))))->fd)) {
        sz += nextsz;

        if (!(hd & 0x1)) {
            prevsz = p->prev_size;
            p = ((mchunkptr)(((char *)(p)) + ( -prevsz)));
            sz += prevsz;
            { bck = p ->bk; fwd = p ->fd; fwd->bk = bck; bck->fd = fwd; };
        }

        ((p)->size = ( sz | 0x1));
        (((mbinptr)((char *)&(__malloc_av_[2 * (0) + 2]) - 2 * (sizeof(INTERNAL_SIZE_T))))->fd) = p;
        if ((unsigned long)(sz) >= (unsigned long)__malloc_trim_threshold)
            _malloc_trim_r(reent_ptr, __malloc_top_pad);
        __malloc_unlock(reent_ptr);
        return;
    }

    ((next)->size = ( nextsz));

    islr = 0;

    if (!(hd & 0x1)) {
        prevsz = p->prev_size;
        p = ((mchunkptr)(((char *)(p)) + ( -prevsz)));
        sz += prevsz;

        if (p->fd == (((mbinptr)((char *)&(__malloc_av_[2 * (1) + 2]) - 2 * (sizeof(INTERNAL_SIZE_T))))))
            islr = 1;
        else
            { bck = p ->bk; fwd = p ->fd; fwd->bk = bck; bck->fd = fwd; };
    }

    if (!((((mchunkptr)(((char *)(next)) + ( nextsz)))->size & 0x1))) {
        sz += nextsz;

        if (!islr && next->fd == (((mbinptr)((char *)&(__malloc_av_[2 * (1) + 2]) - 2 * (sizeof(INTERNAL_SIZE_T)))))) {
            islr = 1;
            { (((mbinptr)((char *)&(__malloc_av_[2 * (1) + 2]) - 2 * (sizeof(INTERNAL_SIZE_T)))))->fd = (((mbinptr)((char *)&(__malloc_av_[2 * (1) + 2]) - 2 * (sizeof(INTERNAL_SIZE_T)))))->bk = p; p ->fd = p ->bk = (((mbinptr)((char *)&(__malloc_av_[2 * (1) + 2]) - 2 * (sizeof(INTERNAL_SIZE_T))))); };
        } else
            { bck = next->bk; fwd = next->fd; fwd->bk = bck; bck->fd = fwd; };
    }

    ((p)->size = ( sz | 0x1));
    (((mchunkptr)((char *)(p) + ( sz)))->prev_size = ( sz));
    if (!islr)
        { if ( sz < 512) { idx = (((unsigned long)( sz)) >> 3); ((((mbinptr)((char *)&(__malloc_av_[2 * (0) + 2]) - 2 * (sizeof(INTERNAL_SIZE_T))))->size) |= ((unsigned long)1 << ( idx / 4))); bck = ((mbinptr)((char *)&(__malloc_av_[2 * ( idx) + 2]) - 2 * (sizeof(INTERNAL_SIZE_T)))); fwd = bck->fd; p ->bk = bck; p ->fd = fwd; fwd->bk = bck->fd = p; } else { idx = (((((unsigned long)( sz)) >> 9) == 0) ? (((unsigned long)( sz)) >> 3): ((((unsigned long)( sz)) >> 9) <= 4) ? 56 + (((unsigned long)( sz)) >> 6): ((((unsigned long)( sz)) >> 9) <= 20) ? 91 + (((unsigned long)( sz)) >> 9): ((((unsigned long)( sz)) >> 9) <= 84) ? 110 + (((unsigned long)( sz)) >> 12): ((((unsigned long)( sz)) >> 9) <= 340) ? 119 + (((unsigned long)( sz)) >> 15): ((((unsigned long)( sz)) >> 9) <= 1364) ? 124 + (((unsigned long)( sz)) >> 18): 126); bck = ((mbinptr)((char *)&(__malloc_av_[2 * ( idx) + 2]) - 2 * (sizeof(INTERNAL_SIZE_T)))); fwd = bck->fd; if ( fwd == bck) ((((mbinptr)((char *)&(__malloc_av_[2 * (0) + 2]) - 2 * (sizeof(INTERNAL_SIZE_T))))->size) |= ((unsigned long)1 << ( idx / 4))); else { while ( fwd != bck && sz < (( fwd)->size & ~((0x1 | 0x2)))) fwd = fwd->fd; bck = fwd->bk; } p ->bk = bck; p ->fd = fwd; fwd->bk = bck->fd = p; } };

    __malloc_unlock(reent_ptr);
}
