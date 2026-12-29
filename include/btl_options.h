/* What the battle is handed about the party and keeps between fights. */
#ifndef BTL_OPTIONS_H
#define BTL_OPTIONS_H

#include "common.h"

typedef struct {
    s32 unk0;
    s32 money;              /* +0x4 */
    s32 skill;              /* +0x8: skill coins */
    s32 magic;              /* +0xC: magic coins */
    u8 unk10[0x13];
    s8 tactics;             /* +0x23: low four bits the camera's, 0x10 the
                             * members act on their own */
    s8 counts[0x400];       /* +0x24: how many of each item are held;
                             * 0x51 to 0x54 double the spoils */
    u8 unk424[8];
    u8 points[2];           /* +0x42C */
} BtlOptions;

extern BtlOptions btlSaveStatus;

#endif
