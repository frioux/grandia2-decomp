#include "common.h"

extern u8 *D_00236E28;

extern u8 *D_0023A358; /* the save data */

typedef struct {
    u8 pad[0x574];
    u8 flags[1];
} SaveData;

s32 ScriptFlagTest(u16 flag) {
    return (D_00236E28[flag >> 3] >> (~flag & 7)) & 1;
}

/* Sets a flag of the save data's second flag array. */
void SaveFlagWrite(s16 flag, s32 value) {
    ((SaveData *)D_0023A358)->flags[flag / 8] &= ~(1 << (~flag & 7));
    ((SaveData *)D_0023A358)->flags[flag / 8] |= (value & 1) << (~flag & 7);
}
