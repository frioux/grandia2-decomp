/* score 730, 31 rows differ: same size, different instructions. */
#include "common.h"

extern u32 *vifDmaTagPtr;
extern u32 *gsPacketPtr;
extern u32 *vifUnpackCodePtr;
extern s32 vifUnpackCount;
extern s32 vifUnpackAddr;
extern s32 vifUnpackTotalBytes;
extern char D_003FD610[];
extern s32 printf(const char *, ...);
extern void vifSplitDmaTag(void);

void vifUnpackEnd(s32 reg) {
    vifUnpackTotalBytes += ((s16) gsPacketPtr) - ((s32) vifUnpackCodePtr);
    *vifUnpackCodePtr = (vifUnpackAddr | ((reg | 0x60) << 24)) | ((vifUnpackCount << 16) | 0x8000);
    do {
        vifUnpackAddr += vifUnpackCount;
    }
    while (0);
    if (vifUnpackAddr >= 0x100u) {
        printf(D_003FD610);
        for (;;) {
        }
    }
    if ((gsPacketPtr - vifDmaTagPtr) > 0x32000) {
        vifSplitDmaTag();
    }
}
