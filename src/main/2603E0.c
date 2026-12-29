#include "common.h"

extern s32 vifUnpackAddr;
extern u32 *gsPacketPtr;

void vifAddMscal(void) {
    *gsPacketPtr++ = 0x14000000;
    vifUnpackAddr = 0;
}
