#include "common.h"

extern u8 *D_0023A358; /* the save data */
void ScriptVarWrite(u8 width, u16 offset, u32 value);

/* Variable 0x120 = whether the save data's count `index` is not zero. */
void SaveCountTest(s16 index) {
    if (((s8 *)D_0023A358 + index)[0x24]) {
        ScriptVarWrite(2, 0x120, 1);
    } else {
        ScriptVarWrite(2, 0x120, 0);
    }
}

void SaveCountAdd(s16 index) {
    s8 *count = (s8 *)D_0023A358 + 0x24;

    if (count[index] < 99) {
        count[index]++;
    }
}

void SaveCountRemove(s16 index) {
    s8 *count = (s8 *)D_0023A358 + 0x24;

    if (count[index]) {
        count[index]--;
    }
}

/* Variable 0x120 = the save data's word at +4. */
void SaveWordToVar(void) {
    ScriptVarWrite(2, 0x120, *(s32 *)(D_0023A358 + 4));
}
