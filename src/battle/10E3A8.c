#include "common.h"
#include "battle.h"

extern char D_001663B0[];
extern char D_001663B8[];

void DbgBtlPrintOnOff(s16 x, s32 y, s32 on) {
    mDebugPrint((x << 16) | y, !on ? D_001663B0 : D_001663B8, on);
    NO_TAIL_CALL();
}
