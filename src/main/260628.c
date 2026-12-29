#include "common.h"

extern u32 *gsPacketPtr;
extern s32 vifUnpackCount;

void vifUnpackAddWords(u32 *src, s32 n) {
    s32 i;

    vifUnpackCount += n;
    for (i = 0; i < n; i++) {
        *gsPacketPtr++ = *src++;
    }
}

void vifUnpackAddVec3(u32 *src, s32 n) {
    s32 i;
    s32 j;

    vifUnpackCount += n;
    for (i = 0; i < n; i++) {
        for (j = 0; j < 3; j++) {
            *gsPacketPtr++ = *src++;
        }
    }
}

void vifUnpackAddVec2(u32 *src, s32 n) {
    s32 i;
    s32 j;

    vifUnpackCount += n;
    for (i = 0; i < n; i++) {
        for (j = 0; j < 2; j++) {
            *gsPacketPtr++ = *src++;
        }
    }
}

typedef unsigned int u128 __attribute__((mode(TI)));
typedef union {
    u128 q;
    u32 w[4];
} Qword;

extern Qword *vifDmaTagPtr;
extern void vifAlignQword(void);

void vifSplitDmaTag(void) {
    Qword *p;
    Qword *start;

    vifAlignQword();
    start = vifDmaTagPtr;
    p = (Qword *) gsPacketPtr;
    start->w[0] = ((((u8 *) p - (u8 *) start) >> 4) - 1) | 0x10000000;
    vifDmaTagPtr = p;
    p->q = 0;
    start = p + 1;
    p->w[0] = 0x10000000;
    gsPacketPtr = (u32 *) start;
}
