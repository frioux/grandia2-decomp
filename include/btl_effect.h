/* The battle's effects: the screen-wide one run by a module, and the magic
 * circle under each casting unit. */
#ifndef BTL_EFFECT_H
#define BTL_EFFECT_H

#include "btl_actor.h"
#include "btl_files.h"

/* the screen-wide effect being loaded or run (docs/battle-modules.md) */
typedef struct {
    s32 state;              /* 0 none, 1 loading, 2 running */
    s32 number;             /* 1 and up */
    s32 step;               /* +0x08 */
    s32 frames;
    f32 value;              /* +0x10: passed to EffectLoad, for the module */
    s32 unk14;
    s32 arg;                /* +0x18: passed to EffectLoad */
    void *module;           /* +0x1C */
    s32 (*run)(void *);     /* what the module's entry returns */
    void (*draw)();         /* +0x24 */
} ScreenEffect;

typedef struct {
    void *file;
    u32 attr;
    u32 address;
} BtlTexName;

/* the model of a magic circle, as far as it is used */
typedef struct {
    u32 flags;
    u8 unk4[4];
    ActorVec position;
    u8 unk14[4];
    s32 angle;              /* +0x18 */
    u8 unk1C[8];
    f32 scale;              /* +0x24 */
} CircleModel;

/* a unit's magic circle, unitEffects[unit]; `state` is the command last given
 * to UnitEffectSetState */
typedef struct {
    s32 state;
    s32 step;
    s32 time;
    f32 fade;
    s32 angle;
    s32 counter;
    s32 light;              /* +0x18: its EnvLight handle */
    ActorVec particles[32]; /* +0x1C */
    s32 timer;              /* +0x19C: until the next particle rises */
    s32 next;               /* the particle it will be */
    CircleModel *model;
    void *textures;
    f32 flare;              /* +0x1AC */
    BtlTexName name;        /* a texture drawn into, and its list */
    BtlTexList list;
} MagicCircle;

extern ScreenEffect btlEffects;
extern MagicCircle *unitEffects[12];
extern void *btlMagicCircleTextures;

#endif
