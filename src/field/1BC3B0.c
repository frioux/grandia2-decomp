#include "common.h"
#include "field_heap.h"
#include "slots.h"

extern s32 FieldAfsLoadPartitionRetry(s32, s32, s32, s32);
/* files loaded one after another into one buffer */
extern s32 D_00246A88;
extern s32 D_00246A8C;
extern s32 D_00246A90;

s32 func_001BC3B0(s32 arg0, s32 arg1) {
    s32 slot;

    FieldAfsLoadPartitionRetry(D_00246A8C, arg0, D_00246A88 + D_00246A90, arg1);
    D_00246A90 += afsGetPartitionState(D_00246A8C);
    slot = D_00246A8C;
    D_00246A8C = slot + 1;
    return slot;
}

extern u8 *D_00236E18;
extern u8 *gTextWork;
extern u8 *gMcWork;
extern u8 *D_00239DB4;
extern u8 *D_00236E1C;
extern u8 *gMsgBuiltBuffer;
extern u8 *D_00236E3C;

void TextBuffersAlloc(void) {
    u8 *p;

    D_00236E18 = FieldHeapAlloc(0x40000);
    (*(void *(**)(void *, s32, u32))memsetSlot)(D_00236E18, 0, 0x40000);
    p = D_00236E18;
    gTextWork = p;
    p += 0x2D000;
    gMcWork = p;
    p += 0x400;
    D_00239DB4 = p;
    p += 0x400;
    D_00236E1C = p;
    p += 0x400;
    gMsgBuiltBuffer = p;
    p += 0x400;
    D_00236E3C = p;
}
