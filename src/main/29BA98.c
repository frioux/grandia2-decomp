#include "common.h"

struct _reent;
void func_0029AF60(void *);
void func_0029AF68(void *);
void func_002A1EA0(struct _reent *, void *);
typedef u32 INTERNAL_SIZE_T;
typedef u32 size_t;
struct malloc_chunk {
    INTERNAL_SIZE_T prev_size;
    INTERNAL_SIZE_T size;
    struct malloc_chunk *fd;
    struct malloc_chunk *bk;
};
typedef struct malloc_chunk *mchunkptr;
typedef struct malloc_chunk *mbinptr;
struct _reent;
extern mbinptr D_003FA2A8[128 * 2 + 2];
void *memcpy(void *, const void *, size_t);
void *func_0029A678(struct _reent *, size_t);
void *func_0029BA98(struct _reent *reent_ptr, void *oldmem, size_t bytes) {
    INTERNAL_SIZE_T nb;
    mchunkptr oldp;
    INTERNAL_SIZE_T oldsize;
    mchunkptr newp;
    INTERNAL_SIZE_T newsize;
    void *newmem;
    mchunkptr next;
    INTERNAL_SIZE_T nextsize;
    mchunkptr prev;
    INTERNAL_SIZE_T prevsize;
    mchunkptr remainder;
    INTERNAL_SIZE_T remainder_size;
    mchunkptr bck;
    mchunkptr fwd;

    if (oldmem == 0)
        return func_0029A678(reent_ptr, bytes);

    func_0029AF60(reent_ptr);

    newp = oldp = ((mchunkptr)((char *)(oldmem) - 2 * (sizeof(INTERNAL_SIZE_T))));
    newsize = oldsize = ((oldp)->size & ~((0x1 | 0x2)));

    nb = (((long)((bytes) + ((sizeof(INTERNAL_SIZE_T)) + (16 - 1))) <   (long)((sizeof(struct malloc_chunk)) + (16 - 1))) ? (sizeof(struct malloc_chunk)) :    (((bytes) + ((sizeof(INTERNAL_SIZE_T)) + (16 - 1))) & ~((16 - 1))));

    if ((long)(oldsize) < (long)(nb)) {
        next = ((mchunkptr)(((char *)(oldp)) + ( oldsize)));
        if (next == (((mbinptr)((char *)&(D_003FA2A8[2 * (0) + 2]) - 2 * (sizeof(INTERNAL_SIZE_T))))->fd) || !((((mchunkptr)(((char *)(next)) + ((next)->size & ~0x1)))->size) & 0x1)) {
            nextsize = ((next)->size & ~((0x1 | 0x2)));

            if (next == (((mbinptr)((char *)&(D_003FA2A8[2 * (0) + 2]) - 2 * (sizeof(INTERNAL_SIZE_T))))->fd)) {
                if ((long)(nextsize + newsize) >= (long)(nb + (sizeof(struct malloc_chunk)))) {
                    newsize += nextsize;
                    (((mbinptr)((char *)&(D_003FA2A8[2 * (0) + 2]) - 2 * (sizeof(INTERNAL_SIZE_T))))->fd) = ((mchunkptr)(((char *)(oldp)) + ( nb)));
                    (((((mbinptr)((char *)&(D_003FA2A8[2 * (0) + 2]) - 2 * (sizeof(INTERNAL_SIZE_T))))->fd))->size = ( (newsize - nb) | 0x1));
                    ((oldp)->size = (((oldp)->size & 0x1) | ( nb)));
                    func_0029AF68(reent_ptr);
                    return ((void *)((char *)(oldp) + 2 * (sizeof(INTERNAL_SIZE_T))));
                }
            } else if (((long)(nextsize + newsize) >= (long)(nb))) {
                {                                                                                bck = next->bk;                                                                    fwd = next->fd;                                                                    fwd->bk =  bck;                                                                   bck->fd =  fwd;                                                                };
                newsize += nextsize;
                goto split;
            }
        } else {
            next = 0;
            nextsize = 0;
        }

        if (!((oldp)->size & 0x1)) {
            prev = ((mchunkptr)(((char *)(oldp)) - ((oldp)->prev_size)));
            prevsize = ((prev)->size & ~((0x1 | 0x2)));

            if (next != 0) {
                if (next == (((mbinptr)((char *)&(D_003FA2A8[2 * (0) + 2]) - 2 * (sizeof(INTERNAL_SIZE_T))))->fd)) {
                    if ((long)(nextsize + prevsize + newsize) >= (long)(nb + (sizeof(struct malloc_chunk)))) {
                        {                                                                                bck = prev->bk;                                                                    fwd = prev->fd;                                                                    fwd->bk =  bck;                                                                   bck->fd =  fwd;                                                                };
                        newp = prev;
                        newsize += prevsize + nextsize;
                        newmem = ((void *)((char *)(newp) + 2 * (sizeof(INTERNAL_SIZE_T))));
                        do {                                                                            INTERNAL_SIZE_T mcsz = ( oldsize - (sizeof(INTERNAL_SIZE_T)));                                              if(mcsz <= 9*sizeof(mcsz)) {                                                    INTERNAL_SIZE_T* mcsrc = (INTERNAL_SIZE_T*) ( oldmem);                            INTERNAL_SIZE_T* mcdst = (INTERNAL_SIZE_T*) (newmem);                           if(mcsz >= 5*sizeof(mcsz)) {     *mcdst++ = *mcsrc++;                                                          *mcdst++ = *mcsrc++;                           if(mcsz >= 7*sizeof(mcsz)) {   *mcdst++ = *mcsrc++;                                                          *mcdst++ = *mcsrc++;                             if(mcsz >= 9*sizeof(mcsz)) { *mcdst++ = *mcsrc++;                                                          *mcdst++ = *mcsrc++; }}}                                                      *mcdst++ = *mcsrc++;                                                          *mcdst++ = *mcsrc++;                                                          *mcdst   = *mcsrc  ;                       } else memcpy(newmem,  oldmem, mcsz);                                      } while(0);
                        (((mbinptr)((char *)&(D_003FA2A8[2 * (0) + 2]) - 2 * (sizeof(INTERNAL_SIZE_T))))->fd) = ((mchunkptr)(((char *)(newp)) + ( nb)));
                        (((((mbinptr)((char *)&(D_003FA2A8[2 * (0) + 2]) - 2 * (sizeof(INTERNAL_SIZE_T))))->fd))->size = ( (newsize - nb) | 0x1));
                        ((newp)->size = (((newp)->size & 0x1) | ( nb)));
                        func_0029AF68(reent_ptr);
                        return newmem;
                    }
                } else if (((long)(nextsize + prevsize + newsize) >= (long)(nb))) {
                    {                                                                                bck = next->bk;                                                                    fwd = next->fd;                                                                    fwd->bk =  bck;                                                                   bck->fd =  fwd;                                                                };
                    {                                                                                bck = prev->bk;                                                                    fwd = prev->fd;                                                                    fwd->bk =  bck;                                                                   bck->fd =  fwd;                                                                };
                    newp = prev;
                    newsize += nextsize + prevsize;
                    newmem = ((void *)((char *)(newp) + 2 * (sizeof(INTERNAL_SIZE_T))));
                    do {                                                                            INTERNAL_SIZE_T mcsz = ( oldsize - (sizeof(INTERNAL_SIZE_T)));                                              if(mcsz <= 9*sizeof(mcsz)) {                                                    INTERNAL_SIZE_T* mcsrc = (INTERNAL_SIZE_T*) ( oldmem);                            INTERNAL_SIZE_T* mcdst = (INTERNAL_SIZE_T*) (newmem);                           if(mcsz >= 5*sizeof(mcsz)) {     *mcdst++ = *mcsrc++;                                                          *mcdst++ = *mcsrc++;                           if(mcsz >= 7*sizeof(mcsz)) {   *mcdst++ = *mcsrc++;                                                          *mcdst++ = *mcsrc++;                             if(mcsz >= 9*sizeof(mcsz)) { *mcdst++ = *mcsrc++;                                                          *mcdst++ = *mcsrc++; }}}                                                      *mcdst++ = *mcsrc++;                                                          *mcdst++ = *mcsrc++;                                                          *mcdst   = *mcsrc  ;                       } else memcpy(newmem,  oldmem, mcsz);                                      } while(0);
                    goto split;
                }
            }

            if (prev != 0 && (long)(prevsize + newsize) >= (long)nb) {
                {                                                                                bck = prev->bk;                                                                    fwd = prev->fd;                                                                    fwd->bk =  bck;                                                                   bck->fd =  fwd;                                                                };
                newp = prev;
                newsize += prevsize;
                newmem = ((void *)((char *)(newp) + 2 * (sizeof(INTERNAL_SIZE_T))));
                do {                                                                            INTERNAL_SIZE_T mcsz = ( oldsize - (sizeof(INTERNAL_SIZE_T)));                                              if(mcsz <= 9*sizeof(mcsz)) {                                                    INTERNAL_SIZE_T* mcsrc = (INTERNAL_SIZE_T*) ( oldmem);                            INTERNAL_SIZE_T* mcdst = (INTERNAL_SIZE_T*) (newmem);                           if(mcsz >= 5*sizeof(mcsz)) {     *mcdst++ = *mcsrc++;                                                          *mcdst++ = *mcsrc++;                           if(mcsz >= 7*sizeof(mcsz)) {   *mcdst++ = *mcsrc++;                                                          *mcdst++ = *mcsrc++;                             if(mcsz >= 9*sizeof(mcsz)) { *mcdst++ = *mcsrc++;                                                          *mcdst++ = *mcsrc++; }}}                                                      *mcdst++ = *mcsrc++;                                                          *mcdst++ = *mcsrc++;                                                          *mcdst   = *mcsrc  ;                       } else memcpy(newmem,  oldmem, mcsz);                                      } while(0);
                goto split;
            }
        }

        newmem = func_0029A678(reent_ptr, bytes);

        if (newmem == 0) {
            func_0029AF68(reent_ptr);
            return 0;
        }

        if ((newp = ((mchunkptr)((char *)(newmem) - 2 * (sizeof(INTERNAL_SIZE_T))))) == ((mchunkptr)(((char *)(oldp)) + ((oldp)->size & ~0x1)))) {
            newsize += ((newp)->size & ~((0x1 | 0x2)));
            newp = oldp;
            goto split;
        }

        do {                                                                            INTERNAL_SIZE_T mcsz = ( oldsize - (sizeof(INTERNAL_SIZE_T)));                                              if(mcsz <= 9*sizeof(mcsz)) {                                                    INTERNAL_SIZE_T* mcsrc = (INTERNAL_SIZE_T*) ( oldmem);                            INTERNAL_SIZE_T* mcdst = (INTERNAL_SIZE_T*) (newmem);                           if(mcsz >= 5*sizeof(mcsz)) {     *mcdst++ = *mcsrc++;                                                          *mcdst++ = *mcsrc++;                           if(mcsz >= 7*sizeof(mcsz)) {   *mcdst++ = *mcsrc++;                                                          *mcdst++ = *mcsrc++;                             if(mcsz >= 9*sizeof(mcsz)) { *mcdst++ = *mcsrc++;                                                          *mcdst++ = *mcsrc++; }}}                                                      *mcdst++ = *mcsrc++;                                                          *mcdst++ = *mcsrc++;                                                          *mcdst   = *mcsrc  ;                       } else memcpy(newmem,  oldmem, mcsz);                                      } while(0);
        func_002A1EA0(reent_ptr, oldmem);
        func_0029AF68(reent_ptr);
        return newmem;
    }

split:
    if (newsize - nb >= (sizeof(struct malloc_chunk))) {
        remainder = ((mchunkptr)(((char *)(newp)) + ( nb)));
        remainder_size = newsize - nb;
        ((newp)->size = (((newp)->size & 0x1) | ( nb)));
        ((remainder)->size = ( remainder_size | 0x1));
        (((mchunkptr)(((char *)(remainder)) + ( remainder_size)))->size |= 0x1);
        func_002A1EA0(reent_ptr, ((void *)((char *)(remainder) + 2 * (sizeof(INTERNAL_SIZE_T)))));
    } else {
        ((newp)->size = (((newp)->size & 0x1) | ( newsize)));
        (((mchunkptr)(((char *)(newp)) + ( newsize)))->size |= 0x1);
    }

    func_0029AF68(reent_ptr);
    return ((void *)((char *)(newp) + 2 * (sizeof(INTERNAL_SIZE_T))));
}
