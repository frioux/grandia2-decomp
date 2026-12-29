/*
 * The sound bookkeeping of the sound module that the title and ending programs
 * each carry a copy of: one slot per sound driver handle, and the voices.
 */
#ifndef SOUND_SLOTS_H
#define SOUND_SLOTS_H

#include "common.h"

typedef struct {
    s8 used;
    u8 flags;   /* bit 0: asking the driver is not enough to reuse it */
    s16 sound;
    u8 state;   /* copied from SoundStatus by the update */
    u8 bank;
    s16 position;
} SoundSlot;

/* what mSdGetStatus fills in */
typedef struct {
    s8 state;   /* above 0 while busy */
    s8 kind;    /* 4 and 5 are tested for */
    s8 bank;
    u8 unk3;
    s32 position; /* from bit 8 up, one more than the slot's */
} SoundStatus;

typedef struct {
    s16 id;
    s16 unk2;
    s16 handle;
    s16 state;
    s16 unk8;
    s16 unkA;
    s16 flags;
    u8 unkE[0x16];
    s32 volume;
    u8 unk28[0x44];
} Voice;

typedef struct {
    s32 voiceCount;
    Voice *voices;
    s32 slotCount;
    SoundSlot *slots;
} SoundWork;

#endif
