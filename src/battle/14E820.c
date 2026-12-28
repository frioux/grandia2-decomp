#include "common.h"

void func_0014E820(void) {
}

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
    s32 character;
    u8 unk4[0x34];
    Motion *motion;
    Motion *approach;
    u8 unk40[0x30];
    s32 motionFlags;
    s32 approachFlags;
} ActorData;

typedef struct {
    s32 index;
    u8 unk4[0x24];
    Motion *motion;
    u8 unk2C[4];
    s32 unk30;
    s32 unk34;
    f32 frame;
    f32 unk3C;
    f32 last;
    f32 end;
    s32 kind;
    s32 unk4C;
    s32 state;
    s32 step;
    s32 target;
    u8 unk5C[4];
    u32 flags;
    u8 unk64[8];
    s32 timer;
    u8 unk70[0x10];
    Vec3 position;
    Vec3 goal;
    u8 unk98[0x10];
    s32 angle;
    u8 unkAC[0x14];
    s32 charge;
    u8 unkC4[4];
    f32 pace;
    f32 speed;
    f32 unkD0;
    u8 unkD4[4];
    s32 unkD8;
    u8 unkDC[0x44];
    ActorData *data;
    u8 unk124[0x1C];
    s32 unk140;
    s32 unk144;
    u8 unk148[0x10];
    s32 quickness;
    s32 range;
    u8 unk160[0xA0];
    s32 delay;
    u8 unk204[0x48];
    f32 pacing;
    u8 unk250[4];
} Actor;

typedef struct {
    f32 wait;
    f32 chance;
    s32 cooldown;
} Surprise;

extern Actor D_00161B18[];
extern s32 D_00164ACC;
extern s32 D_00164AC8;
extern s32 D_001656DC;
extern s32 D_00165648;
extern Surprise D_001656D0;
extern f32 D_0016564C;

extern void func_0011A2C8(Actor *actor, s32 command);
extern void func_0011A370(Actor *actor);
extern s32 func_00159610(Actor *actor, s32 kind, s32 flags);
extern s32 func_0012A0C8(Actor *actor, Vec3 *goal, s32 flags, f32 step, f32 near);
extern void func_0012A5B0(Actor *actor, s32 model, s32 flags, f32 timer);
extern void func_0010C1B0(Actor *actor);
extern void func_0015A8C0(Actor *actor);

#define Random (*(s32 (**)(void))0x101970)
#define Sqrt (*(f32 (**)(f32))0x100A4C)
#define Atan2 (*(f32 (**)(f32, f32))0x10190C)

static inline void SetMotion(Actor *actor, Motion *motion, s32 flags, f32 start) {
    u32 frames = motion->frames;

    if (start < 0.0f) {
        start = 0.0f;
    }
    actor->unk34 = flags;
    actor->last = start;
    actor->frame = start;
    actor->unk30 = flags;
    actor->motion = motion;
    actor->end = (f32)frames - 1.0f;
}

/* Closes on the target, then readies the blow. */
void func_0014E828(Actor *actor) {
    Actor *target = &D_00161B18[actor->target];
    ActorData *data = actor->data;
    f32 dx;
    f32 dz;

    if (D_00164ACC <= 0) {
        actor->goal = actor->position;
        func_0011A2C8(actor, 0x83);
        return;
    }
    if (D_001656DC == 0 && data->character == 3 && D_001656D0.chance > 0.0f) {
        if (D_001656D0.cooldown <= 0 && Random() * (1.0f / 32768.0f) <= D_001656D0.chance) {
            func_0011A370(actor);
            actor->unkD8 = 0;
            D_001656D0.cooldown = 0x4B0;
            actor->pace = 0.0f;
            actor->unkD0 = 0.0f;
            actor->unk144 = actor->unk140;
            func_0011A2C8(actor, 0xA6);
            return;
        }
        D_001656D0.chance = 0.0f;
    }
    switch (actor->state) {
    case 0:
        switch (actor->step) {
        case 0:
            actor->speed = ((f32)actor->quickness / D_0016564C) / ((f32)D_00164AC8 * 60.0f + 240.0f);
            if (actor->target < 4 || target->kind < 0x40) {
                actor->target = func_00159610(actor, 0, 0x1004);
                target = &D_00161B18[actor->target];
            }
            dx = actor->position.x - actor->goal.x;
            dz = actor->position.z - actor->goal.z;
            if (Sqrt(dx * dx + dz * dz) < 10.0f) {
                actor->step = 0;
                actor->state++;
                return;
            }
            {
                Motion *m = data->approach;
                s32 flags = data->approachFlags;

                SetMotion(actor, m, flags, 0.0f);
            }
            actor->step++;
        case 1:
            actor->timer--;
            if (!(actor->pace <= 0.0f) && actor->timer > 0) {
                if (!func_0012A0C8(actor, &actor->goal, 3, actor->range * 9.6f * (D_00165648 == 0xC ? actor->pacing : 0.01f), 10.0f)) {
                    return;
                }
            }
            if (actor->target != actor->index) {
                actor->angle = (s32)(Atan2(target->position.x - actor->position.x, target->position.z - actor->position.z) * 65536.0 / 6.283184);
            }
            actor->step = 0;
            actor->state++;
            break;
        }
    case 1:
        switch (actor->step) {
        case 0:
            {
                Motion *m = data->motion;
                s32 flags = data->motionFlags;

                SetMotion(actor, m, flags, 0.0f);
            }
            actor->speed = ((f32)actor->quickness / D_0016564C) / ((f32)D_00164AC8 * 60.0f + 240.0f);
            actor->step++;
            actor->unk4C = 0;
        case 1:
            if (actor->unk4C < 0x20) {
                func_0012A5B0(actor, 0, 3, 0.0f);
            }
            func_0010C1B0(actor);
            if (actor->pace <= 0.0f) {
                actor->goal = actor->position;
                actor->pace = 1.0f;
                actor->timer = actor->delay;
                actor->charge = 2;
                actor->speed = 0.0f;
                actor->flags &= ~0x10;
                func_0015A8C0(actor);
                if (data->character == 3) {
                    switch (actor->kind) {
                    case 0x84:
                        D_001656D0.wait += Random() * (1.0f / 32768.0f) * 3.0f + 2.0f;
                        break;
                    case 0x85:
                    case 0x86:
                        D_001656D0.wait += Random() * (1.0f / 32768.0f) * 2.0f + 1.0f;
                        break;
                    }
                }
            }
            break;
        }
        break;
    }
}
