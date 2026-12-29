/*
 * The driver status and voice records used with the sound manager's work
 * (snd_manager.h) in the title and ending programs.
 */
#ifndef SOUND_SLOTS_H
#define SOUND_SLOTS_H

#include "common.h"
#include "snd_manager.h"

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

#endif
