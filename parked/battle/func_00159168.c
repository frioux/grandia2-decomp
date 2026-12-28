/* Parked: score 2570. Casting step; the block that resets the motion stores in another order and two registers swap. */
#include "common.h"

typedef struct  {
    f32 x;
    f32 y;
    f32 z;
} Vec;
typedef struct  {
    s32 unk0;
    u32 frames;
} Motion;
typedef struct  {
    Motion *motion;
    s32 unk4;
    s32 unk8;
    s32 pending;
} Work;
typedef struct  {
    s32 record;
    u8 unk4[0x24];
    Motion *motion;
    u8 unk2C[0x10];
    s32 unk3C;
    u8 unk40[0x10];
    s32 unk50;
    u8 unk54[0xB0];
    struct  {
        u8 unk0[0x3C];
        s16 time;
    } skills[1];
} ActorData;
typedef struct  {
    s32 index;
    u8 unk4[0x24];
    Motion *motion;
    s32 unk2C;
    s32 unk30;
    s32 unk34;
    f32 frame;
    f32 speed;
    f32 last;
    f32 end;
    u8 unk48[8];
    u32 state;
    s32 step;
    s32 target;
    u8 unk5C[0x18];
    s32 skill;
    s32 move;
    u8 unk7C[4];
    Vec position;
    Vec goal;
    u8 unk98[0x10];
    s32 angle;
    u8 unkAC[0x14];
    s32 unkC0;
    u8 unkC4[4];
    f32 charge;
    u8 unkCC[0x4C];
    Work *work;
    u8 unk11C[4];
    ActorData *data;
    u8 unk124[0x130];
} Actor;
extern Actor D_00161B18[];
extern double D_0016BFC8;
extern volatile double D_0016BFD0;
extern s32 func_00158A78(Actor *);
extern void *func_0010F410(s32);
extern void func_0010C1B0(Actor *);
extern void func_00159540(Actor *);
extern f32 func_0010C130(Actor *, s32, s32);
extern void EffectLoad(s32, Actor *, f32);
extern s32 KeyListFind(Actor *, s32, s32 *);
extern void func_0015E058(void);
extern void BattleFree(void *);
extern void func_0011A2C8(Actor *, s32);
extern void func_0011A400(s32);
extern void SoundSetVolume(s32, s32, s32);

void func_00159168(Actor *actor) {
    Work *work = actor->work;
    ActorData *data = actor->data;
    Actor *target = D_00161B18;
    target += actor->target;
    switch (actor->state) {
        case 0:
            switch (actor->step) {
            case 0:
                if (func_00158A78(actor) == 0) {
                break;
            }
                work = func_0010F410(0x10);
                work->pending = 1;
                actor->work = work;
                actor->step++;
            case 1:
                func_0010C1B0(actor);
                func_00159540(actor);
                if (work->pending == 0) {
                actor->step = 0;
                actor->state++;
            }
                break;
        }
            break;
        case 1:
            if (actor->step == 0) {
            s32 old = actor->unk30;
            f32 frame;
            actor->unk30 = work->unk8;
            frame = func_0010C130(actor, 3, 0);
            actor->unk30 = old;
            EffectLoad(actor->move, actor, frame);
            if (actor->target != actor->index) {
                actor->angle = (s32) ((((f32 (*)(f32, f32)) (*((s32 *) 0x10190C)))(target->position.x - actor->position.x, target->position.z - actor->position.z) * 65536.0) / D_0016BFC8);
            }
            actor->step++;
        }
        case 2:
            switch (actor->step) {
            case 0:
                actor->unk30 = work->unk8;
                actor->motion = work->motion;
                actor->frame = 0.0f;
                actor->unk2C = work->unk4;
                actor->unk34 = work->unk8;
                actor->last = 0.0f;
                actor->end = ((f32) actor->motion->frames) - 1.0f;
                actor->unk34 = 0;
                actor->last = actor->end;
                if (actor->target != actor->index) {
                actor->angle = (s32) ((((f32 (*)(f32, f32)) (*((s32 *) 0x10190C)))(target->position.x - actor->position.x, target->position.z - actor->position.z) * 65536.0) / D_0016BFD0);
            }
                actor->step++;
            case 1:
                if (KeyListFind(actor, 3, 0) != 0) {
                func_0015E058();
            }
                do {
            }
            while (0);
                break;
        }
            break;
        case 3:
            break;
        case 4:
            BattleFree(work->motion);
            if (work->unk4 != 0) {
            BattleFree((void *) work->unk4);
        }
            BattleFree((void *) work->unk8);
            BattleFree(actor->work);
            actor->unk30 = data->unk50;
            actor->motion = data->motion;
            actor->unk2C = data->unk3C;
            actor->frame = 0.0f;
            actor->unk34 = data->unk50;
            actor->last = 0.0f;
            actor->end = ((f32) actor->motion->frames) - 1.0f;
            actor->unkC0 = 1;
            actor->charge = data->skills[actor->skill].time * 0.0001f;
            actor->goal = actor->position;
            func_0011A2C8(actor, 0x80);
            func_0011A400(actor->index);
            do {
            SoundSetVolume(0x7E, 0xFF, 0xF5);
        }
        while (0);
            break;
    }
}
