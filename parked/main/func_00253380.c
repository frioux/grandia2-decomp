/* score 315, 14 rows differ: same size, different instructions. */
#include "common.h"

typedef struct {
    s32 d[22];
    void *src;
    u32 size;
} T;
extern void *memcpy(void *, const void *, u32);

u32 func_00253380(T *dst, T *src) {
    T *head = dst++;

    *head = *src;
    memcpy(dst, src->src, src->size);
    return (src->size + 0x25F) >> 9;
}

