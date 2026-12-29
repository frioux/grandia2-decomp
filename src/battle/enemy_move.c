/* The moves only enemies make. */
#include "common.h"
#include "btl_actor.h"
#include "slots.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec;

/* One of an enemy's own moves, in its data file. */
typedef struct {
    u8 name[0x12];
    s16 cost;
    s16 cost2;
    u8 unk16[0x8];
    u8 targets;
    s8 unnamed;
    u8 unk20[0x8];
    s16 recovery;
    u8 unk2A[0x12];
} EnemyMove;

typedef struct {
    u8 unk0[0xDC];
    EnemyMove moves[1];
} LocalEnemyData;

typedef struct {
    u8 unk0[0x3C];
} Unk120;

typedef struct {
    f32 x;
    f32 z;
    s32 unk8;
    s32 unkC;
} Point;

typedef struct {
    Motion *motion;
    Motion *shape;
    void *events;
    s32 pending;
} Work;

typedef struct {
    void *model;
    void *motion;
    void *data;
    s32 pending;
} LoadWork;

extern void FxCastAuraStart(Actor *);
extern void BtlUnitTurnToTarget(Actor *);
extern void BtlUnitSetState(Actor *, s32);
extern void BtlLightFadeStart(Actor *, s32, s32, f32);
extern void BtlSchedActStart(Actor *object);
extern void MessageShow(u8 *text, s32 length, s32 frames);
extern void SoundSetVolume(s32 handle, s32 volume, s32 time);
extern void BtlSchedActFinish(s32 actor);
extern Actor btlUnits[];
extern s32 gSpecialBattle;
extern s32 BtlUnitApproachTarget(Actor *);
extern void FxFailLabelShow(Actor *, f32);
extern s32 BtlMotionEventFind(Actor *, s32, s32 *);
extern s32 BtlUnitAttackReaches(Actor *);
extern void UnitHitReaction(Actor *, s32, s32, f32);
extern void BtlHitResolve(Actor *, Actor *, s32);
extern void BtlFindOpenSpots(Point *, s32);
extern void *BattleAlloc(s32);
extern f32 BtlMotionKeyTime(Actor *, s32, s32);
extern void EffectLoad(s32, Actor *, f32);
extern void EffectAdvanceStep(void);
extern void BattleFree(void *);
extern void *btlReadBuffer;
extern s32 ArchiveReadAsync(s32 archive, s32 entry, void *buffer);
extern void *PackEntry(void *, s32);
extern void *PackEntryCopy(void *, s32);
extern void *BtlChunkUnpackAlloc(void *);

void EnemyCastMotionLoad(Actor *actor);

void ActionEnemyChargeMove(Actor *actor) {
    EnemyData *data = actor->data;
    EnemySkill *skill;

    switch (actor->step) {
    case 0:
        if (actor->motion != data->motions[0]) {
            SET_MOTION_SHAPE(actor, data->motions[0], data->shapes[0], data->events[0], 0.0f);
        }
        skill = &data->skills[actor->skill];
        actor->rate = 1.0f / skill->time;
        if (skill->keep == 0) {
            SET_MOTION_SHAPE(actor, data->motions[2], data->shapes[2], data->events[2], 0.0f);
            FxCastAuraStart(actor);
        }
        actor->step++;
    case 1:
        BtlUnitTurnToTarget(actor);
        if (actor->charge <= 0.0f) {
            actor->rate = 0.0f;
            actor->charge = 0.0f;
            BtlUnitSetState(actor, 0xA5);
        }
        break;
    }
}

/* Starts the enemy's chosen move: pays for it and calls out its name. */
s32 BtlEnemyMoveBegin(Actor *object) {
    LocalEnemyData *can = ((EnemyData *)object->data);
    EnemyMove *move = &can->moves[object->skill];

    if (move->cost > 0 && (object->sheet.mp < move->cost || (object->sheet.status & 0x20))) {
        goto fail;
    }
    if (move->cost2 > 0 && (object->sheet.sp < move->cost2 || (object->sheet.status & 0x40))) {
    fail:
        can = 0;
    }
    if (!(object->sheet.status & 8)) {
        switch ((s8)(move->targets - 1)) {
        case 7:
            if (object->target != object->index) {
                can = 0;
            }
            break;
        case 0:
        case 1:
        case 2:
        case 10:
        case 11:
            if (object->target <= 3) {
                can = 0;
            }
            break;
        case 9:
            break;
        default:
            if (object->target >= 4) {
                can = 0;
            }
            break;
        }
    }
    if (can == 0) {
        object->turnPhase = 1;
        object->charge = move->recovery * 0.0001f;
        object->goal = object->position;
        BtlUnitSetState(object, 0x80);
        return 0;
    }
    object->sheet.mp -= move->cost;
    if (object->sheet.mp < 0) {
        object->sheet.mp = 0;
    } else if (object->sheet.maxMp < object->sheet.mp) {
        object->sheet.mp = object->sheet.maxMp;
    }
    object->sheet.sp -= move->cost2;
    if (object->sheet.sp < 0) {
        object->sheet.sp = 0;
    } else if (object->sheet.maxSp < object->sheet.sp) {
        object->sheet.sp = object->sheet.maxSp;
    }
    if (move->unnamed == 0) {
        BtlLightFadeStart(object, 1, 0x20, 0.25f);
        BtlSchedActStart(object);
        MessageShow(move->name, 0x12, 0xB4);
        SoundSetVolume(0x7E, 0xE0, 0xF5);
    }
    return 1;
}

void BtlEnemyStartRecovery(Actor *object) {
    u8 *record = ((u8 *)object->data);

    BtlUnitSetState(object, 0x80);
    record += object->skill * 0x3C;
    object->turnPhase = 1;
    object->charge = *(s16 *)(record + 0x104) * 0.0001f;
    BtlLightFadeStart((Actor *)0, 0x10, 0x20, 0.0f);
    SoundSetVolume(0x7E, 0xFF, 0xF5);
    BtlSchedActFinish(object->index);
}

/* An enemy's skill used at close range: run up, strike, step back. */
void ActionEnemyMeleeMove(Actor *actor) {
    EnemyData *data = actor->data;
    Actor *target = &btlUnits[actor->target];
    Point point;

    switch (actor->state) {
    case 0:
        switch (actor->step) {
        case 0:
            if (!BtlEnemyMoveBegin(actor)) {
                return;
            }
            SET_MOTION_SHAPE(actor, data->motions[1], data->shapes[1], data->events[1], 0.0f);
            actor->step++;
        case 1:
            if (BtlUnitApproachTarget(actor)) {
                actor->step++;
            }
            if (--actor->timer <= 0) {
                FxFailLabelShow(actor, data->skills[actor->skill].wait * 0.0001f);
            }
            break;
        case 2:
            actor->flags |= 1;
            SET_MOTION_SHAPE(actor, data->motions[3], data->shapes[3], data->events[3], 0.0f);
            actor->last = actor->end;
            actor->nextEvents = NULL;
            actor->step++;
        case 3:
            BtlUnitTurnToTarget(actor);
            if (BtlMotionEventFind(actor, 3, 0) && BtlUnitAttackReaches(actor)) {
                EnemySkill *skill = &data->skills[actor->skill];
                s32 angle = ANGLE(actor->position.x - target->position.x, actor->position.z - target->position.z);

                if (skill->attackPower > 0) {
                    UnitHitReaction(target, angle, ((skill->attackType + 1) << 8) | 3, 0.0f);
                } else {
                    UnitHitReaction(target, angle, 3, 0.0f);
                }
            }
            if (BtlMotionEventFind(actor, 1, 0)) {
                if (BtlUnitAttackReaches(actor)) {
                    BtlHitResolve(actor, target,
                        ANGLE(actor->position.x - target->position.x, actor->position.z - target->position.z));
                }
                actor->flags &= 0xFFFFFFFE;
                actor->state++;
                actor->step = 0;
                actor->turnPhase = 1;
                actor->charge = data->skills[actor->skill].wait * 0.0001f;
                actor->step = 1;
            }
            break;
        }
        break;
    case 1:
        if (actor->step == 0 || actor->frame == actor->last) {
            if (gSpecialBattle <= 100) {
                BtlFindOpenSpots(&point, 1);
                actor->goal.x = point.x;
                actor->goal.z = point.z;
            }
            BtlUnitSetState(actor, 0x80);
        }
        break;
    }
}

/* Runs an enemy's skill: load its motion, start the effect, play it. */
void ActionEnemyCastMove(Actor *actor) {
    Work *work = actor->work;
    EnemyData *data = actor->data;
    Actor *target = &btlUnits[actor->target];

    switch (actor->state) {
    case 0:
        switch (actor->step) {
        case 0:
            if (!BtlEnemyMoveBegin(actor)) {
                return;
            }
            actor->work = BattleAlloc(0x10);
            work = actor->work;
            work->pending = 1;
            actor->step++;
        case 1:
            BtlUnitTurnToTarget(actor);
            EnemyCastMotionLoad(actor);
            if (work->pending == 0) {
                actor->state++;
                actor->step = 0;
            }
            break;
        }
        break;
    case 1:
        switch (actor->step) {
        case 0: {
            void *events = actor->events;
            f32 frame;

            actor->events = work->events;
            frame = BtlMotionKeyTime(actor, 3, 0);
            actor->events = events;
            EffectLoad(actor->command, actor, frame);
            if (actor->target != actor->index) {
                actor->angle = ANGLE(target->position.x - actor->position.x, target->position.z - actor->position.z);
            }
            actor->step++;
        }
        }
        break;
    case 2:
        switch (actor->step) {
        case 0:
            SET_MOTION_SHAPE(actor, work->motion, work->shape, work->events, 0.0f);
            actor->last = actor->end;
            actor->nextEvents = NULL;
            if (actor->target != actor->index) {
                actor->angle = ANGLE(target->position.x - actor->position.x, target->position.z - actor->position.z);
            }
            actor->step++;
        case 1:
            if (BtlMotionEventFind(actor, 3, 0)) {
                EffectAdvanceStep();
                actor->step++;
            }
            break;
        }
        break;
    case 3:
        break;
    case 4:
        BattleFree(work->motion);
        if (work->shape) {
            BattleFree(work->shape);
        }
        BattleFree(work->events);
        BattleFree(actor->work);
        SET_MOTION_SHAPE(actor, data->motions[0], data->shapes[0], data->events[0], 0.0f);
        actor->turnPhase = 1;
        actor->charge = data->skills[actor->skill].wait * 0.0001f;
        actor->goal = actor->position;
        BtlUnitSetState(actor, 0x80);
        BtlSchedActFinish(actor->index);
        SoundSetVolume(0x7E, 0xFF, 0xF5);
        break;
    }
}

void EnemyCastMotionLoad(Actor *actor) {
    LoadWork *load = ((LoadWork *)actor->work);
    s32 *id = ((s32 *)actor->data);
    void *entry;
    if (load->pending != 1) {
        return;
    }
    if (ArchiveReadAsync(5, (*id - (*id < 0x33 ? 1 : 0x15)) * 5 + 2, 0) == 0) {
        return;
    }
    entry = PackEntry(btlReadBuffer, 0);
    load->model = BtlChunkUnpackAlloc(&entry);
    entry = PackEntry(btlReadBuffer, 2);
    if (entry != btlReadBuffer) {
        load->motion = BtlChunkUnpackAlloc(&entry);
    } else {
        load->motion = NULL;
    }
    load->data = PackEntryCopy(btlReadBuffer, 1);
    BattleFree(btlReadBuffer);
    load->pending = 0;
}
