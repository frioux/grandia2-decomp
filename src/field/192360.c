#include "common.h"

extern u8 *gScriptVars;

extern u8 *gSaveData; /* the save data */

typedef struct {
    u8 pad[0x574];
    u8 flags[1];
} SaveData;

/* a flag of the script variables, the first bit of a byte the highest */
s32 EvtScnrFlagGet(u16 flag) {
    return (gScriptVars[flag >> 3] >> (~flag & 7)) & 1;
}

/* Sets a flag of the save data's second flag array. */
void SaveFlagWrite(s16 flag, s32 value) {
    ((SaveData *)gSaveData)->flags[flag / 8] &= ~(1 << (~flag & 7));
    ((SaveData *)gSaveData)->flags[flag / 8] |= (value & 1) << (~flag & 7);
}
