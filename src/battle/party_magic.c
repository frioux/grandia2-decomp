/* A party member using an item and casting magic. */
#include "common.h"
#include "btl_actor.h"
#include "btl_motion.h"
#include "slots.h"
#include "battle.h"

#define ANGLE(x, z) ((s32)((double)atan2f(x, z) * 65536.0 / 6.283184))

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct {
    u8 unk0[1];
    s8 type;
    u8 unk2[0x4];
    s16 slow;
    s16 fast;
    s8 unkA;
    u8 unkB[0xB];
    s8 flags;
    u8 unk17[0x5];
    s8 keep;
    u8 unk1D[0x1];
} LocalSkill;

typedef struct {
    u8 name[0x48];
    s32 skill;
    u8 unk4C[0x4];
} Item;

typedef struct {
    void *motion;
    void *events;
    s32 running;
} Work;

typedef struct {
    u8 unk0[0x24];
    s8 counts[0x400];
} Save;

/* A battle object as far as its loading routines use it. */
typedef struct {
    void *unk0;
    void *unk4;
    s32 state;
} LoadWork;

typedef struct {
    u8 unk0[2];
    u8 name[0x12];
    s16 cost;
    u8 unk16[0x1];
    s8 type;
    u8 unk18[0x6];
    s16 slow;
    s16 fast;
    s16 speed;
    s8 effect;
    u8 unk25[0xB];
    u8 flags;
    u8 unk31[0x3B];
} Move;

extern Item *gItems;
extern ChrParam *btlChrParams;
extern Save btlSaveStatus;
extern s32 btlEnemiesLeft;
extern s32 btlUnitHeldItem[];
extern f32 btlUnitItemRecoveryCut[];
extern void BtlUnitSetState(Actor *, s32);
extern void BtlSchedActStart(Actor *);
extern void BtlSchedActFinish(s32);
extern s32 BtlUnitTurnToTarget(Actor *);
extern f32 BtlMotionKeyTime(Actor *, s32, s32);
extern void EffectAdvanceStep(void);
extern s32 BtlMotionEventFind(Actor *, s32, s32 *);
extern void EffectLoad(s32, Actor *, f32);
extern void MessageShow(u8 *, s32, s32);
extern void SoundSetVolume(s32, s32, s32);
extern void *BattleAlloc(s32);
extern void BattleFree(void *);
extern s32 ArchiveReadAsync(s32 archive, s32 entry, void *buffer);
extern u8 *PackEntry(s32 *pack, s32 i);
extern void *PackEntryCopy(s32 *pack, s32 i);
extern void *BtlChunkUnpackAlloc(u8 **stream);
extern s32 *btlReadBuffer;
extern Move *gPartyMoves;
extern f32 btlUnitMpCostRate[];
extern f32 btlUnitCastBonus[];
extern void BtlChrMoveLoadUpdate(Actor *);
extern void UnitEffectSetState(s32, s32);
extern void VoicePlayStored(void);

void PartyCastMotionLoad(Actor *object);

static inline void Return(Actor *actor, MemberData *data) {
    actor->turnPhase = 1;
    actor->charge = btlChrParams[data->character - 1].skillWait * 0.0001f - btlUnitItemRecoveryCut[actor->index];
    actor->goal = actor->position;
    BtlUnitSetState(actor, 0x80);
}

void BtlChrStateItem(Actor *actor) {
    MemberData *data = ((MemberData *)actor->data);
    Work *work = actor->work;
    Actor *target = &btlUnits[actor->target];
    void *old;
    f32 key;

    switch (actor->state) {
    case 0:
        if (btlEnemiesLeft <= 0) {
            actor->goal = actor->position;
            BtlUnitSetState(actor, 0x83);
            return;
        }
        if (actor->step == 0) {
            LocalSkill *skill = (LocalSkill *)((u8 *)gItems + gItems[actor->command].skill);
            if (actor->sheet.unkC0 >= 10) {
                actor->charge = 0.0f;
                actor->delayScale = 1.0f;
            } else if (actor->sheet.unkC0 >= 5) {
                actor->rate = 1.0f / skill->fast;
            } else {
                actor->rate = 1.0f / ((skill->slow - skill->fast) * ((5 - actor->sheet.unkC0) * 0.2f) + skill->fast);
            }
            SET_MOTION(actor, data->motions[2], data->events[2], 0.0f);
            actor->step++;
        } else if (actor->frame == actor->last && actor->motion == data->motions[2]) {
            SET_MOTION(actor, data->motions[3], data->events[3], 0.0f);
        }
        BtlUnitTurnToTarget(actor);
        if (actor->charge <= 0.0f) {
            actor->rate = 0.0f;
            actor->charge = 0.0f;
            {
                LocalSkill *skill = (LocalSkill *)((u8 *)gItems + gItems[actor->command].skill);
                if ((skill->flags & 0x80) && skill->type == 1 && !(target->sheet.status & 0x80)) {
                    btlSaveStatus.counts[actor->command]++;
                    btlUnitHeldItem[actor->index] = 0;
                    SET_MOTION(actor, data->motions[0], data->events[0], 0.0f);
                    actor->turnPhase = 1;
                    actor->charge = btlChrParams[data->character - 1].skillWait * 0.0001f - btlUnitItemRecoveryCut[actor->index];
                    actor->goal = actor->position;
                    BtlUnitSetState(actor, 0x80);
                    return;
                }
                BtlSchedActStart(actor);
                MessageShow(gItems[actor->command].name, 0x12, 0xB4);
                SoundSetVolume(0x7E, 0xE0, 0xF5);
                actor->step = 0;
                actor->state++;
            }
        }
        break;
    case 1:
        switch (actor->step) {
        case 0:
            actor->time = 0;
            actor->work = BattleAlloc(0xC);
            work = actor->work;
            work->running = 1;
            actor->step++;
        case 1:
            BtlUnitTurnToTarget(actor);
            PartyCastMotionLoad(actor);
            if (actor->frame == actor->last && actor->motion == data->motions[2]) {
                SET_MOTION(actor, data->motions[3], data->events[3], 0.0f);
            }
            if (work->running == 0 && actor->motion == data->motions[3]) {
                actor->step = 0;
                actor->state++;
            }
            break;
        }
        break;
    case 2:
        if (actor->step == 0) {
            old = actor->events;
            actor->events = work->events;
            key = BtlMotionKeyTime(actor, 3, 0);
            actor->events = old;
            EffectLoad(((LocalSkill *)((u8 *)gItems + gItems[actor->command].skill))->unkA, actor, key);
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
    case 4:
        break;
    case 5:
        BattleFree(work->motion);
        BattleFree(work->events);
        BattleFree(actor->work);
        if (btlUnitHeldItem[actor->index] > 0) {
            LocalSkill *skill = (LocalSkill *)((u8 *)gItems + gItems[actor->command].skill);
            if (skill->keep < 100) {
                if (syRand() * (1.0f / 32768.0f) >= skill->keep * 0.01f) {
                    btlSaveStatus.counts[actor->command]++;
                }
            }
            btlUnitHeldItem[actor->index] = 0;
        }
        SET_MOTION(actor, data->motions[0], data->events[0], 0.0f);
        actor->turnPhase = 1;
        actor->charge = btlChrParams[data->character - 1].skillWait * 0.0001f - btlUnitItemRecoveryCut[actor->index];
        actor->goal = actor->position;
        BtlUnitSetState(actor, 0x80);
        BtlSchedActFinish(actor->index);
        SoundSetVolume(0x7E, 0xFF, 0xF5);
        break;
    }
}

void PartyCastMotionLoad(Actor *object) {
    LoadWork *work = object->work;
    s32 *record = ((s32 *)object->data);
    u8 *stream;

    if (work->state == 1) {
        if (ArchiveReadAsync(4, (*record - 1) * 16 | 3, 0) != 0) {
            stream = PackEntry(btlReadBuffer, 0);
            work->unk0 = BtlChunkUnpackAlloc(&stream);
            work->unk4 = PackEntryCopy(btlReadBuffer, 1);
            BattleFree(btlReadBuffer);
            work->state = 0;
        }
    }
}

void BtlChrStateMagic(Actor *actor) {
    MemberData *data = ((MemberData *)actor->data);
    Work *work = actor->work;
    Actor *target = &btlUnits[actor->target];
    void *old;
    f32 key;
    f32 penalty;
    s32 kind;

    switch (actor->state) {
    case 0:
        if (btlEnemiesLeft <= 0) {
            actor->goal = actor->position;
            BtlUnitSetState(actor, 0x83);
            return;
        }
        if (actor->step == 0) {
            Move *move;

            kind = actor->command;
            move = &gPartyMoves[kind];
            if (kind < 5) {
                penalty = (5 - actor->sheet.elementLevels[0]) * 0.08f;
            } else if (kind < 10) {
                penalty = (5 - actor->sheet.elementLevels[1]) * 0.08f;
            } else if (kind < 16) {
                penalty = (5 - actor->sheet.elementLevels[5]) * 0.08f;
            } else if (kind < 21) {
                penalty = (5 - actor->sheet.elementLevels[2]) * 0.08f;
            } else if (kind < 25) {
                penalty = (5 - actor->sheet.elementLevels[6]) * 0.08f;
            } else if (kind < 30) {
                penalty = (5 - actor->sheet.elementLevels[3]) * 0.08f;
            } else if (kind < 36) {
                penalty = (5 - actor->sheet.elementLevels[7]) * 0.08f;
            } else {
                penalty = (5 - actor->sheet.elementLevels[4]) * 0.08f;
            }
            if (penalty < -0.39f && actor->level >= 5) {
                actor->charge = 0.0f;
                actor->delayScale = 1.0f;
            } else {
                if (penalty < 0.0f) {
                    penalty = 0.0f;
                }
                penalty += (5 - actor->level) * 0.15f;
                actor->rate = 1.0f / ((move->slow - move->fast) * penalty + move->fast);
            }
            SET_MOTION(actor, data->motions[4], data->events[4], 0.0f);
            UnitEffectSetState(actor->index, 1);
            actor->step++;
        } else if (actor->frame == actor->last && actor->motion == data->motions[4]) {
            SET_MOTION(actor, data->motions[5], data->events[5], 0.0f);
        }
        if (actor->charge <= 0.0f) {
            Move *move;

            move = &gPartyMoves[actor->command];
            actor->rate = 0.0f;
            actor->charge = 0.0f;
            if (actor->sheet.mp < (s32)floorf(move->cost * btlUnitMpCostRate[actor->index] + 0.001f) || (actor->sheet.status & 0x20) ||
                ((move->flags & 0x80) && move->type == 1 && !(target->sheet.status & 0x80))) {
                actor->turnPhase = 1;
                actor->charge = move->speed * 0.0001f - btlUnitCastBonus[actor->index];
                actor->goal = actor->position;
                BtlUnitSetState(actor, 0x80);
                return;
            }
            BtlSchedActStart(actor);
            MessageShow(gPartyMoves[actor->command].name, 0x12, 0xB4);
            SoundSetVolume(0x7E, 0xE0, 0xF5);
            UnitEffectSetState(actor->index, 2);
            actor->sheet.mp -= (s32)floorf(move->cost * btlUnitMpCostRate[actor->index] + 0.001f);
            if (actor->sheet.mp < 0) {
                actor->sheet.mp = 0;
            } else if (actor->sheet.mp > actor->sheet.maxMp) {
                actor->sheet.mp = actor->sheet.maxMp;
            }
            actor->step = 0;
            actor->state++;
        }
        break;
    case 1:
        BtlUnitTurnToTarget(actor);
        if (actor->frame == actor->last && actor->motion == data->motions[4]) {
            SET_MOTION(actor, data->motions[5], data->events[5], 0.0f);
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
            if (actor->frame == actor->last && actor->motion == data->motions[4]) {
                SET_MOTION(actor, data->motions[5], data->events[5], 0.0f);
            }
            if (work->running == 0 && actor->motion == data->motions[5]) {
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
            EffectLoad(gPartyMoves[actor->command].effect, actor, key);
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
        SET_MOTION(actor, data->motions[0], data->events[0], 0.0f);
        actor->turnPhase = 1;
        actor->charge = gPartyMoves[actor->command].speed * 0.0001f - btlUnitCastBonus[actor->index];
        actor->goal = actor->position;
        BtlUnitSetState(actor, 0x80);
        BtlSchedActFinish(actor->index);
        SoundSetVolume(0x7E, 0xFF, 0xF5);
        break;
    }
}
