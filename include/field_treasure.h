/* The treasure chests of a map. */
#ifndef FIELD_TREASURE_H
#define FIELD_TREASURE_H

#include "common.h"
#include "field_model.h"

#define FLD_TREASURE_CHEST 0
#define FLD_TREASURE_GOLD 1
#define FLD_TREASURE_SPINNER 2 /* spins; reaching for it asks for message 0x3F00 */
#define FLD_TREASURE_SWITCH 3
#define FLD_TREASURE_PULSING 4 /* swells and shrinks; gives nothing */

typedef struct FldTreasure {
    u8 unk0[0x2];          /* never read */
    s16 id;
    s8 kind;              /* FLD_TREASURE_* */
    s8 lidded;            /* 1: a box whose lid opens, 0: it lies in the open */
    s16 flag;       /* the save flag that says it has been taken; a switch's
                     * is the object it is */
    u16 state;
    s16 time;
    f32 radius;     /* of the switch */
    ChrModel *model;
    s16 gives[3];   /* what is inside */
    u8 unk1A[0x2];
} FldTreasure;

typedef struct FldTreasureList {
    s32 count;
    FldTreasure items[1];
} FldTreasureList;

extern FldTreasureList *gFldTreasureList;

#endif
