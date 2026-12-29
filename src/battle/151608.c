#include "common.h"
#include "btl_actor.h"
#include "slots.h"

typedef struct {
    u8 unk0[0x1A];
    u8 type;
} Effect;

typedef struct {
    u8 unk0[0x44];
    s32 effect;
    u8 unk48[8];
} Item;

typedef struct {
    u8 unk0[0x1E0];
    s32 unk1E0;
} Global;

extern Actor btlUnits[];
extern Item *gItems;
extern s32 btlActingUnit;
extern s32 btlPendingFocusUnit;
extern s32 btlPartyLeft;
extern s32 btlSlowTimer;
extern s32 btlSlowSkip;
extern s32 btlAbortStatus;
extern s32 btlStartMode;
extern Global *btlHandoff;
extern s32 btlPadPressed;
extern s32 *btlCameraShotActor;
extern s32 btlCharacterCries[];
extern s32 D_0016B920[][2];
extern void BtlSchedActStart(Actor *);
extern void BtlSchedActFinish(s32);
extern void UnitStatusApply(Actor *, s32);
extern void FxHitSpawn(s32, s32, f32 *, s32);
extern void BtlUnitMoveDir(Actor *, s32, s32, f32);
extern void ActorCalcPartySheet(Actor *, s32 *, s32);
extern f32 BtlMotionKeyTime(Actor *, s32, s32);
extern void BtlMotionSetTime(Actor *, f32);
extern void BtlUnitPartDispSet(Actor *, s32, s32);
extern void IpGaugeSetShown(s32);
extern void BtlFadeStart(s32, s32, s32, s32);
extern void BtlCamProcGameOver(void);
extern s32 BtlMotionEventFind(Actor *, s32, s32);
extern void ShakeOffset(Actor *, f32, f32, f32);
extern f32 *UnitPartPosition(s32, s32);
extern void SoundSetVolume(s32, s32, s32);
extern void CameraStart(s32, s32, Actor *, void (*)(void));
extern s32 SePlay(s32, ActorVec *);
extern void MusicPlayStream(s32);
extern void VoicePlayStream(s32);
extern void VoicePlayStored(void);
extern void IpPanelSetMode(s32, s32, s32);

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
                    if (unit->sheet.hp <= 0 && unit->life >= 2) {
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
            effect = (Effect *)((u8 *)gItems + gItems[actor->sheet.equip[4]].effect);
            if (effect->type == 0x78) {
                MemberData *own = actor->data;

                actor->sheet.equip[4] = 0;
                ActorCalcPartySheet(actor, &actor->sheet.name, own->record);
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
