/* The sound manager's work, the same in the field, title and ending programs. */
#ifndef SND_MANAGER_H
#define SND_MANAGER_H

#include "common.h"

typedef struct {
    s8 used;
    u8 flags;   /* bit 0: asking the driver is not enough to reuse it */
    s16 sound;
    u8 state;   /* copied from the driver's status by the update */
    u8 bank;
    s16 position;
} SoundSlot;

typedef struct {
    s32 voiceCount;
    u8 *voices;
    s32 slotCount;
    SoundSlot *slots;
} SoundWork;

typedef struct {
    s16 key;
    u16 value;
} SndLimit; /* the most volume a sound type may have */

typedef struct {
    s32 count;
    SndLimit entries[0x100];
} SndLimitTable;

#endif
