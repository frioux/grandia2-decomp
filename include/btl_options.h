/* The save data while a battle runs: a copy that is written back at its end. */
#ifndef BTL_OPTIONS_H
#define BTL_OPTIONS_H

#include "field_save.h"

extern SaveStatus btlSaveStatus;

/* btlSaveStatus.ai: the low four bits are the tactic of the whole party */
#define AI_TACTIC 0xF
#define AI_ON 0x10          /* the members act on their own */

/* what the battle uses of the story's variables and flags */
#define SAVE_VIEW vars[6]             /* the stage's set of parameters */
#define SAVE_POINTS_HIGH vars[8]
#define SAVE_POINTS_LOW vars[9]
#define SAVE_DEBUG systemFlags[0x19]
#define SAVE_DEBUG_ALLOWED 0x40
#define SAVE_DEBUG_ON 0x80
#define SAVE_CONFIG systemFlags[0x1A]

/* items that double the spoils of a fight while the party holds one */
#define ITEM_DOUBLE_FIRST 0x51

#endif
