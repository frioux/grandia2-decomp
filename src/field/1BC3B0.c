#include "common.h"
#include "field_heap.h"
#include "slots.h"

extern s32 FieldAfsLoadPartitionRetry(s32, s32, s32, s32);
/* files loaded one after another into one buffer */
extern s32 gMenuFileBuffer;
extern s32 gMenuFilePartition;
extern s32 gMenuFileBufferUsed;

s32 MenuLoadPartition(s32 arg0, s32 arg1) {
    s32 slot;

    FieldAfsLoadPartitionRetry(gMenuFilePartition, arg0, gMenuFileBuffer + gMenuFileBufferUsed, arg1);
    gMenuFileBufferUsed += afsGetPartitionState(gMenuFilePartition);
    slot = gMenuFilePartition;
    gMenuFilePartition = slot + 1;
    return slot;
}

extern u8 *gTextBufferBlock;
extern u8 *gTextWork;
extern u8 *gMcWork;
extern u8 *gFieldCompassSprites;
extern u8 *gCompassTextBuffer;
extern u8 *gMsgBuiltBuffer;
extern u8 *gPartyInitBuffer;

void TextBuffersAlloc(void) {
    u8 *p;

    gTextBufferBlock = FieldHeapAlloc(0x40000);
    (*(void *(**)(void *, s32, u32))memsetSlot)(gTextBufferBlock, 0, 0x40000);
    p = gTextBufferBlock;
    gTextWork = p;
    p += 0x2D000;
    gMcWork = p;
    p += 0x400;
    gFieldCompassSprites = p;
    p += 0x400;
    gCompassTextBuffer = p;
    p += 0x400;
    gMsgBuiltBuffer = p;
    p += 0x400;
    gPartyInitBuffer = p;
}
