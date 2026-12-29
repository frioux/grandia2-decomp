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
