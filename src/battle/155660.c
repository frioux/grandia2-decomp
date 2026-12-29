#include "common.h"
#include "btl_motion.h"
#include "slots.h"

typedef struct {
    s32 kind;
    u8 unk4[0x34];
    Motion *idle;
    u8 unk3C[0xC];
    Motion *cast;
    Motion *hold;
    u8 unk50[0x20];
    void *idleEvents;
    u8 unk74[0xC];
    void *castEvents;
    void *holdEvents;
} Data;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct {
    s32 index;
    u8 unk4[0x24];
    Motion *motion;
    Motion *shape;
    void *events;
    void *nextEvents;
    f32 frame;
    u8 unk3C[4];
    f32 last;
    f32 end;
    u8 unk48[4];
    s32 unk4C;
    s32 state;
    s32 step;
    s32 target;
    u8 unk5C[0x1C];
    s32 item;
    s32 rank;
    Vec3 position;
    Vec3 previous;
    u8 unk98[0x10];
    s32 angle;
    u8 unkAC[0x14];
    s32 unkC0;
    u8 unkC4[4];
    f32 wait;
    f32 rate;
    u8 unkD0[4];
    f32 unkD4;
    u8 unkD8[0x40];
    void *work;
    u8 unk11C[4];
    Data *data;
    u8 unk124[0x14];
    s32 maxPoints;
    s32 points;
    u8 unk140[0x80];
    s32 status;
    s32 levels[8];
    u8 unk1E4[0x70];
} Actor;

typedef struct {
    u8 unk0[2];
    u8 name[0x12];
    s16 cost;
    u8 unk16[1];
    s8 type;
    u8 unk18[6];
    s16 slow;
    s16 fast;
    s16 speed;
    s8 effect;
    u8 unk25[0xB];
    u8 flags;
    u8 unk31[0x3B];
} Move;

typedef struct {
    void *motion;
    void *events;
    s32 running;
} Work;

extern Actor btlUnits[];
extern Move *gPartyMoves;
extern s32 btlEnemiesLeft;
extern f32 btlUnitMpCostRate[];
extern f32 btlUnitCastBonus[];
extern void BtlUnitSetState(Actor *, s32);
extern void BtlSchedActStart(Actor *);
extern void BtlSchedActFinish(s32);
extern void BtlUnitTurnToTarget(Actor *);
extern f32 BtlMotionKeyTime(Actor *, s32, s32);
extern void BtlChrMoveLoadUpdate(Actor *);
extern void UnitEffectSetState(s32, s32);
extern void VoicePlayStored(void);
extern void EffectAdvanceStep(void);
extern s32 BtlMotionEventFind(Actor *, s32, s32);
extern void EffectLoad(s32, Actor *, f32);
extern void MessageShow(u8 *, s32, s32);
extern void SoundSetVolume(s32, s32, s32);
extern void *BattleAlloc(s32);
extern void BattleFree(void *);

#define ANGLE(x, z) ((s32)((double)atan2f(x, z) * 65536.0 / 6.283184))

void BtlChrStateMagic(Actor *actor) {
    Data *data = actor->data;
    Work *work = actor->work;
    Actor *target = &btlUnits[actor->target];
    void *old;
    f32 key;
    f32 penalty;
    s32 kind;

    switch (actor->state) {
    case 0:
        if (btlEnemiesLeft <= 0) {
            actor->previous = actor->position;
            BtlUnitSetState(actor, 0x83);
            return;
        }
        if (actor->step == 0) {
            Move *move;

            kind = actor->item;
            move = &gPartyMoves[kind];
            if (kind < 5) {
                penalty = (5 - actor->levels[0]) * 0.08f;
            } else if (kind < 10) {
                penalty = (5 - actor->levels[1]) * 0.08f;
            } else if (kind < 16) {
                penalty = (5 - actor->levels[5]) * 0.08f;
            } else if (kind < 21) {
                penalty = (5 - actor->levels[2]) * 0.08f;
            } else if (kind < 25) {
                penalty = (5 - actor->levels[6]) * 0.08f;
            } else if (kind < 30) {
                penalty = (5 - actor->levels[3]) * 0.08f;
            } else if (kind < 36) {
                penalty = (5 - actor->levels[7]) * 0.08f;
            } else {
                penalty = (5 - actor->levels[4]) * 0.08f;
            }
            if (penalty < -0.39f && actor->rank >= 5) {
                actor->wait = 0.0f;
                actor->unkD4 = 1.0f;
            } else {
                if (penalty < 0.0f) {
                    penalty = 0.0f;
                }
                penalty += (5 - actor->rank) * 0.15f;
                actor->rate = 1.0f / ((move->slow - move->fast) * penalty + move->fast);
            }
            SET_MOTION(actor, data->cast, data->castEvents, 0.0f);
            UnitEffectSetState(actor->index, 1);
            actor->step++;
        } else if (actor->frame == actor->last && actor->motion == data->cast) {
            SET_MOTION(actor, data->hold, data->holdEvents, 0.0f);
        }
        if (actor->wait <= 0.0f) {
            Move *move;

            move = &gPartyMoves[actor->item];
            actor->rate = 0.0f;
            actor->wait = 0.0f;
            if (actor->points < (s32)floorf(move->cost * btlUnitMpCostRate[actor->index] + 0.001f) || (actor->status & 0x20) ||
                ((move->flags & 0x80) && move->type == 1 && !(target->status & 0x80))) {
                actor->unkC0 = 1;
                actor->wait = move->speed * 0.0001f - btlUnitCastBonus[actor->index];
                actor->previous = actor->position;
                BtlUnitSetState(actor, 0x80);
                return;
            }
            BtlSchedActStart(actor);
            MessageShow(gPartyMoves[actor->item].name, 0x12, 0xB4);
            SoundSetVolume(0x7E, 0xE0, 0xF5);
            UnitEffectSetState(actor->index, 2);
            actor->points -= (s32)floorf(move->cost * btlUnitMpCostRate[actor->index] + 0.001f);
            if (actor->points < 0) {
                actor->points = 0;
            } else if (actor->points > actor->maxPoints) {
                actor->points = actor->maxPoints;
            }
            actor->step = 0;
            actor->state++;
        }
        break;
    case 1:
        BtlUnitTurnToTarget(actor);
        if (actor->frame == actor->last && actor->motion == data->cast) {
            SET_MOTION(actor, data->hold, data->holdEvents, 0.0f);
        }
        break;
    case 2:
        switch (actor->step) {
        case 0:
            actor->work = BattleAlloc(0xC);
            work = actor->work;
            work->running = 1;
            actor->step++;
        case 1:
            BtlUnitTurnToTarget(actor);
            BtlChrMoveLoadUpdate(actor);
            if (actor->frame == actor->last && actor->motion == data->cast) {
                SET_MOTION(actor, data->hold, data->holdEvents, 0.0f);
            }
            if (work->running == 0 && actor->motion == data->hold) {
                actor->step = 0;
                actor->state++;
            }
            break;
        }
        break;
    case 3:
        if (actor->step == 0) {
            old = actor->events;
            actor->events = work->events;
            key = BtlMotionKeyTime(actor, 3, 0);
            actor->events = old;
            EffectLoad(gPartyMoves[actor->item].effect, actor, key);
            actor->step++;
        }
        BtlUnitTurnToTarget(actor);
        break;
    case 4:
        switch (actor->step) {
        case 0:
            if (actor->target != actor->index) {
                actor->angle = ANGLE(target->position.x - actor->position.x, target->position.z - actor->position.z);
            }
            VoicePlayStored();
            SET_MOTION_SHAPE(actor, work->motion, NULL, work->events, 0.0f);
            actor->nextEvents = 0;
            actor->last = actor->end;
            actor->step++;
        case 1:
            if (BtlMotionEventFind(actor, 3, 0)) {
                EffectAdvanceStep();
                actor->step++;
            }
            break;
        }
        break;
    case 5:
        if (actor->step == 0) {
            UnitEffectSetState(actor->index, 4);
            actor->step++;
        }
        break;
    case 6:
        BattleFree(work->motion);
        BattleFree(work->events);
        BattleFree(actor->work);
        SET_MOTION(actor, data->idle, data->idleEvents, 0.0f);
        actor->unkC0 = 1;
        actor->wait = gPartyMoves[actor->item].speed * 0.0001f - btlUnitCastBonus[actor->index];
        actor->previous = actor->position;
        BtlUnitSetState(actor, 0x80);
        BtlSchedActFinish(actor->index);
        SoundSetVolume(0x7E, 0xFF, 0xF5);
        break;
    }
}
