#pragma nosched
#include "common.h"

typedef struct {
    u8 pad0[0x1C];
    s32 *count1C;
    s32 *count20;
    s32 unk24;
    s32 unk28;
} Context;

extern Context *D_0023A878;

void func_00209718(void) {
    Context *context = D_0023A878;
    s32 top;

    do {
        top = context->unk24;
        *context->count1C = 0;
        context->unk28 = top;
    } while (0);
    *context->count20 = 0;
}
