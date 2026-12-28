#include "common.h"

extern u32 *gsPacketPtr;
extern u32 D_00820B98;

void func_00260408(void) {
    *gsPacketPtr++ = 0x13000000;
}

void func_00260428(void) {
    while ((u32)gsPacketPtr & 0xF) {
        *gsPacketPtr++ = 0;
    }
}

void func_00260468(u32 value) {
    *gsPacketPtr++ = D_00820B98 | 0x60018000;
    *gsPacketPtr++ = value;
    D_00820B98++;
}
