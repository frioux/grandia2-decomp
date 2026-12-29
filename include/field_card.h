/*
 * What the menu keeps of each place in a memory card's save list.
 */
#ifndef FIELD_CARD_H
#define FIELD_CARD_H

#include "common.h"

#define CARD_PAGE_ROWS 6 /* rows of the list on screen */

typedef struct {
    u32 state; /* 0: a save; other values say why there is none */
    u8 pad4[4];
    u32 playFrames; /* 30 to the second */
    u8 padC[0x20];
    u8 members; /* a bit for each in the party, bit 7 the first */
    s8 level[8];
    u8 hidden; /* members left out, in the same order */
    u8 pad36[6];
} CardEntry;

extern CardEntry *gMenuSaveList;
extern s32 gMenuCardTopRow; /* the first row on screen */

#endif
