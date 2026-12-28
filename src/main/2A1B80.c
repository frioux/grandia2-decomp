#include "common.h"

typedef struct {
    s32 x0;
    s32 count;
    void *data;
} H80F8;
void memset(void *, s32, s32);
H80F8 *func_0029A678(s32, s32);
H80F8 *func_002A1B80(s32 arg0, s32 arg1) {
    s32 size;
    H80F8 *h;

    size = arg1 * 0x58;
    h = func_0029A678(arg0, size + 0xC);
    if (h == ((void *)0)) {
        return ((void *)0);
    }
    h->count = arg1;
    h->x0 = 0;
    h->data = (u8 *)h + 0xC;
    memset(h->data, 0, size);
    return h;
}
