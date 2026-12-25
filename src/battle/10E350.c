#include "common.h"
#include "battle.h"

extern s32 D_0016187C;
extern char D_001663A0[];
extern char D_001663A8[];

void func_0010E350(s16 x, s32 y) {
    mDebugPrint((x << 16) | y, (D_0016187C & 0x1F) < 16 ? D_001663A0 : D_001663A8);
    NO_TAIL_CALL();
}
