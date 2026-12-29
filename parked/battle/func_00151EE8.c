/* Parked: score 6378, 80 bytes short. A leap attack state machine; the unit position accesses share addresses differently. */
#include "common.h"
#include "slots.h"

typedef struct {
    u32 unk0;
    u32 frames;
} Motion;

typedef struct {
    s32 kind;
    u8 unk4[0x40];
    Motion *walk;
    u8 unk48[0x18];
    Motion *dodge;
    u8 unk64[8];
    Motion *pounce;
    u8 unk70[0xC];
    s32 walkFlags;
    u8 unk80[0x18];
    s32 dodgeFlags;
    u8 unk9C[8];
    s32 pounceFlags;
} Data;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct {
    s32 index;
    u8 unk4[8];
    f32 fade;
    u8 unk10[0x18];
    Motion *motion;
    u8 unk2C[4];
    s32 unk30;
    s32 unk34;
    f32 frame;
    u8 unk3C[4];
    f32 last;
    f32 end;
    s32 action;
    s32 time;
    s32 state;
    s32 step;
    s32 victim;
    s32 target;
    u32 flags;
    s32 options;
    u8 unk68[8];
    f32 radius;
    u8 unk74[0xC];
    Vec3 position;
    Vec3 previous;
    u8 unk98[0x10];
    s32 angle;
    u8 unkAC[0x5C];
    Vec3 home;
    f32 side;
    u8 unk118[8];
    Data *data;
    u8 unk124[0x130];
} Actor;

typedef struct {
    u8 unk0[0x40];
    s16 reach;
    u8 unk42[0xE];
} Creature;

typedef struct {
    f32 x;
    f32 z;
} Vec2;

extern Actor btlUnits[];
extern Creature *btlChrParams;
extern f32 btlUnitEvadeCounterChance[];
extern f32 btlUnitBlend[];
extern s32 gSpecialBattle;
extern f32 BtlMotionKeyTime(Actor *, s32, s32);
extern void BtlMotionSetTime(Actor *, f32);
extern s32 BtlUnitAttackReaches(Actor *);
extern void BtlFindOpenSpots(Vec2 *, s32);
extern void BtlHitResolve(Actor *, Actor *, s32);
extern void BtlUnitStateResume(Actor *);
extern void FxAfterimageSnapshot(Actor *, s32, f32, f32, f32);
extern void BtlUnitMoveClamped(Actor *, f32, f32);
extern s32 BtlUnitMoveDir(Actor *, s32, s32, f32);
extern void PtclBtlDustSpawn(s32, s32, f32, f32);
extern void BtlHudLabelMarkShow(Actor *);
extern s32 KeyListFind(Actor *, s32, s32);
extern s32 SePlay(s32, Vec3 *);

#define Random() (syRand() * (1.0f / 32768.0f))
#define ANGLE(x, z) ((s32)((double)atan2f(x, z) * 65536.0 / 6.283185307179586))

static inline void SetMotion(Actor *actor, Motion *motion, s32 flags, f32 start) {
    u32 frames;

    if (start < 0.0f) {
        start = 0.0f;
    }
    frames = motion->frames;
    actor->motion = motion;
    actor->unk34 = flags;
    actor->last = start;
    actor->frame = start;
    actor->unk30 = flags;
    actor->end = (f32)frames - 1.0f;
}

#define TARGET (&btlUnits[actor->target])
#define HEADING() \
    (actor->angle = ANGLE(TARGET->position.x - actor->position.x, TARGET->position.z - actor->position.z))

void BtlChrStateEvade(Actor *actor) {
    Data *data = actor->data;
    Actor *other;
    f32 first;
    f32 second;
    f32 x;
    f32 z;
    f32 far;
    s32 old;
    s32 i;

    switch (actor->state) {
        case 0:
            switch (actor->step) {
                case 0:
                    HEADING();
                    x = njSin(actor->angle + 0x4000) * 100.0f + actor->position.x;
                    z = njCos(actor->angle + 0x4000) * 100.0f + actor->position.z;
                    first = x * x + z * z;
                    x = njSin(actor->angle - 0x4000) * 100.0f + actor->position.x;
                    z = njCos(actor->angle - 0x4000) * 100.0f + actor->position.z;
                    second = x * x + z * z;
                    if (first < second) {
                        actor->side = 20.0f;
                    } else {
                        actor->side = -20.0f;
                    }
                    actor->home = actor->position;
                    BtlHudLabelMarkShow(actor);
                    {
                        Motion *arg1 = data->walk;
                        s32 arg2 = data->walkFlags;

                        actor->time = 0;
                        SetMotion(actor, arg1, arg2, 0.0f);
                    }
                    if (actor->options & 0x100) {
                        FxAfterimageSnapshot(actor, 0, 1.0f, 1.0f, 1.0f);
                        SePlay(0x1B, &actor->position);
                        actor->step = 0;
                        actor->state++;
                        actor->fade = 0.0f;
                        break;
                    }
                    SePlay(0x1A, &actor->position);
                    if (btlUnitEvadeCounterChance[actor->index] > 0.0f && Random() <= btlUnitEvadeCounterChance[actor->index]) {
                        {
                            Motion *arg1 = data->dodge;
                            s32 arg2 = data->dodgeFlags;

                            actor->flags &= ~8;
                            SetMotion(actor, arg1, arg2, 0.0f);
                        }
                        actor->unk34 = 0;
                        actor->last = actor->end;
                        if (data->kind == 5) {
                            BtlMotionSetTime(actor, BtlMotionKeyTime(actor, 4, 0));
                        }
                    }
                    actor->step++;
                case 1:
                    HEADING();
                    if (actor->time < 0x10) {
                        if (actor->time < 6 && !(actor->time & 1)) {
                            PtclBtlDustSpawn(2, 0, actor->position.x, actor->position.z);
                        }
                        BtlUnitMoveDir(actor, actor->angle + 0x4000, 3, actor->side * (1.0f - njSin(actor->time << 10)));
                        if (actor->time < 4) {
                            btlUnitBlend[actor->index] = (4 - actor->time) * 0.25f;
                            if (actor->time == 1) {
                                Vec3 saved;

                                saved = actor->position;
                                actor->position = actor->home;
                                FxAfterimageSnapshot(actor, 0, 0.0f, 0.2f, 0.5f);
                                actor->position = saved;
                            }
                        }
                    }
                    if (actor->motion != data->walk) {
                        if (KeyListFind(actor, 1, 0) || KeyListFind(actor, 3, 0)) {
                            old = actor->action;
                            actor->action = 0x85;
                            actor->victim = actor->target;
                            if (BtlUnitAttackReaches(actor)) {
                                other = &btlUnits[actor->victim];
                                other->flags |= 1;
                                BtlHitResolve(actor, other, (actor->angle - 0x8000) & 0xFFFF);
                            }
                            actor->action = old;
                            actor->step++;
                        }
                    } else if (actor->time >= 0x20) {
                        BtlUnitStateResume(actor);
                    }
                    break;
                case 2:
                    if (actor->frame == actor->last || KeyListFind(actor, 4, 0)) {
                        BtlUnitStateResume(actor);
                    }
                    break;
            }
            break;
        case 1:
            switch (actor->step) {
                case 0:
                    if (actor->time >= 0xF) {
                        actor->step++;
                    }
                    break;
                case 1:
                    if (btlUnitEvadeCounterChance[actor->index] > 0.0f && Random() <= btlUnitEvadeCounterChance[actor->index]) {
                        SetMotion(actor, data->pounce, data->pounceFlags, 0.0f);
                        actor->unk34 = 0;
                        actor->last = actor->end;
                        HEADING();
                        far = njSqrt((TARGET->position.x - actor->position.x) * (TARGET->position.x - actor->position.x) + (TARGET->position.z - actor->position.z) * (TARGET->position.z - actor->position.z)) + (btlChrParams[data->kind - 1].reach + actor->radius + TARGET->radius);
                        njPushMatrixEx();
                        far *= 0.05f;
                        for (i = 19; i >= 0; i--) {
                            BtlUnitMoveClamped(actor, njSin(actor->angle) * far, njCos(actor->angle) * far);
                        }
                        njPopMatrixEx();
                    } else {
                        if (gSpecialBattle <= 100) {
                            Vec2 home;

                            BtlFindOpenSpots(&home, 1);
                            actor->previous.x = home.x;
                            actor->previous.z = home.z;
                        }
                        actor->position.x = actor->previous.x;
                        actor->position.z = actor->previous.z;
                    }
                    HEADING();
                    actor->time = 0;
                    actor->step++;
                case 2:
                    if (actor->time >= 2) {
                        if (actor->motion != data->walk) {
                            BtlMotionSetTime(actor, 8.0f);
                        }
                        FxAfterimageSnapshot(actor, 0, 1.0f, 1.0f, 1.0f);
                        actor->time = 0;
                        actor->step++;
                    }
                    break;
                case 3:
                    BtlUnitMoveDir(actor, 0, 3, 0.0f);
                    HEADING();
                    actor->fade += 0.0625f;
                    if (actor->fade > 1.0f) {
                        actor->fade = 1.0f;
                        if (actor->motion == data->walk) {
                            BtlUnitStateResume(actor);
                        } else {
                            actor->flags &= ~8;
                            actor->step++;
                        }
                    }
                    break;
                case 4:
                    HEADING();
                    if (KeyListFind(actor, 1, 0) || KeyListFind(actor, 3, 0)) {
                        old = actor->action;
                        actor->action = 0x86;
                        actor->victim = actor->target;
                        if (BtlUnitAttackReaches(actor)) {
                            other = &btlUnits[actor->victim];
                            other->flags |= 1;
                            BtlHitResolve(actor, other, (actor->angle - 0x8000) & 0xFFFF);
                        }
                        actor->action = old;
                        actor->step++;
                    }
                    break;
                case 5:
                    if (actor->frame == actor->last) {
                        BtlUnitStateResume(actor);
                    }
                    break;
            }
            break;
    }
}
