#include "common.h"

extern u32 *gsPacketPtr;
extern u32 vifUnpackAddr;

void vifAddFlusha(void) {
    *gsPacketPtr++ = 0x13000000;
}

void vifAlignQword(void) {
    while ((u32)gsPacketPtr & 0xF) {
        *gsPacketPtr++ = 0;
    }
}

void vifUnpackWord(u32 value) {
    *gsPacketPtr++ = vifUnpackAddr | 0x60018000;
    *gsPacketPtr++ = value;
    vifUnpackAddr++;
}
