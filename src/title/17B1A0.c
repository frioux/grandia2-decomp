#include "common.h"

extern u8 *CardGetPort(s32 index);
extern s32 gCardState;

u8 *CardPortInfo(s32 index) {
    /* the original frame has 16 bytes of locals */
    s32 unused[4] __attribute__((unused));

    return CardGetPort(index) + 0x14;
}

s32 CardGetState(void) {
    return gCardState;
}
