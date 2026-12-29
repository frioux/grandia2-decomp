#include "common.h"

typedef struct {
    u8 pad0[0x524];
    u8 flags[0x21];
} Script;

extern Script *gSaveData;

/* eight flags for each of 33 entries: set those in mask, and test them */
void ScriptFlagsSet(s32 index, s32 mask, s32 value) {
    if (index < 0) {
        return;
    }
    if (index < 0x21) {
        gSaveData->flags[index] = (gSaveData->flags[index] & ~mask) | value;
    }
}

s32 ScriptFlagsGet(s32 index, s32 mask) {
    if (index >= 0) {
        if (index < 0x21) {
            return gSaveData->flags[index] & mask;
        }
    }
}
