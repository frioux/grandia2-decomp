#include "common.h"

extern u8 *gScriptVars;

extern u8 *gSaveData; /* the save data */

typedef struct {
    u8 pad[0x574];
    u8 flags[1];
} SaveData;

s32 EvtScnrFlagGet(s32 arg0) {
    u32 temp_a0;

    temp_a0 = arg0 & 0xFFFF;
    return ((s32) *(gScriptVars + (temp_a0 >> 3)) >> (~temp_a0 & 7)) & 1;
}

/* Sets a flag of the save data's second flag array. */
void SaveFlagWrite(s16 flag, s32 value) {
    ((SaveData *)gSaveData)->flags[flag / 8] &= ~(1 << (~flag & 7));
    ((SaveData *)gSaveData)->flags[flag / 8] |= (value & 1) << (~flag & 7);
}
