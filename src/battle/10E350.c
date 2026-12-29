#include "common.h"
#include "battle.h"

extern s32 btlVblankCount;
extern char D_001663A0[];
extern char D_001663A8[];

void DbgBtlPrintCursor(s16 x, s32 y) {
    mDebugPrint((x << 16) | y, (btlVblankCount & 0x1F) < 16 ? D_001663A0 : D_001663A8);
    NO_TAIL_CALL();
}
