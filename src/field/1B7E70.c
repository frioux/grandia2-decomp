#include "common.h"

extern void ScriptVarWrite(u8 width, u16 offset, u32 value);
extern u8 *D_0023A358;

void func_001B7E70(void) {
    ScriptVarWrite(2, 0x120, D_0023A358[0x668] + 1);
}
