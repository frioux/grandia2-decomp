/* Parked: score 600. A boss attack's state machine; registers of the loop counters and a few stores differ. */
#include "common.h"

typedef struct {
    u32 unk0;
    u32 frames;
} Motion;

typedef struct {
    s32 kind;
    u8 unk4[0xC];
    s32 unk10;
    u8 unk14[0x48];
    Motion *motion;
    u8 unk60[0x34];
    s32 motionFlags;
} Data;

typedef struct {
    s32 index;
    u8 unk4[0x24];
    Motion *motion;
    u8 unk2C[4];
    s32 unk30;
    s32 unk34;
    f32 frame;
    s32 unk3C;
    f32 last;
    f32 end;
    u8 unk48[4];
    s32 time;
    s32 state;
    s32 step;
    u8 unk58[8];
    s32 flags;
    u8 unk64[4];
    f32 timer;
    u8 unk6C[0x14];
    f32 position[4];
    u8 unk90[8];
    f32 unk98;
    f32 unk9C;
    f32 unkA0;
    u8 unkA4[4];
    s32 angle;
    u8 unkAC[0x74];
    Data *data;
    u8 sheet[0x4C];
    s32 item;
} Actor;

typedef struct {
    u8 unk0[0x3C];
    f32 unk3C;
    u8 unk40[8];
    s32 unk48;
    u8 unk4C[4];
    s32 state;
    u8 unk54[0xC];
    s32 flags;
    u8 unk64[0xD0];
    s32 hp;
    u8 unk138[0x11C];
} Unit;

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

extern Unit D_00161B18[];
extern Item *gItems;
extern s32 D_00165648;
extern s32 D_00165C48;
extern s32 D_00164AC8;
extern s32 D_0016188C;
extern s32 D_00161888;
extern s32 D_00161884;
extern s32 D_00161800;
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
extern void func_0014A520(Actor *, u8 *, s32);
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
extern s32 SePlay(s32, f32 *);
extern void MusicPlayStream(s32);
extern void VoicePlayStream(s32);
extern void VoicePlayStored(void);
extern void PanelSetValue(s32, s32, s32);

#define SIN (*(f32 (**)(s32))0x100A44)
#define COS (*(f32 (**)(s32))0x100598)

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

void func_00151608(Actor *actor) {
    Data *data = actor->data;
    Unit *unit;
    Effect *effect;
    s32 i;
    s32 i_n1;
    s32 j;
    f32 x;
    u8 status[16];

    switch (actor->state) {
        case 0:
            switch (actor->step) {
                case 0:
                    func_0011A370(actor);
                    if (D_00165648 == actor->index) {
                        if (D_00164AC8 <= 0) {
                            SoundSetVolume(0x7E, 0, 0xE6);
                        } else {
                            SoundSetVolume(0x7E, 0xE0, 0xE6);
                        }
                        D_00161888 = 3;
                        D_0016188C = 0;
                        CameraStart(2, 0x40, actor, 0);
                        for (unit = D_00161B18, j = 3; j >= 0; j--, unit++) {
                            if (unit->hp <= 0 && unit->unk48 >= 2) {
                                unit->flags |= 8;
                            }
                        }
                        D_00165C48 = -1;
                    }
                    SePlay(D_0016B958[data->kind - 1] + 0xA, actor->position);
                    actor->time = 0;
                    actor->step++;
                case 1:
                    x = SIN(actor->angle) * 5.0f;
                    ShakeOffset(actor, x, 0.0f, COS(actor->angle) * 5.0f);
                    if (actor->time >= 7) {
                        actor->step++;
                        actor->time = 0;
                        actor->unk98 = actor->unk9C = actor->unkA0 = 0.0f;
                        for (i_n1 = actor->index; i_n1 < 4; i_n1++) {
                            if (D_00161B18[i_n1].unk48 == 2 && D_00161B18[i_n1].state == 0) {
                                D_00165648 = i_n1;
                            }
                        }
                    }
                    break;
                case 2:
                    if (actor->timer > 0.0f) {
                        if (actor->flags & 2) {
                            actor->timer -= 0.25f;
                        } else {
                            actor->timer -= 3.0f;
                        }
                        func_0012A5B0(actor, actor->angle + 0x8000, 3, actor->timer);
                    }
                    for (i = 0; i < 4; i++) {
                        if (D_00161B18[i].unk48 == 2 && D_00161B18[i].state == 0 && D_00161B18[i].unk3C > 0.0f) {
                            break;
                        }
                    }
                    if (i < 4) {
                        break;
                    }
                    if (D_00165648 == actor->index) {
                        D_00161888 = 0;
                        D_0016188C = 0;
                    }
                    actor->time = 0;
                    effect = (Effect *)((u8 *)gItems + gItems[actor->item].effect);
                    if (effect->type == 0x78) {
                        actor->item = 0;
                        func_0014A520(actor, actor->sheet, actor->data->unk10);
                        func_0011F6F0(2, actor->index, UnitPartPosition(actor->index, 1), 0);
                        actor->step = 0;
                        actor->state++;
                        return;
                    }
                    actor->step++;
                    break;
                case 3:
                    if (actor->time >= 0x11) {
                        for (i = 0; i < 4; i++) {
                            if (D_00161B18[i].unk48 == 2 && D_00161B18[i].state == 1) {
                                break;
                            }
                        }
                        if (D_00164AC8 <= 0 && i >= 4) {
                            actor->step = 0;
                            actor->state = 3;
                        } else {
                            if (D_00165648 == actor->index) {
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
                actor->unk3C = 0;
            }
            break;
        case 1:
            if (actor->step == 0 && actor->time >= 0x11) {
                if (D_00165648 == actor->index) {
                    SoundSetVolume(0x7E, 0xFF, 0xE6);
                    func_0011A400(actor->index);
                    CameraStart(1, 0x80, 0, 0);
                }
                func_0011C588(actor, 0x10080);
            }
            break;
        case 2:
            if (actor->step == 0) {
                {
                    Motion *m = data->motion;
                    s32 flags = data->motionFlags;

                    SetMotion(actor, m, flags, 0.0f);
                }
                actor->unk34 = 0;
                actor->last = actor->end;
                func_0010C908(actor, func_0010C130(actor, 2, 0));
                actor->unk3C = 0;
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
                        (*(s32 (**)(s32, u8 *))0x10222C)(0x7D, status);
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
                            (*(void (**)(s32))0x102240)(0x7E);
                            (*(s32 (**)(s32))0x102240)(0x7D);
                            if (D_00161800 == 1) {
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
