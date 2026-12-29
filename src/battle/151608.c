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
extern s32 D_00165C48;
extern s32 D_00164AC8;
extern s32 D_0016188C;
extern s32 D_00161888;
extern s32 D_00161884;
extern s32 btlStartMode;
extern Global *D_00161804;
extern s32 D_00161818;
extern s32 *D_001656F4;
extern s32 D_0016B958[];
extern s32 D_0016B920[][2];
extern void func_0011A370(Actor *);
extern void func_0011A400(s32);
extern void func_0011C588(Actor *, s32);
extern void func_0011F6F0(s32, s32, f32 *, s32);
extern void func_0012A5B0(Actor *, s32, s32, f32);
extern void func_0014A520(Actor *, s32 *, s32);
extern f32 func_0010C130(Actor *, s32, s32);
extern void func_0010C908(Actor *, f32);
extern void func_0011BA80(Actor *, s32, s32);
extern void func_001332E0(s32);
extern void func_00117848(s32, s32, s32, s32);
extern void func_00151E40(void);
extern s32 KeyListFind(Actor *, s32, s32);
extern void ShakeOffset(Actor *, f32, f32, f32);
extern f32 *UnitPartPosition(s32, s32);
extern void SoundSetVolume(s32, s32, s32);
extern void CameraStart(s32, s32, Actor *, void (*)(void));
extern s32 SePlay(s32, ActorVec *);
extern void MusicPlayStream(s32);
extern void VoicePlayStream(s32);
extern void VoicePlayStored(void);
extern void PanelSetValue(s32, s32, s32);

void func_00151608(Actor *actor) {
    EnemyData *data = actor->data;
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
            func_0011A370(actor);
            if (btlActingUnit == actor->index) {
                if (D_00164AC8 <= 0) {
                    SoundSetVolume(0x7E, 0, 0xE6);
                } else {
                    SoundSetVolume(0x7E, 0xE0, 0xE6);
                }
                D_00161888 = 3;
                D_0016188C = 0;
                CameraStart(2, 0x40, actor, 0);
                for (i = 0, unit = btlUnits; i < 4; i++, unit++) {
                    if (unit->health <= 0 && unit->life >= 2) {
                        unit->flags |= 8;
                    }
                }
                D_00165C48 = -1;
            }
            SePlay(D_0016B958[data->kind - 1] + 0xA, &actor->position);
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
                func_0012A5B0(actor, actor->angle + 0x8000, 3, actor->push);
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
                D_00161888 = 0;
                D_0016188C = 0;
            }
            actor->time = 0;
            effect = (Effect *)((u8 *)gItems + gItems[actor->item].effect);
            if (effect->type == 0x78) {
                EnemyData *own = actor->data;

                actor->item = 0;
                func_0014A520(actor, &actor->name, own->level);
                func_0011F6F0(2, actor->index, UnitPartPosition(actor->index, 1), 0);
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
                if (D_00164AC8 <= 0 && j >= 4) {
                    actor->step = 0;
                    actor->state = 3;
                } else {
                    if (btlActingUnit == actor->index) {
                        SoundSetVolume(0x7E, 0xFF, 0xE6);
                        func_0011A400(actor->index);
                        CameraStart(1, 0x80, 0, 0);
                    }
                    actor->state = 2;
                    actor->step = 1;
                }
            }
            break;
        }
        if (KeyListFind(actor, 2, 0)) {
            actor->speed = 0.0f;
        }
        break;
    case 1:
        if (actor->step == 0 && actor->time >= 0x11) {
            if (btlActingUnit == actor->index) {
                SoundSetVolume(0x7E, 0xFF, 0xE6);
                func_0011A400(actor->index);
                CameraStart(1, 0x80, 0, 0);
            }
            func_0011C588(actor, 0x10080);
        }
        break;
    case 2:
        if (actor->step == 0) {
            SET_MOTION(actor, data->motions[9], data->events[9], 0.0f);
            actor->last = actor->end;
            actor->nextEvents = NULL;
            func_0010C908(actor, func_0010C130(actor, 2, 0));
            actor->speed = 0.0f;
            func_0011BA80(actor, D_0016B920[data->kind - 1][0], 0);
            func_0011BA80(actor, D_0016B920[data->kind - 1][1], 1);
            actor->step++;
        }
        break;
    case 3:
        if (*D_001656F4 == actor->index) {
            switch (actor->step) {
            case 0:
                MusicPlayStream(0x298);
                CameraStart(0, 0, actor, func_00151E40);
                VoicePlayStream(data->kind + 0x690);
                PanelSetValue(4, 0x12, 1);
                func_001332E0(0);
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
                if (actor->time >= 0x5B && ((D_00161818 & 6) || actor->time >= 0x3E9)) {
                    actor->step++;
                }
                break;
            case 4:
                SoundSetVolume(0x7E, 0, 0xF0);
                func_00117848(1, 0, 0xFF000000, 0xB4);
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
                        D_00161804->unk1E0 = 1;
                    }
                    D_00161884 = 1;
                }
                break;
            }
        }
        break;
    }
}
