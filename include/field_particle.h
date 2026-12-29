/* Particle emitters and the winds that blow their particles about
   (src/field/particle.c; particle_load.c sets them up from the map file). */
#ifndef FIELD_PARTICLE_H
#define FIELD_PARTICLE_H

#include "common.h"
#include "ninja.h"
#include "field_model.h"

typedef struct {
    u8 flags;       /* PARTICLE_ALIVE */
    s8 frameTimer;
    s8 frame;       /* the picture shown, from the emitter's first */
    u8 pad3;
    NJS_VECTOR pos;
    NJS_VECTOR speed;
    f32 size;
    f32 life;       /* frames left */
} Particle;

#define PARTICLE_ALIVE 1

#define EMITTER_WINDS 3

typedef struct {
    u16 unk0;       /* set to 0x20 and never read */
    s16 id;
    u16 flags;      /* EMITTER_* */
    s16 time;       /* in its cycle of emitting and resting */
    s16 emitTime;
    s16 restTime;
    s16 count;      /* of the particles */
    s16 growTime;   /* frames before the end from which they shrink */
    s16 fadeTime;   /* and fade */
    s16 winds[EMITTER_WINDS]; /* that blow them, -1 for none */
    s16 life;       /* frames */
    s16 lifeRange;
    s16 size;
    s16 sizeRange;
    f32 pending;    /* particles due */
    f32 speed;
    f32 speedRange;
    NJS_VECTOR pos;
    NJS_VECTOR worldPos;
    s32 pitch;
    s32 pitchRange;
    s32 yaw;
    s32 yawRange;
    f32 radius;     /* of the circle they start in */
    f32 rate;       /* particles a frame */
    f32 alpha;
    f32 startSize;  /* the size they shrink to */
    f32 endAlpha;
    f32 shadowY;    /* how far below the emitter their shadows lie */
    PartTex *parent; /* the model part it goes with, or null */
    s32 texture;
    s16 frames;     /* pictures from there on, shown in turn */
    s16 frameTime;
    u8 pad78[0x44];
    Particle *particles;
} ParticleEmitter;

#define EMITTER_ON       1
#define EMITTER_LOOP     2    /* starts again after its rest */
#define EMITTER_ADDITIVE 4
#define EMITTER_SHADOWS  8
#define EMITTER_SHOWN    0x10
#define EMITTER_PAUSED   0x20 /* nothing of it moves */

/* a wind that swings in strength and direction */
typedef struct {
    u16 unk0;
    s16 id;
    u16 flags;      /* WIND_ON */
    s16 kind;       /* 0: moves the particles, else speeds them up */
    s32 time;
    f32 power;
    f32 powerSwing;
    f32 powerPeriod;
    f32 pitch;      /* degrees */
    f32 pitchSwing;
    f32 pitchPeriod;
    f32 yaw;
    f32 yawSwing;
    f32 yawPeriod;
} ParticleWind;

#define WIND_ON 1

typedef struct {
    s32 count;
    ParticleEmitter *items;
} ParticleEmitterList;

typedef struct {
    s32 count;
    ParticleWind *items;
} ParticleWindList;

/* the same as the map file has them */
typedef struct {
    s16 id;
    u16 flags;
    s16 emitTime;
    s16 restTime;
    s16 growTime;
    s16 fadeTime;
    s32 texture;
    s16 frames;
    s16 frameTime;
    f32 radius;
    f32 rate;
    f32 alpha;
    f32 startSize;
    f32 endAlpha;
    s16 target;     /* what the parent part belongs to */
    s16 part;
    s16 life;
    s16 lifeRange;
    s16 winds[EMITTER_WINDS];
    s16 parentKind; /* EMITTER_PARENT_* */
    f32 size;
    f32 sizeRange;
    f32 speed;
    f32 speedRange;
    f32 pitch;      /* degrees */
    f32 pitchRange;
    f32 yaw;
    f32 yawRange;
    f32 shadowY;
    u8 unk5C[8];
    f32 pos[3];
} EmitterDesc;

#define EMITTER_PARENT_NONE   0
#define EMITTER_PARENT_OBJECT 1 /* a model of the map */
#define EMITTER_PARENT_TENANT 2
#define EMITTER_PARENT_PARTY  3

typedef struct {
    s16 id;
    u16 flags;
    s16 kind;
    s16 unk6;
    f32 power;
    f32 powerSwing;
    f32 powerPeriod;
    f32 pitch;
    f32 pitchSwing;
    f32 pitchPeriod;
    f32 yaw;
    f32 yawSwing;
    f32 yawPeriod;
} WindDesc;

extern void ParticleEmitterAlloc(s32 count);
extern void ParticleEmitterSetCount(s32 count);
extern Particle *ParticleEmitterPiecesAlloc(s32 count);
extern ParticleEmitter *ParticleEmitterGet(s32 index);
extern ParticleEmitter *ParticleEmitterFindById(s32 id);
extern void ParticleEmitterPrewarm(s32 index, s32 frames);
extern void ParticleEmitterLoad(EmitterDesc *descs, s32 count);

extern void ParticleWindAlloc(s32 count);
extern void ParticleWindSetCount(s32 count);
extern ParticleWind *ParticleWindGet(s32 index);
extern ParticleWind *ParticleWindFindById(s32 id);
extern void ParticleWindLoad(WindDesc *descs, s32 count);

extern void ParticleReset(void);
extern void ParticleUpdateAll(void);
extern void ParticleDrawQuads(void);

#endif
