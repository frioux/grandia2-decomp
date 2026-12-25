// score 25: the disc adds 255 where this subtracts 1, and loads the count into v0
#include "common.h"

typedef struct {
    u8 count;
    s32 items[1];
} Queue;

extern Queue D_0023A3F8;
extern s32 D_002480C8;

s32 *func_00207E00(void) {
    u16 count = D_0023A3F8.count;
    u8 left = count;
    s32 i;

    if (left == 0) {
        return NULL;
    }
    D_0023A3F8.count = left - 1;
    D_002480C8 = D_0023A3F8.items[0];
    for (i = 0; i < count; i++) {
        D_0023A3F8.items[i] = D_0023A3F8.items[i + 1];
    }
    return &D_002480C8;
}
