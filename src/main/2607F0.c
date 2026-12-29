#include "common.h"

extern u32 vifUnpackTotalBytes;
extern s32 *vifDirectCodePtr;
extern s32 vifDirectCount;

s32 vifGetRemainingQwc(void) {
    return 0x20000 - ((u32) vifUnpackTotalBytes >> 4);
}

void vifDirectEnd(void) {
    *vifDirectCodePtr = vifDirectCount | 0x51000000;
}

extern u32 *vifDmaTagPtr; /* the start of the packet */
extern u32 *gsPacketPtr;
extern u32 *vifUnpackCodePtr; /* the VIF UNPACK code being written */
extern u32 vifUnpackCount;  /* quadwords the unpack writes */
extern u32 vifUnpackAddr;  /* the VU memory address it writes to */
extern char D_003FD610[];
extern s32 printf(const char *, ...);
extern void vifSplitDmaTag(void);

/* close the open VIF UNPACK: fill in its code now that its length is known */
void vifUnpackEnd(u32 format) {
    vifUnpackTotalBytes += (u8 *)gsPacketPtr - (u8 *)vifUnpackCodePtr;
    *vifUnpackCodePtr = vifUnpackAddr | (((format | 0x60) << 24) | ((vifUnpackCount << 16) | 0x8000));
    vifUnpackAddr += vifUnpackCount;
    if (vifUnpackAddr >= 0x100) {
        printf(D_003FD610);
        for (;;) {
        }
    }
    if (gsPacketPtr - vifDmaTagPtr > 0x32000) {
        vifSplitDmaTag();
    }
}

extern volatile s32 vifBuildIndex;
extern volatile s32 vifBufferState[];
extern volatile u8 vifPacketData[][0x200000];
extern void DisableIntc(s32);
extern void EnableIntc(s32);

/* Wait for a free buffer and begin a packet in it, or go on with the open one. */
s32 vifPacketBegin(void) {
again:
    if (vifBufferState[vifBuildIndex] == 0 || vifBufferState[vifBuildIndex] == 4) {
        DisableIntc(2);
        vifBufferState[vifBuildIndex] = 1;
        gsPacketPtr = vifDmaTagPtr = (u32 *) vifPacketData[vifBuildIndex];
        EnableIntc(2);
    } else if (vifBufferState[vifBuildIndex] == 1) {
        gsPacketPtr = vifDmaTagPtr;
    } else {
        goto again;
    }
    vifUnpackTotalBytes = 0;
    return vifBuildIndex;
}
