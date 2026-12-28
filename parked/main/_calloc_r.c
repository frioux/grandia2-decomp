/* Third-party library code (newlib): see THIRD_PARTY.md. */
/* score 145 */
#include "common.h"

typedef u32 INTERNAL_SIZE_T;
struct malloc_chunk {
    INTERNAL_SIZE_T prev_size;
    INTERNAL_SIZE_T size;
    struct malloc_chunk *fd;
    struct malloc_chunk *bk;
};
typedef struct malloc_chunk *mchunkptr;
struct _reent;
void *memset(void *, s32, u32);
void *_malloc_r(struct _reent *, u32);
void *_calloc_r(struct _reent *reent_ptr, u32 n, u32 elem_size) {
    mchunkptr p;
    INTERNAL_SIZE_T csz;
    INTERNAL_SIZE_T sz = n * elem_size;
    void *mem;

    mem = _malloc_r(reent_ptr, sz);

    if (mem == 0) {
        return 0;
    } else {
        p = ((mchunkptr)((char *)(mem) - 2 * (sizeof(INTERNAL_SIZE_T))));
        csz = ((p)->size & ~(0x1 | 0x2));
        do { INTERNAL_SIZE_T mzsz = ( csz - (sizeof(INTERNAL_SIZE_T))); if(mzsz <= 9*sizeof(mzsz)) { INTERNAL_SIZE_T* mz = (INTERNAL_SIZE_T*) (mem); if(mzsz >= 5*sizeof(mzsz)) { *mz++ = 0; *mz++ = 0; if(mzsz >= 7*sizeof(mzsz)) { *mz++ = 0; *mz++ = 0; if(mzsz >= 9*sizeof(mzsz)) { *mz++ = 0; *mz++ = 0; }}} *mz++ = 0; *mz++ = 0; *mz = 0; } else memset((mem), 0, mzsz); } while(0);
        return mem;
    }
}
