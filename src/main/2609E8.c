#include "common.h"

/* The VIF packet being built: gsPacketPtr is where the next word goes. */
typedef int u128 __attribute__((mode(TI)));
typedef union {
    u128 q;
    u32 w[4];
} Qword;

extern u32 *gsPacketPtr;
extern u32 *vifDmaTagPtr;
extern u32 *vifRecordEndPtr;
extern u32 *vifRecordStart;
extern s32 vifUnpackAddr;

void vifRecordBegin(void) {
    vifRecordStart = vifRecordEndPtr = gsPacketPtr;
}

void vifAddRefTag(u32 a, u32 b) {
    u32 *p = gsPacketPtr;

    ((Qword *)p)->q = 0;
    ((Qword *)p)->w[0] = b | 0x30000000;
    ((Qword *)p)->w[1] = a;
    p += 4;
    gsPacketPtr = p;
    vifDmaTagPtr = p;
}

void vifAddCntTag(void) {
    u32 *p = gsPacketPtr;

    ((Qword *)p)->q = 0;
    ((Qword *)p)->w[0] = 0x10000000;
    p += 4;
    vifUnpackAddr = 0;
    gsPacketPtr = p;
}

extern s32 vifUnpackAddr;

s32 vifResetUnpackAddr(void) {
    s32 ret;

    vifUnpackAddr = 0;
    return ret;
}
