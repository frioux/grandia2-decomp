/* Parked: score 140, same size. An item throw state machine; float registers of the cast rate, store order of the motion reset. */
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
    u8 unk3C[4];
    Motion *cast;
    Motion *hold;
    u8 unk48[0x28];
    s32 idleFlags;
    u8 unk74[4];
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
    u8 unk7C[4];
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
    u8 unk124[0x9C];
    s32 status;
    u8 unk1C4[0x20];
    s32 level;
    u8 unk1E8[0x6C];
} Actor;

typedef struct {
    u8 unk0[1];
    s8 type;
    u8 unk2[4];
    s16 slow;
    s16 fast;
    s8 unkA;
    u8 unkB[0xB];
    s8 flags;
    u8 unk17[5];
    s8 keep;
} Skill;

typedef struct {
    u8 name[0x48];
    s32 skill;
    u8 unk4C[4];
} Item;

typedef struct {
    u8 unk0[0x1C];
    s16 speed;
    u8 unk1E[0x32];
} Creature;

typedef struct {
    void *motion;
    s32 flags;
    s32 running;
} Work;

typedef struct {
    u8 unk0[0x24];
    s8 counts[0x400];
} Save;

extern Actor btlUnits[];
extern Item *gItems;
extern Creature *btlChrParams;
extern Save btlOptions;
extern s32 btlEnemiesLeft;
extern s32 btlUnitHeldItem[];
extern f32 btlUnitItemRecoveryCut[];
extern void BtlUnitSetState(Actor *, s32);
extern void BtlSchedActStart(Actor *);
extern void BtlSchedActFinish(s32);
extern void BtlUnitTurnToTarget(Actor *);
extern f32 BtlMotionKeyTime(Actor *, s32, s32);
extern void PartyCastMotionLoad(Actor *);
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
    actor->last = start;
    actor->frame = start;
    actor->unk30 = flags;
    actor->motion = motion;
    actor->end = (f32)frames - 1.0f;
}

static inline void Return(Actor *actor, Data *data) {
    actor->unkC0 = 1;
    actor->wait = btlChrParams[data->kind - 1].speed * 0.0001f - btlUnitItemRecoveryCut[actor->index];
    actor->previous = actor->position;
    BtlUnitSetState(actor, 0x80);
}

void BtlChrStateItem(Actor *actor) {
    Data *data = actor->data;
    Work *work = actor->work;
    Actor *target = &btlUnits[actor->target];
    s32 old;
    f32 key;

    switch (actor->state) {
        case 0:
            if (btlEnemiesLeft <= 0) {
                actor->previous = actor->position;
                BtlUnitSetState(actor, 0x83);
                return;
            }
            if (actor->step == 0) {
                Skill *skill = (Skill *)((u8 *)gItems + gItems[actor->item].skill);
                if (actor->level >= 10) {
                    actor->wait = 0.0f;
                    actor->unkD4 = 1.0f;
                } else if (actor->level >= 5) {
                    actor->rate = 1.0f / skill->fast;
                } else {
                    actor->rate = 1.0f / ((skill->slow - skill->fast) * ((5 - actor->level) * 0.2f) + skill->fast);
                }
                {
                    Motion *m = data->cast;
                    s32 flags = data->castFlags;

                    SetMotion(actor, m, flags, 0.0f);
                }
                actor->step++;
            } else if (actor->frame == actor->last && actor->motion == data->cast) {
                {
                    Motion *m = data->hold;
                    s32 flags = data->holdFlags;

                    SetMotion(actor, m, flags, 0.0f);
                }
            }
            BtlUnitTurnToTarget(actor);
            if (actor->wait <= 0.0f) {
                actor->rate = 0.0f;
                actor->wait = 0.0f;
{
                Skill *skill = (Skill *)((u8 *)gItems + gItems[actor->item].skill);
                if ((skill->flags & 0x80) && skill->type == 1 && !(target->status & 0x80)) {
                    btlOptions.counts[actor->item]++;
                    {
                        Motion *arg1 = data->idle;
                        s32 arg2 = data->idleFlags;
                        u32 frames;

                        actor->motion = arg1;
                        actor->unk30 = arg2;
                        btlUnitHeldItem[actor->index] = 0;
                        frames = arg1->frames;
                        actor->unk34 = arg2;
                        actor->last = 0.0f;
                        actor->frame = 0.0f;
                        actor->end = (f32)frames - 1.0f;
                    }
                    actor->unkC0 = 1;
                    actor->wait = btlChrParams[data->kind - 1].speed * 0.0001f - btlUnitItemRecoveryCut[actor->index];
                    actor->previous = actor->position;
                    BtlUnitSetState(actor, 0x80);
                    return;
                }
                BtlSchedActStart(actor);
                MessageShow(gItems[actor->item].name, 0x12, 0xB4);
                SoundSetVolume(0x7E, 0xE0, 0xF5);
                actor->step = 0;
                actor->state++;
            }
                }
            break;
        case 1:
            switch (actor->step) {
                case 0:
                    actor->unk4C = 0;
                    work = BattleAlloc(0xC);
                    work->running = 1;
                    actor->work = work;
                    actor->step++;
                case 1:
                    BtlUnitTurnToTarget(actor);
                    PartyCastMotionLoad(actor);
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
        case 2:
            if (actor->step == 0) {
                old = actor->unk30;
                actor->unk30 = work->flags;
                key = BtlMotionKeyTime(actor, 3, 0);
                actor->unk30 = old;
                EffectLoad(((Skill *)((u8 *)gItems + gItems[actor->item].skill))->unkA, actor, key);
                actor->step++;
            }
            BtlUnitTurnToTarget(actor);
            break;
        case 3:
            switch (actor->step) {
                case 0:
                    if (actor->target != actor->index) {
                        actor->angle = ANGLE(target->position.x - actor->position.x, target->position.z - actor->position.z);
                    }
                    SetMotion(actor, work->motion, work->flags, 0.0f);
                    actor->unk2C = 0;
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
        case 4:
            BattleFree(work->motion);
            BattleFree((void *)work->flags);
            BattleFree(actor->work);
            if (btlUnitHeldItem[actor->index] > 0) {
                Skill *skill = (Skill *)((u8 *)gItems + gItems[actor->item].skill);
                if (skill->keep < 100) {
                    if (syRand() * (1.0f / 32768.0f) >= skill->keep * 0.01f) {
                        btlOptions.counts[actor->item]++;
                    }
                }
                btlUnitHeldItem[actor->index] = 0;
            }
            {
                Motion *m = data->idle;
                s32 flags = data->idleFlags;

                SetMotion(actor, m, flags, 0.0f);
            }
            actor->unkC0 = 1;
            actor->wait = btlChrParams[data->kind - 1].speed * 0.0001f - btlUnitItemRecoveryCut[actor->index];
            actor->previous = actor->position;
            BtlUnitSetState(actor, 0x80);
            BtlSchedActFinish(actor->index);
            SoundSetVolume(0x7E, 0xFF, 0xF5);
            break;
        case 5:
            break;
    }
}
