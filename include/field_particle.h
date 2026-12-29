/* The map's particle emitters and the winds that blow on the particles. */
#ifndef FIELD_PARTICLE_H
#define FIELD_PARTICLE_H

#include "common.h"
#include "ninja.h"

/* one particle of an emitter */
typedef struct {
    u8 flags;
    s8 frameTimer;
    s8 frame;
    u8 pad3;
    NJS_VECTOR pos;
    NJS_VECTOR speed;
    f32 size;
    f32 life;
} Particle;

/* what an emitter moves with: a part's entry in the list of textured parts */
typedef struct {
    u8 pad0[0xC];
    NJS_MATRIX matrix;
} EmitterParent;

typedef struct {
    u16 pad0;       /* 0x20 as loaded */
    s16 id;
    u16 flags;
    s16 time;
    s16 emitTime;
    s16 restTime;
    s16 count;
    s16 growTime;
    s16 fadeTime;
    u16 winds[3];   /* the winds that blow on it, 0xFFFF for none */
    s16 life;
    s16 lifeRange;
    s16 size;
    s16 sizeRange;
    f32 pending;
    f32 speed;
    f32 speedRange;
    NJS_VECTOR pos;
    NJS_VECTOR worldPos;
    s32 pitch;
    s32 pitchRange;
    s32 yaw;
    s32 yawRange;
    f32 radius;
    f32 rate;
    f32 alpha;
    f32 startScale; /* of a particle's size, growing to 1 over growTime */
    f32 endAlpha;   /* reached over the last fadeTime frames */
    f32 shadowY;
    EmitterParent *parent;
    s32 texture;
    s16 frames;
    s16 frameTime;
    u8 pad78[0x44];
    Particle *particles;
} Emitter;

typedef struct {
    s16 id;
    s16 number;     /* from the map's record */
    s16 unk4;       /* from the map's record; never read */
    s16 kind;       /* 0: moves the particles, else speeds them up */
    s32 time;
    f32 power;
    f32 powerSwing;
    f32 powerPeriod;
    f32 pitch;
    f32 pitchSwing;
    f32 pitchPeriod;
    f32 yaw;
    f32 yawSwing;
    f32 yawPeriod;
} Wind;

#endif
