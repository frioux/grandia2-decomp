/* The treasure chests of a map. */
#ifndef FIELD_TREASURE_H
#define FIELD_TREASURE_H

#include "common.h"

typedef struct FldTreasure {
    u8 unk0[0x2];
    s16 id;
    s8 kind;
    s8 open;
    s16 flag;       /* the save flag that says it has been taken */
    u16 state;
    s16 time;
    f32 radius;     /* of the switch */
    void *model;
    s16 gives[3];   /* what is inside */
    u8 unk1A[0x2];
} FldTreasure;

typedef struct FldTreasureList {
    s32 count;
    FldTreasure items[1];
} FldTreasureList;

extern FldTreasureList *gFldTreasureList;

#endif
