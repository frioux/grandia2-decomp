#include "common.h"

extern void vifAlignQword();
extern s32 vifRecordEndPtr;
extern s32 gsPacketPtr;

void vifRecordEnd(void) {
    vifAlignQword();
    vifRecordEndPtr = gsPacketPtr;
}

extern volatile s32 vifBuildIndex;
extern volatile s32 vifBufferState[];

void vifWaitPacketSent(void) {
    s32 i;

    while (vifBufferState[vifBuildIndex ^ 1] == 2) {
        for (i = 0; i < 100 && vifBufferState[vifBuildIndex ^ 1] == 2; i++) {
        }
    }
}

typedef unsigned int u128_ __attribute__((mode(TI)));
typedef union {
    u128_ all;
    u32 word[4];
} DmaTag;
extern DmaTag *vifDmaTagPtr, *vifPacketEndTag;
extern s32 vifReadyIndex;
extern u8 vifPacketData[][0x200000];
extern s32 vifPacketWords;
extern char D_003FD658[];
extern s32 printf(const char *, ...);

s32 vifPacketEnd(void) {
    DmaTag *tag = vifDmaTagPtr;
    s32 used;

    tag->all = 0;
    tag->word[0] = 0x70000000;
    vifBufferState[vifBuildIndex] = 2;
    used = (u8 *) tag - (u8 *) vifPacketData;
    vifReadyIndex = vifBuildIndex;
    vifPacketEndTag = tag;
    if ((used - (vifBuildIndex << 21)) >> 2 > 0x80000) {
        printf(D_003FD658);
    }
    vifPacketWords = (used - (vifBuildIndex << 21)) >> 2;
    vifBuildIndex ^= 1;
    return used - (vifBuildIndex << 21);
}
