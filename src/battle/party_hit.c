/* A party member hit, guarding, knocked out or dodging, and defending. */
#include "common.h"
#include "btl_actor.h"
#include "slots.h"
#include "btl_motion.h"

#define SIN(a) (((f32 (*)(s32)) * (s32 *)njSinSlot)(a))
#define COS(a) (((f32 (*)(s32)) * (s32 *)njCosSlot)(a))
#define TURN(x, z) ((s32)((double)((f32 (*)(f32, f32)) * (s32 *)atan2fSlot)(x, z) * 65536.0 / 6.283184))
#define FACE(actor, other)                                                                                             \
    TURN(btlUnits[other].position.x - (actor)->position.x, btlUnits[other].position.z - (actor)->position.z)
#define TARGET btlUnits[actor->unk5C]
#define SLOT(type, address) ((type) * (s32 *)(address))

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct {
    u8 unk0[0x1A];
    u8 type;
} Effect;

typedef struct {
    u8 unk0[0x44];
    s32 effect;
    u8 unk48[0x8];
} Item;

typedef struct {
    u8 unk0[0x1E0];
    s32 unk1E0;
} Global;

typedef struct {
    u8 unk0[0x24];
    s32 start[3];
    f32 startSpin;
    u8 unk34[0x18];
    s32 current[3];
    f32 spin;
} Drifter;

typedef struct {
    u8 unk0[0x8];
    s32 step;
    s32 *target;
} DrifterState;

typedef struct {
    u8 unk0[0x4];
    u32 length;
} Anim;

typedef struct {
    u8 unk0[0x54];
    Anim *anim;
    u8 unk58[0x34];
    s32 loop;
} Record;

extern s32 btlActingUnit;
extern s32 btlHitStoredDamage;
extern s32 btlUnitCryDelay[];
extern s32 SePlay(s32, ActorVec *);
extern void BtlUnitSetState(Actor *, s32);
extern void BtlUnitChangeHp(Actor *, s32, s32);
extern void BtlUnitStateResume(Actor *);
extern s32 btlUnitPendingReflect[];
extern void ShakeOffset(Actor *actor, f32 x, f32 y, f32 z);
extern Actor btlUnits[];
extern s32 btlCharacterCries[];
extern f32 btlUnitCounterChance[];
extern s32 BtlUnitMoveDir(Actor *, s32, s32, f32);
extern s32 BtlMotionEventFind(Actor *, s32, s32 *);
extern void BtlHudComboPopupAdd(s32 index);
extern Item *gItems;
extern s32 btlPendingFocusUnit;
extern s32 btlPartyLeft;
extern s32 btlSlowTimer;
extern s32 btlSlowSkip;
extern s32 btlAbortStatus;
extern s32 btlStartMode;
extern Global *btlHandoff;
extern s32 btlPadPressed;
extern s32 *btlCameraShotActor;
extern s32 D_0016B920[][2];
extern void BtlSchedActStart(Actor *);
extern void BtlSchedActFinish(s32);
extern void UnitStatusApply(Actor *, s32);
extern void FxHitSpawn(s32, s32, f32 *, s32);
extern void ActorCalcPartySheet(Actor *, s32 *, s32);
extern f32 BtlMotionKeyTime(Actor *, s32, s32);
extern void BtlMotionSetTime(Actor *, f32);
extern void BtlUnitPartDispSet(Actor *, s32, s32);
extern void IpGaugeSetShown(s32);
extern void BtlFadeStart(s32, s32, s32, s32);
extern ActorVec *UnitPartPosition(s32, s32);
extern void SoundSetVolume(s32, s32, s32);
extern void CameraStart(s32, s32, Actor *, void (*)(void));
extern void MusicPlayStream(s32);
extern void VoicePlayStream(s32);
extern void VoicePlayStored(void);
extern void IpPanelSetMode(s32, s32, s32);
extern ChrParam *btlChrParams;
extern f32 btlUnitEvadeCounterChance[];
extern f32 btlUnitBlend[];
extern s32 gSpecialBattle;
extern s32 BtlUnitAttackReaches(Actor *);
extern void BtlFindOpenSpots(ActorVec *, s32);
extern void BtlHitResolve(Actor *, Actor *, s32);
extern void FxAfterimageSnapshot(Actor *, s32, f32, f32, f32);
extern void BtlUnitMoveClamped(Actor *, f32, f32);
extern void PtclBtlDustSpawn(s32, s32, f32, f32);
extern void BtlHudLabelMarkShow(Actor *);
extern f32 btlAverageSpeed;
extern s32 btlPhase;
extern s32 AiPickTarget(Actor *, s32, s32);
extern s32 BtlUnitTurnToTarget(Actor *);

void BtlCamProcGameOver(Drifter *obj, DrifterState *state);

void BtlChrStateHitRecover(void *arg0) {
    s32 *temp_a2;
    s32 temp_a0;
    s32 temp_a1;
    s32 temp_v1;
    if ((*((s32 *) (((u8 *) arg0) + 0x50))) == 0) {
        temp_v1 = *((s32 *) (((u8 *) arg0) + 0x54));
        switch (temp_v1) {
            case 0:
                *((f32 *) (((u8 *) arg0) + 0x3C)) = 0.5f;
                if ((*((s32 *) (((u8 *) arg0) + 0x1C0))) & 6) {
                if (btlActingUnit < 0xC) {
                    *((s32 *) (((u8 *) arg0) + 0x60)) = (s32) ((*((s32 *) (((u8 *) arg0) + 0x60))) | 8);
                }
                BtlUnitSetState(arg0, 0x42);
                return;
            }
                *((s32 *) (((u8 *) arg0) + 0x54)) = 1;
                *((s32 *) (((u8 *) arg0) + 0x60)) = (s32) ((*((s32 *) (((u8 *) arg0) + 0x60))) & 0xFFFFFFF7);
            case 1:
                temp_a2 = &btlUnitCryDelay[*((s32 *) (((u8 *) arg0) + 0))];
                temp_a1 = *temp_a2;
                if ((temp_a1 > 0) && (btlActingUnit == 0xC)) {
                *temp_a2 = temp_a1 - 1;
                if (btlUnitCryDelay[*((s32 *) (((u8 *) arg0) + 0))] <= 0) {
                    SePlay((*(*((s32 **) (((u8 *) arg0) + 0x120)))) + 0x25E, arg0 + 0x80);
                }
            }
                if ((*((f32 *) (((u8 *) arg0) + 0x38))) == (*((f32 *) (((u8 *) arg0) + 0x40)))) {
                temp_a0 = *((s32 *) (((*((s32 *) (((u8 *) arg0) + 0))) * 4) + ((u8 *) (&btlHitStoredDamage))));
                if (temp_a0 > 0) {
                    BtlUnitChangeHp(arg0, (s32) (((((f32) (*((s32 (**)()) syRandSlot))()) * 0.000030517578f) * 5.0f) + 5.5f), 7);
                    return;
                }
                BtlUnitStateResume(arg0);
            }
                break;
        }
    }
}

void BtlChrStateHitBlocked(Actor *actor) {
    MemberData *data = ((MemberData *)actor->data);

    if (actor->state == 0) {
        switch (actor->step) {
        case 0:
            btlUnitPendingReflect[actor->index] = 0;
            SET_MOTION(actor, data->motions[6], data->events[6], 0.0f);
            actor->last = actor->end;
            actor->speed = 1.0f;
            actor->events = actor->nextEvents = NULL;
            actor->step++;
            actor->position.y = 0;
            actor->time = 0;
        case 1: {
            f32 x = njSin(actor->angle) * 5.0f;
            ShakeOffset(actor, x, 0.0f, njCos(actor->angle) * 5.0f);
            if (actor->time >= 7) {
                actor->time = -1;
                actor->shake.z = 0.0f;
                actor->shake.y = 0.0f;
                actor->step++;
                actor->shake.x = 0.0f;
            }
            break;
        }
        case 2:
            if (actor->frame == actor->last) {
                actor->speed = 0;
                BtlUnitSetState(actor, 0x40);
            }
            break;
        }
    }
}

/* A party member knocked down: cry out, shake, slide back, and get up. */
void BtlChrStateHitLight(Actor *actor) {
    MemberData *data = actor->data;

    switch (actor->state) {
    case 0:
        switch (actor->step) {
        case 0:
            SePlay(btlCharacterCries[data->character - 1] + 8, &actor->position);
            if (btlUnitPendingReflect[actor->index] > 0) {
                if (btlUnitCounterChance[actor->index] > 0.0f) {
                    if (btlUnitCounterChance[actor->index] >= syRand() / 32768.0f && btlActingUnit == 0xC) {
                        BtlUnitChangeHp(
                            &btlUnits[btlUnitPendingReflect[actor->index] >> 16], (btlUnitPendingReflect[actor->index] & 0xFFFF) * 0.1f, 1);
                    }
                }
                btlUnitPendingReflect[actor->index] = 0;
            }
            SET_MOTION(actor, data->motions[8], data->events[8], 0.0f);
            actor->last = actor->end;
            actor->nextEvents = NULL;
            actor->position.y = 0.0f;
            actor->time = 0;
            actor->step++;
        case 1:
            ShakeOffset(actor, njSin(actor->angle) * 5.0f, 0.0f, njCos(actor->angle) * 5.0f);
            if (actor->time >= 7) {
                actor->step++;
                actor->shake.x = actor->shake.y = actor->shake.z = 0.0f;
            }
            break;
        case 2:
            if (actor->push > 0.0f) {
                BtlUnitMoveDir(actor, actor->angle + 0x8000, 3, actor->push);
                actor->push -= 1.0f;
            }
            if (BtlMotionEventFind(actor, 2, 0)) {
                BtlUnitSetState(actor, 0x40);
                actor->speed = 0.0f;
            }
            break;
        }
        break;
    }
}

/* Runs a combatant's damage reaction and its recovery. */
void BtlChrStateHitHeavy(Actor *actor) {
    MemberData *data = ((MemberData *)actor->data);

    switch (actor->state) {
    case 0:
        switch (actor->step) {
        case 0:
            if (!(actor->status & 6)) {
                SePlay(btlCharacterCries[((MemberData *)data)->character - 1] + 9, &actor->position);
            }
            if (btlUnitPendingReflect[actor->index] > 0) {
                f32 *chance = &btlUnitCounterChance[actor->index];

                if (*chance > 0.0f) {
                    if (syRand() * (1.0f / 32768.0f) <= *chance && btlActingUnit == 0xC) {
                        BtlUnitChangeHp(&btlUnits[btlUnitPendingReflect[actor->index] >> 16], (s32)((btlUnitPendingReflect[actor->index] & 0xFFFF) * 0.1f), 1);
                    }
                }
                btlUnitPendingReflect[actor->index] = 0;
            }
            SET_MOTION(actor, data->motions[9], data->events[9], 0.0f);
            actor->nextEvents = 0;
            actor->position.y = 0.0f;
            actor->step++;
            actor->last = actor->end;
            actor->time = 0;
        case 1: {
            f32 x = njSin(actor->angle) * 5.0f;

            ShakeOffset(actor, x, 0.0f, njCos(actor->angle) * 5.0f);
            if (actor->time >= 7) {
                actor->step++;
                actor->time = -1;
                actor->shake.z = 0.0f;
                actor->shake.y = 0.0f;
                actor->shake.x = 0.0f;
            }
            break;
        }
        case 2:
        case 3:
            if (actor->push > 0.0f) {
                if (actor->flags & 2) {
                    actor->push -= 0.25f;
                } else {
                    actor->push -= 3.0f;
                }
                BtlUnitMoveDir(actor, actor->angle + 0x8000, 3, actor->push);
            }
            if (BtlMotionEventFind(actor, 2, 0)) {
                actor->speed = 0;
                if (actor->status & 6) {
                    actor->step = 0;
                    actor->state++;
                } else {
                    btlUnitCryDelay[actor->index] = 0x1E;
                    BtlUnitSetState(actor, 0x40);
                }
            }
            break;
        }
        break;
    case 1:
        switch (actor->step) {
        case 0:
            actor->step = 1;
            actor->keep.v.wait = 0.0f;
        case 1:
            if (actor->push > 0.0f) {
                BtlUnitMoveDir(actor, actor->angle + 0x8000, 3, actor->push);
                actor->push -= 1.0f;
            }
            if (btlActingUnit == 0xC) {
                if (actor->keep.v.wait >= 0.0f) {
                    if (actor->keep.v.wait >= 68.0f) {
                        BtlHudComboPopupAdd(actor->index);
                        actor->keep.v.wait = -1.0f;
                    }
                    actor->keep.v.wait += 1.0f;
                }
                if (--actor->turns <= 0) {
                    actor->status &= ~6;
                }
            }
            if (!(actor->status & 6)) {
                BtlUnitSetState(actor, 0x40);
            }
            break;
        }
        break;
    }
}

void BtlChrStateKo(Actor *actor) {
    MemberData *data = actor->data;
    Effect *effect;
    Actor *unit;
    s32 i;
    s32 j;
    s32 n;
    f32 x;
    u8 status[16];

    switch (actor->state) {
    case 0:
        switch (actor->step) {
        case 0:
            BtlSchedActStart(actor);
            if (btlActingUnit == actor->index) {
                if (btlPartyLeft <= 0) {
                    SoundSetVolume(0x7E, 0, 0xE6);
                } else {
                    SoundSetVolume(0x7E, 0xE0, 0xE6);
                }
                btlSlowSkip = 3;
                btlSlowTimer = 0;
                CameraStart(2, 0x40, actor, 0);
                for (i = 0, unit = btlUnits; i < 4; i++, unit++) {
                    if (unit->health <= 0 && unit->life >= 2) {
                        unit->flags |= 8;
                    }
                }
                btlPendingFocusUnit = -1;
            }
            SePlay(btlCharacterCries[data->character - 1] + 0xA, &actor->position);
            actor->time = 0;
            actor->step++;
        case 1:
            x = njSin(actor->angle) * 5.0f;
            ShakeOffset(actor, x, 0.0f, njCos(actor->angle) * 5.0f);
            if (actor->time >= 7) {
                actor->step++;
                actor->time = 0;
                actor->shake.x = actor->shake.y = actor->shake.z = 0.0f;
                for (n = actor->index; n < 4; n++) {
                    if (btlUnits[n].life == 2 && btlUnits[n].state == 0) {
                        btlActingUnit = n;
                    }
                }
            }
            break;
        case 2:
            if (actor->push > 0.0f) {
                if (actor->flags & 2) {
                    actor->push -= 0.25f;
                } else {
                    actor->push -= 3.0f;
                }
                BtlUnitMoveDir(actor, actor->angle + 0x8000, 3, actor->push);
            }
            for (i = 0; i < 4; i++) {
                if (btlUnits[i].life == 2 && btlUnits[i].state == 0 && btlUnits[i].speed > 0.0f) {
                    break;
                }
            }
            if (i < 4) {
                break;
            }
            if (btlActingUnit == actor->index) {
                btlSlowSkip = 0;
                btlSlowTimer = 0;
            }
            actor->time = 0;
            effect = (Effect *)((u8 *)gItems + gItems[actor->item].effect);
            if (effect->type == 0x78) {
                MemberData *own = actor->data;

                actor->item = 0;
                ActorCalcPartySheet(actor, &actor->name, own->sheetKind);
                FxHitSpawn(2, actor->index, UnitPartPosition(actor->index, 1), 0);
                actor->step = 0;
                actor->state++;
                return;
            }
            actor->step++;
            break;
        case 3:
            if (actor->time >= 0x11) {
                for (j = 0; j < 4; j++) {
                    if (btlUnits[j].life == 2 && btlUnits[j].state == 1) {
                        break;
                    }
                }
                if (btlPartyLeft <= 0 && j >= 4) {
                    actor->step = 0;
                    actor->state = 3;
                } else {
                    if (btlActingUnit == actor->index) {
                        SoundSetVolume(0x7E, 0xFF, 0xE6);
                        BtlSchedActFinish(actor->index);
                        CameraStart(1, 0x80, 0, 0);
                    }
                    actor->state = 2;
                    actor->step = 1;
                }
            }
            break;
        }
        if (BtlMotionEventFind(actor, 2, 0)) {
            actor->speed = 0.0f;
        }
        break;
    case 1:
        if (actor->step == 0 && actor->time >= 0x11) {
            if (btlActingUnit == actor->index) {
                SoundSetVolume(0x7E, 0xFF, 0xE6);
                BtlSchedActFinish(actor->index);
                CameraStart(1, 0x80, 0, 0);
            }
            UnitStatusApply(actor, 0x10080);
        }
        break;
    case 2:
        if (actor->step == 0) {
            SET_MOTION(actor, data->motions[9], data->events[9], 0.0f);
            actor->last = actor->end;
            actor->nextEvents = NULL;
            BtlMotionSetTime(actor, BtlMotionKeyTime(actor, 2, 0));
            actor->speed = 0.0f;
            BtlUnitPartDispSet(actor, D_0016B920[data->character - 1][0], 0);
            BtlUnitPartDispSet(actor, D_0016B920[data->character - 1][1], 1);
            actor->step++;
        }
        break;
    case 3:
        if (*btlCameraShotActor == actor->index) {
            switch (actor->step) {
            case 0:
                MusicPlayStream(0x298);
                CameraStart(0, 0, actor, BtlCamProcGameOver);
                VoicePlayStream(data->character + 0x690);
                IpPanelSetMode(4, 0x12, 1);
                IpGaugeSetShown(0);
                actor->time = 0;
                actor->step++;
            case 1:
                (*(s32(**)(s32, u8 *))sdGetStatusSlot)(0x7D, status);
                if ((u8)(status[0] - 1) < 2) {
                    actor->step++;
                }
                break;
            case 2:
                actor->time = 0;
                actor->step++;
            case 3:
                if (actor->time == 0x3C) {
                    VoicePlayStored();
                }
                if (actor->time >= 0x5B && ((btlPadPressed & 6) || actor->time >= 0x3E9)) {
                    actor->step++;
                }
                break;
            case 4:
                SoundSetVolume(0x7E, 0, 0xF0);
                BtlFadeStart(1, 0, 0xFF000000, 0xB4);
                actor->time = 0;
                actor->step++;
            case 5:
                if (actor->time == 0x96) {
                    SoundSetVolume(0x7D, 0, 0xC8);
                }
                if (actor->time >= 0xBF) {
                    sdStop(0x7E);
                    (*(s32(**)(s32))sdStopSlot)(0x7D);
                    if (btlStartMode == 1) {
                        btlHandoff->unk1E0 = 1;
                    }
                    btlAbortStatus = 1;
                }
                break;
            }
        }
        break;
    }
}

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
            actor->angle = FACE(actor, actor->unk5C);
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
            actor->angle = FACE(actor, actor->unk5C);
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
                    actor->target = actor->unk5C;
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
                actor->angle = FACE(actor, actor->unk5C);
                reach = SQRT((TARGET.position.x - actor->position.x) * (TARGET.position.x - actor->position.x) +
                             (TARGET.position.z - actor->position.z) * (TARGET.position.z - actor->position.z));
                reach += btlChrParams[data->character - 1].comboReach + actor->radius + TARGET.radius;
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
            actor->angle = FACE(actor, actor->unk5C);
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
            actor->angle = FACE(actor, actor->unk5C);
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
            actor->angle = FACE(actor, actor->unk5C);
            if (BtlMotionEventFind(actor, 1, 0) || BtlMotionEventFind(actor, 3, 0)) {
                old = actor->life;
                actor->life = 0x86;
                actor->target = actor->unk5C;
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

static inline void SetMotion(Actor *actor, Anim *anim, s32 flags, f32 start) {
    u32 frames = anim->length;

    if (start < 0.0f) {
        start = 0.0f;
    }
    actor->nextEvents = flags;
    actor->events = flags;
    actor->last = start;
    actor->frame = start;
    ((Anim *)actor->motion) = anim;
    actor->end = (f32)frames - 1.0f;
}

void BtlChrStateHitGuard(Actor *actor) {
    Record *record = ((Record *)actor->data);
    if (actor->state == 0) {
        switch (actor->step) {
            case 0:
                if (btlUnitPendingReflect[actor->index] > 0) {
                if (((btlUnitCounterChance[actor->index] > 0.0f) && (btlUnitCounterChance[actor->index] >= (((s32 (*)(void)) (*((s32 *) 0x101970)))() * 0.000030517578f))) && (btlActingUnit == 0xC)) {
                    s32 mark = btlUnitPendingReflect[actor->index];
                    BtlUnitChangeHp(&btlUnits[mark >> 16], (s32) ((mark & 0xFFFF) * 0.1f), 1);
                }
                btlUnitPendingReflect[actor->index] = 0;
            }
                SetMotion(actor, record->anim, record->loop, 0.0f);
                actor->step++;
                actor->nextEvents = 0;
                actor->position.y = 0;
                actor->time = 0;
                actor->last = actor->end;
            case 1:
                if (actor->time >= 10) {
                actor->shake.x = actor->shake.y = actor->shake.z = 0.0f;
                actor->step++;
            } else {
                ShakeOffset(actor, (5.0f - (actor->time * 0.5f)) * ((f32 (*)(s32)) (*((s32 *) 0x100A44)))(actor->angle), 0.0f, (5.0f - (actor->time * 0.5f)) * ((f32 (*)(s32)) (*((s32 *) 0x100598)))(actor->angle));
            }
                break;
            case 2:
                if (actor->frame == actor->last) {
                BtlUnitStateResume(actor);
            }
                break;
        }
    }
}

void BtlChrStateDefend(Actor *actor) {
    MemberData *data = ((MemberData *)actor->data);

    switch (actor->state) {
    case 0:
        actor->unkC0 = 1;
        actor->charge = btlChrParams[data->character - 1].defendRecovery * 0.0001f;
        actor->rate = actor->agility / btlAverageSpeed / (btlPartyLeft * 60.0f + 240.0f);
        if (actor->target < 4 || btlUnits[actor->target].life < 0x40) {
            actor->target = AiPickTarget(actor, 0, 0x1004);
        }
        actor->step = 0;
        actor->state++;
    case 1:
        switch (actor->step) {
        case 0:
            actor->flags |= 4;
            if (actor->motion == data->motions[7]) {
                SET_MOTION(actor, data->motions[6], data->events[6], 0.0f);
                BtlMotionSetTime(actor, BtlMotionKeyTime(actor, 0x401, 0) - 0.5f);
            } else {
                SET_MOTION(actor, data->motions[6], data->events[6], 0.0f);
                actor->nextEvents = 0;
                actor->last = actor->end;
            }
            actor->step++;
        case 1:
            BtlUnitTurnToTarget(actor);
            if (actor->charge <= 0.0f || btlPhase != 0x80) {
                actor->step = 0;
                actor->state++;
            }
            break;
        }
        break;
    case 2:
        switch (actor->step) {
        case 0:
            actor->flags |= 4;
            SET_MOTION(actor, data->motions[6], data->events[6], 0.0f);
            BtlMotionSetTime(actor, BtlMotionKeyTime(actor, 0x401, 0));
            actor->last = actor->end = (f32)actor->motion->frames - 1.0f;
            actor->events = actor->nextEvents = 0;
            actor->step++;
        case 1:
            if (actor->frame == actor->last) {
                actor->flags &= 0xFFFFFFFB;
                BtlUnitSetState(actor, 0x80);
            }
            break;
        }
        break;
    }
}
