#include "common.h"

extern s32 vifUnpackAddr;
extern u32 *gsPacketPtr;

void vifAddMscnt(void) {
    *gsPacketPtr++ = 0x17000000;
    vifUnpackAddr = 0;
}
