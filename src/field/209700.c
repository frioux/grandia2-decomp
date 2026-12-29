#include "common.h"

extern void *gMdlPool;

void MdlPoolResetData(void) {
    *(s32 *)((u8 *)(gMdlPool) + 0x40) = (s32) *(s32 *)((u8 *)(gMdlPool) + 0x3C);
}

#pragma nosched
typedef struct {
    u8 pad0[0x1C];
    s32 *count1C;
    s32 *count20;
    s32 unk24;
    s32 unk28;
} Context;

void MdlPoolReset(void) {
    Context *context = gMdlPool;
    s32 top;
    s32 zero = 0;

    do {
        top = context->unk24;
        *context->count1C = 0;
        context->unk28 = top;
    } while (zero);
    *context->count20 = zero;
}
