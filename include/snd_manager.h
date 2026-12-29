/* The sound manager's work, the same in the field, title and ending programs. */
#ifndef SND_MANAGER_H
#define SND_MANAGER_H

#include "common.h"

/* The driver's status of a handle, the part the manager's files declare (the
 * driver's own is SdStatus in sd.h). */
typedef struct {
    s8 state;
    s8 type;
    s8 bank;
    u8 result;
    s32 volume; /* 8.8, from 1 */
} SndStatus;

/* one of the manager's handles on the sound driver */
typedef struct {
    s8 used;
    u8 flags; /* bit 0: asking the driver is not enough to reuse it */
    s16 sound;
    s8 state; /* the driver's state, as the update last saw it */
    u8 bank;
    u16 position; /* of a playing sound, from 1 */
} SndSlot;

/* flags of SndEmitter */
#define SND_EMITTER_ACTIVE 0x01 /* "looping" to the field's switch */
#define SND_EMITTER_DUCKS 0x02 /* near the leader it turns the background sound down */
#define SND_EMITTER_REPEAT 0x04 /* plays again every period */
#define SND_EMITTER_SCATTER 0x08 /* moves a little each time */
#define SND_EMITTER_RANDOM_PERIOD 0x20

/* the part of a character's model that says where it is */
typedef struct SndEmitterParent {
    u8 pad0[8];
    f32 pos[3];
} SndEmitterParent;

/* SndEmitter.shape: where along itself the sound is heard */
#define SND_SHAPE_POINT 0
#define SND_SHAPE_TRACK 1
#define SND_SHAPE_CYLINDER 2

/* a sound placed in the map; the manager has 64 */
typedef struct {
    s16 id;    /* what scripts know it by */
    s16 sound; /* the sound table's number */
    s16 handle; /* < 0: not playing */
    s16 state;  /* 0 not started, 1 started, 2 running */
    u16 time;   /* frames since it started */
    s16 shape; /* SND_SHAPE_* */
    s16 flags;
    struct SndEmitterParent *parent; /* moves with it; 0: does not move */
    f32 origin[3];
    u8 pad20[4];
    s32 volume;
    u8 pad28[4];
    s32 period; /* frames */
    s16 rolloff;
    s16 height;
    s16 scatter;       /* how far it moves */
    s16 periodScatter; /* how much the period varies */
    f32 from[3]; /* the ends of a track, or a cylinder's axis and radius */
    f32 to[3];
    f32 position[3]; /* as heard */
    f32 offset[3];   /* the scatter in use */
    s32 delay;       /* added to the period */
} SndEmitter;

typedef struct {
    s16 key; /* sound type; -1: free */
    u16 value;
} SndLimit; /* the most volume a sound type may have */

typedef struct {
    s32 count;
    SndLimit entries[16];
} SndLimitTable;

/* the manager (field 0x237238) */
typedef struct {
    s32 emitterCount;
    SndEmitter *emitters;
    s32 slotCount;
    SndSlot *slots;
    SndLimitTable limits;
} SndManager;

#endif
