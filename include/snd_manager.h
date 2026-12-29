/* The sound manager's work, the same in the field, title and ending programs. */
#ifndef SND_MANAGER_H
#define SND_MANAGER_H

#include "common.h"

typedef struct {
    s8 used;
    u8 unk1;
    s16 sound;
    u8 state;
    u8 unk5;
    s16 unk6;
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
} Entry17FBD0;

typedef struct {
    s32 count;
    Entry17FBD0 entries[0x100];
} Table17FBD0;

#endif
