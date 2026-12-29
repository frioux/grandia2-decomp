/* What the battle is handed about the party and keeps between fights. */
#ifndef BTL_OPTIONS_H
#define BTL_OPTIONS_H

#include "common.h"

typedef struct {
    u8 unk0[0x23];
    s8 tactics;             /* +0x23: low four bits the camera's, 0x10 the
                             * members act on their own */
    s8 counts[0x400];       /* +0x24: how many of each item are held */
    u8 unk424[8];
    u8 points[2];           /* +0x42C */
} BtlOptions;

extern BtlOptions btlOptions;

#endif
