/*
 * The main executable's sound driver: its 64 handles and the sound table.
 * Names and layouts are inferred from the driver's own code;
 * docs/voice-hooks.md says how sure each one is.
 */
#ifndef SD_H
#define SD_H

#include "common.h"

/* One of the sound driver's 64 handles (0x3F6F80). */
typedef struct {
    s32 handle;
    s8 state;      /* 0 free, 1 loading, 2 ready, 3 playing, -1 ended */
    s8 type;       /* sound type: 4 stream, 5 sample, 10 */
    u8 attr;       /* byte 1 of the sound table record */
    s8 sample;     /* sample: number in its bank; stream: start when ready */
    s16 voice;     /* sample: voice (-1 none) */
    s16 bank;      /* sample: bank; stream: stream channel */
    s16 volume;
    s16 unkE;
    s16 pan;
    s16 unk12;
    s16 left;
    s16 right;
    s32 base;      /* sample volume, 0..10000 */
    s32 fadeIndex;
    s32 sound;     /* sound number */
    s32 gain;      /* fade: current gain, 0..10000 */
    s32 target;    /* fade: gain to reach */
    s32 duration;  /* ticks after which the handle is freed; <= 0: none */
    s32 position;  /* ticks spent playing */
    s32 pitch;    /* sample: playback rate, 0x10000 = as recorded */
    s32 doppler;  /* rate change per step of distance volume */
    u8 unk3C[0x24];
    s32 core;      /* stream: channel + 2 */
    s32 userVolume; /* (volume + 1) << 8 */
} SdHandle;

/* One 8-byte record of the sound table, GR2.IDX. */
typedef struct {
    s8 type;   /* low 7 bits: 4 stream, 5 sample, 9 bank, 10; 0x80: loaded */
    u8 attr;
    s8 bank;   /* stream: channel (0 or 1); sample and bank: bank, low 4 bits */
    u8 sample; /* number in the bank */
    union {
        u32 key; /* stream: the key in STZ.IDX */
        struct {
            u16 duration; /* ticks */
            s16 volume;   /* 0..10000 */
        } s;
    } u;
} SdSound;

/* What the sound driver reports about a handle. */
typedef struct {
    s8 state;    /* SD_* */
    s8 type;     /* sound type from the sound table; 4: stream */
    u8 attr;     /* byte 1 of the sound table record */
    u8 result;   /* 10 or 11 when ended */
    s32 volume;  /* 8.8 */
    s32 userVolume;
    s32 position; /* playback position of a playing sound, else -1 */
} SdStatus;

#define SD_LOADING 1
#define SD_READY 2
#define SD_PLAYING 3

extern SdSound *sdSoundTable; /* GR2.IDX */
extern SdHandle *sdFindHandle(s32 handle);

#endif
