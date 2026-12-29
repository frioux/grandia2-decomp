#include "common.h"

extern s32 gSaveData;
extern s32 gNoteLogCount;

void ScriptVarArea32Clear(void) {
    s32 var_a0;
    s8 *var_v0;

    var_a0 = 0x1F;
    var_v0 = gSaveData + 0x614;
    do {
        *var_v0 = 0;
        var_a0 -= 1;
        var_v0 += 1;
    } while (var_a0 >= 0);
}

void ScriptVarArea8Clear(void) {
    s32 var_a0;
    s8 *var_v0;

    var_a0 = 7;
    var_v0 = gSaveData + 0x634;
    do {
        *var_v0 = 0;
        var_a0 -= 1;
        var_v0 += 1;
    } while (var_a0 >= 0);
}

s32 NoteLogCountGet(void) {
    return gNoteLogCount;
}
