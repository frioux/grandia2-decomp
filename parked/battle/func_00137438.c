#include "common.h"

typedef struct {
    s32 count;
    s32 total;
    s32 lost;
    s32 unkC;
    f32 width;
    s32 delay;
    s32 timer;
} Unk16FF50;

typedef struct {
    s32 index;
    u8 unk4[0x12C];
    s32 maxHp;
    s32 hp;
} Actor;

extern Unk16FF50 D_0016FF50[];

void func_00137438(s32 damage, Actor *actor) {
    Unk16FF50 *p = &D_0016FF50[actor->index];

    if (p->count <= 0) {
        s32 hp;

        p->total = 0;
        hp = actor->hp;
        p->lost = hp;
        p->unkC = 0;
        p->count = 0;
        p->width = (f32)(actor->maxHp - hp) / (f32)actor->maxHp * 76.0f + 4.0f;
        p->timer = 0;
    }
    if (damage >= 0) {
        p->count++;
        p->total += damage;
    } else {
        p->timer = 0x60;
    }
    if (p->count >= 3) {
        p->delay = 12;
    } else {
        p->delay = 0;
    }
}
