/*
 * What the menu keeps of each place in a memory card's save list.
 */
#ifndef FIELD_CARD_H
#define FIELD_CARD_H

#include "common.h"
#include "card.h"

#define CARD_PAGE_ROWS 6 /* rows of the list on screen */

/* gMcOperation */
enum {
    MC_IDLE,
    MC_CONNECTED,
    MC_SAVING,
    MC_LOADING,
    MC_DELETING,
    MC_MOUNTING,
    MC_DONE,
    MC_FORMATTING
};

extern CardSummary *gMenuSaveList;
extern s32 gMenuCardTopRow; /* the first row on screen */

#endif
