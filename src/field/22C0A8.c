#include "common.h"

extern s32 ScriptVarRead(s32, s32);
extern s16 D_0023B380;
extern s16 D_0023B382;

void func_0022C0A8(void) {
    if (D_0023B380 == 0) {
        D_0023B380 = 1;
        D_0023B382 = ScriptVarRead(0, 0x13) & 7;
    }
}
