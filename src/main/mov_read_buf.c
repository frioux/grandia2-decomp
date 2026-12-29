/* The movie's read buffer. */
#include "common.h"

typedef struct {
    u8 data[0x180000];
    s32 read;
    s32 write;
    s32 size;
} Ring;

typedef struct {
    u8 unk0[0x180004];
    s32 left;
} B;

s32 readBufCreate(void *arg0) {
    *((s32 *) (((u8 *) arg0) + 0x180008)) = 0x180000;
    *((s32 *) (((u8 *) arg0) + 0x180000)) = 0;
    *((s32 *) (((u8 *) arg0) + 0x180004)) = 0;
    return 0;
}

void readBufDelete(void) {
}

s32 readBufBeginPut(Ring *ring, u8 **out) {
    s32 space = ring->size - ring->write;

    if (space != 0) {
        *out = (u8 *)ring + ring->read;
    }
    return space;
}

void readBufEndPut(Ring *ring, s32 n) {
    s32 size = ring->size;
    s32 write = ring->write;
    s32 space = size - write;
    s32 take = n < space ? n : space;

    ring->read = (ring->read + take) % size;
    ring->write = write + take;
}

s32 readBufBeginGet(void *arg0, void **arg1) {
    s32 temp_a0;
    s32 temp_a2;

    temp_a2 = *(s32 *)((u8 *)(arg0) + 0x180004);
    if (temp_a2 != 0) {
        temp_a0 = *(s32 *)((u8 *)(arg0) + 0x180008);
        *arg1 = arg0 + ((s32) ((*(s32 *)((u8 *)(arg0) + 0x180000) - temp_a2) + temp_a0) % temp_a0);
    }
    return temp_a2;
}

void readBufEndGet(B *b, s32 n) {
    s32 take = b->left;
    s32 have = take;
    s32 m;
    int less;

    /* from the permuter: nothing plainer gets these registers */
    do { if (b) { m = n; less = m < take; } else { m = n; less = m < take; } } while (0);
    if (less) {
        take = n;
    }
    b->left = have - take;
}
