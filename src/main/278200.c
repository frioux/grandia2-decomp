#include "common.h"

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

typedef struct  {
    u8 pad[0x180004];
    s32 left;
} B;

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
