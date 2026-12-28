#include "common.h"

extern s32 D_00820B98;
extern u32 *gsPacketPtr;

void func_002603B8(void) {
    *gsPacketPtr++ = 0x17000000;
    D_00820B98 = 0;
}
