/* Parked: score 865, same size. A move's state machine (sibling of the item throw one); store order of the motion reset, float registers. */
#include "common.h"
#include "slots.h"

typedef struct {
    u32 unk0;
    u32 frames;
} Motion;

typedef struct {
    s32 kind;
    u8 unk4[0x34];
    Motion *idle;
    u8 unk3C[0xC];
    Motion *cast;
    Motion *hold;
    u8 unk50[0x20];
    s32 idleFlags;
    u8 unk74[0xC];
    s32 castFlags;
    s32 holdFlags;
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
    s32 unk2C;
    s32 unk30;
    s32 unk34;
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
    s32 flags;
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
extern s32 KeyListFind(Actor *, s32, s32);
extern void EffectLoad(s32, Actor *, f32);
extern void MessageShow(u8 *, s32, s32);
extern void SoundSetVolume(s32, s32, s32);
extern void *BattleAlloc(s32);
extern void BattleFree(void *);

#define ANGLE(x, z) ((s32)((double)atan2f(x, z) * 65536.0 / 6.283185307179586))

static inline void SetMotion(Actor *actor, Motion *motion, s32 flags, f32 start) {
    u32 frames;

    if (start < 0.0f) {
        start = 0.0f;
    }
    frames = motion->frames;
    actor->unk34 = flags;
    actor->unk30 = flags;
    actor->last = start;
    actor->frame = start;
    actor->motion = motion;
    actor->end = (f32)frames - 1.0f;
}

void BtlChrStateMagic(Actor *actor) {
    Data *data = actor->data;
    Work *work = actor->work;
    Actor *target = &btlUnits[actor->target];
    s32 old;
    f32 key;
    f32 penalty;
    s32 level;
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
                    level = actor->levels[0];
                } else if (kind < 10) {
                    level = actor->levels[1];
                } else if (kind < 16) {
                    level = actor->levels[5];
                } else if (kind < 21) {
                    level = actor->levels[2];
                } else if (kind < 25) {
                    level = actor->levels[6];
                } else if (kind < 30) {
                    level = actor->levels[3];
                } else if (kind < 36) {
                    level = actor->levels[7];
                } else {
                    level = actor->levels[4];
                }
                penalty = (5 - level) * 0.08f;
                if (penalty < -0.39f && actor->rank >= 5) {
                    actor->wait = 0.0f;
                    actor->unkD4 = 1.0f;
                } else {
                    if (penalty < 0.0f) {
                        penalty = 0.0f;
                    }
                    actor->rate = 1.0f / (move->fast + (move->slow - move->fast) * (penalty + (5 - actor->rank) * 0.15f));
                }
                SetMotion(actor, data->cast, data->castFlags, 0.0f);
                UnitEffectSetState(actor->index, 1);
                actor->step++;
            } else if (actor->frame == actor->last && actor->motion == data->cast) {
                SetMotion(actor, data->hold, data->holdFlags, 0.0f);
            }
            if (actor->wait <= 0.0f) {
                Move *move;

                move = &gPartyMoves[actor->item];
                actor->rate = 0.0f;
                actor->wait = 0.0f;
                if (actor->points < (s32)floorf(move->cost * btlUnitMpCostRate[actor->index] + 0.001f) || (actor->status & 0x20) || ((move->flags & 0x80) && move->type == 1 && !(target->status & 0x80))) {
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
                SetMotion(actor, data->hold, data->holdFlags, 0.0f);
            }
            break;
        case 2:
            switch (actor->step) {
                case 0:
                    work = BattleAlloc(0xC);
                    work->running = 1;
                    actor->work = work;
                    actor->step++;
                case 1:
                    BtlUnitTurnToTarget(actor);
                    BtlChrMoveLoadUpdate(actor);
                    if (actor->frame == actor->last && actor->motion == data->cast) {
                        {
                            Motion *m = data->hold;
                            s32 flags = data->holdFlags;

                            SetMotion(actor, m, flags, 0.0f);
                        }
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
                old = actor->unk30;
                actor->unk30 = work->flags;
                key = BtlMotionKeyTime(actor, 3, 0);
                actor->unk30 = old;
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
                    actor->unk2C = 0;
                    SetMotion(actor, work->motion, work->flags, 0.0f);
                    actor->step++;
                    actor->unk34 = 0;
                    actor->last = actor->end;
                case 1:
                    if (KeyListFind(actor, 3, 0)) {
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
            BattleFree((void *)work->flags);
            BattleFree(actor->work);
            SetMotion(actor, data->idle, data->idleFlags, 0.0f);
            actor->unkC0 = 1;
            actor->wait = gPartyMoves[actor->item].speed * 0.0001f - btlUnitCastBonus[actor->index];
            actor->previous = actor->position;
            BtlUnitSetState(actor, 0x80);
            BtlSchedActFinish(actor->index);
            SoundSetVolume(0x7E, 0xFF, 0xF5);
            break;
    }
}
