/* Parked: score 205 (permuter). The motion is loaded before the events on the disc. */
#include "common.h"

typedef struct  {
    s32 unk0;
    u32 frames;
} Motion;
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
    u8 unk48[4];
    s32 timer;
    s32 delay;
    s32 step;
    u8 unk58[0x10];
    f32 push;
    u8 unk6C[0x14];
    f32 x;
    f32 y;
    f32 z;
    u8 unk8C[0xC];
    f32 shakeX;
    f32 shakeY;
    f32 shakeZ;
    u8 unkA4[4];
    s32 angle;
    u8 unkAC[0x74];
    struct ActorData *data;
} Actor;
struct ActorData {
    u8 unk0[0x28];
    Motion *motion;
    u8 unk2C[0x10];
    s32 unk3C;
    u8 unk40[0x10];
    s32 unk50;
};
extern s32 D_001660B8[];
extern void ShakeOffset(Actor *actor, f32 x, f32 y, f32 z);
extern void func_0011A2C8(void *object, s32 command);

void func_001577C8(Actor *actor) {
    Motion *new_var2;
    u32 new_var3;
    f32 new_var;
    struct ActorData *data = actor->data;
    if (actor->delay == 0) {
        switch (actor->step) {
            case 0: {
                s32 events = data->unk50;
                Motion *motion = new_var2 = data->motion;
                actor->motion = motion;
                actor->unk34 = events;
                D_001660B8[actor->index] = 0;
                actor->timer = 1;
                new_var = (actor->last = 0.0f);
                new_var3 = motion->frames;
                actor->unk2C = data->unk3C;
                actor->unk30 = events;
                actor->frame = new_var;
                actor->last = (actor->end = new_var3 - 1.0f);
                actor->unk30 = (actor->unk34 = 0);
                actor->step++;
            }
            case 1: {
                f32 x = (*((f32 (**)(s32)) 0x100A44))(actor->angle) * 5.0f;
                ShakeOffset(actor, x, 0.0f, (*((f32 (**)(s32)) 0x100598))(actor->angle) * 5.0f);
                if (8 <= actor->timer) {
                    actor->timer = -1;
                    actor->shakeX = (actor->shakeY = (actor->shakeZ = 0.0f));
                    actor->step++;
                }
                break;
            }
            case 2:
                if ((actor->frame == actor->last) || (actor->timer >= 0x32)) {
                actor->speed = 0;
                actor->frame = actor->last;
                func_0011A2C8(actor, 0x40);
            }
                break;
        }
    }
}
