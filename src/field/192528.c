#include "common.h"
#include "field_save.h"

void ScriptVarWrite(u8 width, u16 offset, u32 value);

/* Variable 0x120 = whether the party has item `index`. */
void SaveCountTest(s16 index) {
    if (gSaveData->itemCount[index]) {
        ScriptVarWrite(2, 0x120, 1);
    } else {
        ScriptVarWrite(2, 0x120, 0);
    }
}

void SaveCountAdd(s16 index) {
    s8 *count = gSaveData->itemCount;

    if (count[index] < 99) {
        count[index]++;
    }
}

void SaveCountRemove(s16 index) {
    s8 *count = gSaveData->itemCount;

    if (count[index]) {
        count[index]--;
    }
}

/* Variable 0x120 = the party's gold. */
void SaveWordToVar(void) {
    ScriptVarWrite(2, 0x120, gSaveData->gold);
}
