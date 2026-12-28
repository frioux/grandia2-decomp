#include "common.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct {
    s32 unk0;
    u32 frames;
} Motion;

typedef struct {
    u8 unk0[0x5C];
    Motion *motion;
    u8 unk60[0x34];
    s32 motionFlags;
} ActorData;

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
    s32 unk4C;
    s32 state;
    s32 step;
    u8 unk58[8];
    u32 flags;
    u8 unk64[4];
    f32 timer;
    u8 unk6C[0x14];
    Vec3 position;
    u8 unk8C[0xC];
    f32 unk98;
    f32 unk9C;
    f32 unkA0;
    u8 unkA4[4];
    s32 model;
    u8 unkAC[0x5C];
    f32 wait;
    u8 unk10C[0x14];
    ActorData *data;
    u8 unk124[0x9C];
    s32 status;
    u8 unk1C4[0x54];
    s32 turns;
    u8 unk21C[0x38];
} Actor;

typedef struct {
    s32 character;
} CharacterData;

extern s32 D_0016B958[];
extern s32 D_001660B8[];
extern f32 D_00166088[];
extern s32 D_001661B0[];
extern s32 D_00165648;
extern Actor D_00161B18[];

extern void SePlay(s32 sound, Vec3 *position);
extern void func_0011E278(Actor *actor, s32 damage, s32 flags);
extern void func_0012A5B0(Actor *actor, s32 model, s32 flags, f32 timer);
extern s32 KeyListFind(Actor *actor, s32 key, s32 *value);
extern void func_0011A2C8(Actor *actor, s32 command);
extern void func_00136A68(s32 index);
extern void ShakeOffset(Actor *actor, f32 x, f32 y, f32 z);

#define Random (*(s32 (**)(void))0x101970)

static inline void SetMotion(Actor *actor, Motion *motion, s32 flags, f32 start) {
    u32 frames = motion->frames;

    if (start < 0.0f) {
        start = 0.0f;
    }
    actor->unk34 = flags;
    actor->unk30 = flags;
    actor->last = start;
    actor->frame = start;
    actor->motion = motion;
    actor->end = (f32)frames - 1.0f;
}

/* Runs a combatant's damage reaction and its recovery. */
void func_00151130(Actor *actor) {
    ActorData *data = actor->data;

    switch (actor->state) {
    case 0:
        switch (actor->step) {
        case 0:
            if (!(actor->status & 6)) {
                SePlay(D_0016B958[((CharacterData *)data)->character - 1] + 9, &actor->position);
            }
            if (D_001660B8[actor->index] > 0) {
                f32 *chance = &D_00166088[actor->index];

                if (*chance > 0.0f) {
                    if (Random() * (1.0f / 32768.0f) <= *chance && D_00165648 == 0xC) {
                        func_0011E278(&D_00161B18[D_001660B8[actor->index] >> 16], (s32)((D_001660B8[actor->index] & 0xFFFF) * 0.1f), 1);
                    }
                }
                D_001660B8[actor->index] = 0;
            }
            SetMotion(actor, data->motion, data->motionFlags, 0.0f);
            actor->unk34 = 0;
            actor->position.y = 0.0f;
            actor->step++;
            actor->last = actor->end;
            actor->unk4C = 0;
        case 1: {
            f32 x = (*(f32 (**)(s32))0x100A44)(actor->model) * 5.0f;

            ShakeOffset(actor, x, 0.0f, (*(f32 (**)(s32))0x100598)(actor->model) * 5.0f);
            if (actor->unk4C >= 7) {
                actor->step++;
                actor->unk4C = -1;
                actor->unkA0 = 0.0f;
                actor->unk9C = 0.0f;
                actor->unk98 = 0.0f;
            }
            break;
        }
        case 2:
        case 3:
            if (actor->timer > 0.0f) {
                if (actor->flags & 2) {
                    actor->timer -= 0.25f;
                } else {
                    actor->timer -= 3.0f;
                }
                func_0012A5B0(actor, actor->model + 0x8000, 3, actor->timer);
            }
            if (KeyListFind(actor, 2, 0)) {
                actor->unk3C = 0;
                if (actor->status & 6) {
                    actor->step = 0;
                    actor->state++;
                } else {
                    D_001661B0[actor->index] = 0x1E;
                    func_0011A2C8(actor, 0x40);
                }
            }
            break;
        }
        break;
    case 1:
        switch (actor->step) {
        case 0:
            actor->step = 1;
            actor->wait = 0.0f;
        case 1:
            if (actor->timer > 0.0f) {
                func_0012A5B0(actor, actor->model + 0x8000, 3, actor->timer);
                actor->timer -= 1.0f;
            }
            if (D_00165648 == 0xC) {
                if (actor->wait >= 0.0f) {
                    if (actor->wait >= 68.0f) {
                        func_00136A68(actor->index);
                        actor->wait = -1.0f;
                    }
                    actor->wait += 1.0f;
                }
                if (--actor->turns <= 0) {
                    actor->status &= ~6;
                }
            }
            if (!(actor->status & 6)) {
                func_0011A2C8(actor, 0x40);
            }
            break;
        }
        break;
    }
}
