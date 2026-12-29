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
