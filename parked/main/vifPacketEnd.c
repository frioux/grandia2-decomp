/* 495: the disc works out the state slot before clearing the tag. */
#include "common.h"

typedef unsigned int u128_ __attribute__((mode(TI)));
extern u128_ *vifDmaTagPtr, *D_00820B84;
extern volatile s32 vifBuildIndex;
extern s32 vifReadyIndex;
extern volatile s32 vifBufferState[];
extern u8 vifPacketData[][0x200000];
extern s32 D_002E70DC;
extern char D_003FD658[];
extern s32 printf(const char *, ...);

s32 vifPacketEnd(void) {
    u128_ *tag = vifDmaTagPtr;
    s32 used;
    s32 i = vifBuildIndex;

    *tag = 0;
    used = (u8 *)tag - (u8 *)vifPacketData;
    vifReadyIndex = vifBuildIndex;
    vifBufferState[i] = 2;
    *(u32 *)tag = 0x70000000;
    D_00820B84 = tag;
    if ((used - (vifBuildIndex << 21)) >> 2 > 0x80000) {
        printf(D_003FD658);
    }
    D_002E70DC = (used - (vifBuildIndex << 21)) >> 2;
    vifBuildIndex ^= 1;
    return used - (vifBuildIndex << 21);
}
