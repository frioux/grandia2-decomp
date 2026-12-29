#include "common.h"
#include "btl_actor.h"
#include "slots.h"

extern s32 UnitPartPosition(s32, s32);

typedef struct {
    u8 pad0[0x24];
    s32 start[3];
    f32 startSpin;
    u8 pad34[0x18];
    s32 current[3];
    f32 spin;
} Drifter;

typedef struct {
    u8 pad0[8];
    s32 step;
    s32 *target;
} DrifterState;

void BtlCamProcGameOver(Drifter *obj, DrifterState *state) {
    s32 x;

    UnitPartPosition(*state->target, 1);
    if (state->step == 0) {
        obj->current[0] = obj->start[0];
        obj->current[1] = obj->start[1];
        obj->current[2] = obj->start[2];
        obj->spin = obj->startSpin;
        state->step++;
    }
    x = obj->current[0];
    obj->spin += 0.25f;
    if (x > 0x1000) {
        obj->current[0] = x - 4;
    }
    obj->current[1] += 8;
}

typedef struct {
    u8 unk0[0x40];
    s16 reach;
    u8 unk42[0xE];
} Creature;

extern Actor btlUnits[];
extern Creature *btlChrParams;
extern f32 btlUnitEvadeCounterChance[];
extern f32 btlUnitBlend[];
extern s32 gSpecialBattle;
extern f32 BtlMotionKeyTime(Actor *, s32, s32);
extern void BtlMotionSetTime(Actor *, f32);
extern s32 BtlUnitAttackReaches(Actor *);
extern void BtlFindOpenSpots(ActorVec *, s32);
extern void BtlHitResolve(Actor *, Actor *, s32);
extern void BtlUnitStateResume(Actor *);
extern void FxAfterimageSnapshot(Actor *, s32, f32, f32, f32);
extern void BtlUnitMoveClamped(Actor *, f32, f32);
extern s32 BtlUnitMoveDir(Actor *, s32, s32, f32);
extern void PtclBtlDustSpawn(s32, s32, f32, f32);
extern void BtlHudLabelMarkShow(Actor *);
extern s32 BtlMotionEventFind(Actor *, s32, s32);
extern s32 SePlay(s32, ActorVec *);

#define SIN(a) (((f32 (*)(s32)) * (s32 *)njSinSlot)(a))
#define COS(a) (((f32 (*)(s32)) * (s32 *)njCosSlot)(a))
#define TURN(x, z) ((s32)((double)((f32 (*)(f32, f32)) * (s32 *)atan2fSlot)(x, z) * 65536.0 / 6.283184))
#define FACE(actor, other)                                                                                             \
    TURN(btlUnits[other].position.x - (actor)->position.x, btlUnits[other].position.z - (actor)->position.z)
#define TARGET btlUnits[actor->attacker]

/* A party member dodging: a side step, or with option 0x100 a warp; it may strike back. */
void BtlChrStateEvade(Actor *actor) {
    MemberData *data = actor->data;
    f32 z;
    f32 left;
    f32 right;
    f32 reach;
    ActorVec point;
    s32 old;
    s32 i;

    switch (actor->state) {
    case 0:
        switch (actor->step) {
        case 0:
            actor->angle = FACE(actor, actor->attacker);
            left = SIN(actor->angle + 0x4000) * 100.0f + actor->position.x;
            left *= left;
            z = COS(actor->angle + 0x4000) * 100.0f + actor->position.z;
            left += z * z;
            right = SIN(actor->angle - 0x4000) * 100.0f + actor->position.x;
            right *= right;
            z = COS(actor->angle - 0x4000) * 100.0f + actor->position.z;
            right += z * z;
            if (left < right) {
                actor->keep.v.side = 20.0f;
            } else {
                actor->keep.v.side = -20.0f;
            }
            actor->keep.origin = actor->position;
            BtlHudLabelMarkShow(actor);
            actor->time = 0;
            SET_MOTION(actor, data->motions[3], data->events[3], 0.0f);
            if (actor->options & 0x100) {
                FxAfterimageSnapshot(actor, 0, 1.0f, 1.0f, 1.0f);
                SePlay(0x1B, &actor->position);
                actor->fade = 0.0f;
                actor->state++;
                actor->step = 0;
                return;
            }
            SePlay(0x1A, &actor->position);
            if (btlUnitEvadeCounterChance[actor->index] > 0.0f && syRand() / 32768.0f <= btlUnitEvadeCounterChance[actor->index]) {
                actor->flags &= 0xFFFFFFF7;
                SET_MOTION(actor, data->motions[10], data->events[10], 0.0f);
                actor->last = actor->end;
                actor->nextEvents = NULL;
                if (data->character == 5) {
                    BtlMotionSetTime(actor, BtlMotionKeyTime(actor, 4, 0));
                }
            }
            actor->step++;
        case 1:
            actor->angle = FACE(actor, actor->attacker);
            if (actor->time < 16) {
                if (actor->time < 6 && !(actor->time & 1)) {
                    PtclBtlDustSpawn(2, 0, actor->position.x, actor->position.z);
                }
                BtlUnitMoveDir(actor, actor->angle + 0x4000, 3, actor->keep.v.side * (1.0f - SIN(actor->time * 0x400)));
                if (actor->time < 4) {
                    btlUnitBlend[actor->index] = (4 - actor->time) * 0.25f;
                    if (actor->time == 1) {
                        point = actor->position;
                        actor->position = actor->keep.origin;
                        FxAfterimageSnapshot(actor, 0, 0.0f, 0.2f, 0.5f);
                        actor->position = point;
                    }
                }
            }
            if (actor->motion != data->motions[3]) {
                if (BtlMotionEventFind(actor, 1, 0) || BtlMotionEventFind(actor, 3, 0)) {
                    old = actor->life;
                    actor->life = 0x85;
                    actor->target = actor->attacker;
                    if (BtlUnitAttackReaches(actor)) {
                        Actor *other = &btlUnits[actor->target];

                        other->flags |= 1;
                        BtlHitResolve(actor, other, (actor->angle - 0x8000) & 0xFFFF);
                    }
                    actor->life = old;
                    actor->step++;
                }
            } else if (actor->time >= 32) {
                BtlUnitStateResume(actor);
            }
            break;
        case 2:
            if (actor->frame == actor->last || BtlMotionEventFind(actor, 4, 0)) {
                BtlUnitStateResume(actor);
            }
            break;
        }
        break;
    case 1:
        switch (actor->step) {
        case 0:
            if (actor->time >= 15) {
                actor->step++;
            }
            break;
        case 1:
            if (btlUnitEvadeCounterChance[actor->index] > 0.0f && syRand() / 32768.0f <= btlUnitEvadeCounterChance[actor->index]) {
                SET_MOTION(actor, data->motions[13], data->events[13], 0.0f);
                actor->last = actor->end;
                actor->nextEvents = NULL;
                actor->angle = FACE(actor, actor->attacker);
                reach = SQRT((TARGET.position.x - actor->position.x) * (TARGET.position.x - actor->position.x) +
                             (TARGET.position.z - actor->position.z) * (TARGET.position.z - actor->position.z));
                reach += btlChrParams[data->character - 1].reach + actor->radius + TARGET.radius;
                njPushMatrixEx();
                reach *= 0.05f;
                for (i = 0; i < 20; i++) {
                    BtlUnitMoveClamped(actor, SIN(actor->angle) * reach, COS(actor->angle) * reach);
                }
                njPopMatrixEx();
            } else {
                if (gSpecialBattle <= 100) {
                    BtlFindOpenSpots(&point, 1);
                    actor->goal.x = point.x;
                    actor->goal.z = point.y;
                }
                actor->position.x = actor->goal.x;
                actor->position.z = actor->goal.z;
            }
            actor->angle = FACE(actor, actor->attacker);
            actor->time = 0;
            actor->step++;
        case 2:
            if (actor->time >= 2) {
                if (actor->motion != data->motions[3]) {
                    BtlMotionSetTime(actor, 8.0f);
                }
                FxAfterimageSnapshot(actor, 0, 1.0f, 1.0f, 1.0f);
                actor->time = 0;
                actor->step++;
            }
            break;
        case 3:
            BtlUnitMoveDir(actor, 0, 3, 0.0f);
            actor->angle = FACE(actor, actor->attacker);
            actor->fade += 0.0625f;
            if (actor->fade > 1.0f) {
                actor->fade = 1.0f;
                if (actor->motion != data->motions[3]) {
                    actor->flags &= 0xFFFFFFF7;
                    actor->step++;
                } else {
                    BtlUnitStateResume(actor);
                }
            }
            break;
        case 4:
            actor->angle = FACE(actor, actor->attacker);
            if (BtlMotionEventFind(actor, 1, 0) || BtlMotionEventFind(actor, 3, 0)) {
                old = actor->life;
                actor->life = 0x86;
                actor->target = actor->attacker;
                if (BtlUnitAttackReaches(actor)) {
                    Actor *other = &btlUnits[actor->target];

                    other->flags |= 1;
                    BtlHitResolve(actor, other, (actor->angle - 0x8000) & 0xFFFF);
                }
                actor->life = old;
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
