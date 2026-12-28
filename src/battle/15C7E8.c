#include "common.h"

#define SLOT(type, address) ((type)*(s32 *)(address))
#define Random() (SLOT(s32 (*)(void), 0x101970)() * 0.000030517578f)

typedef struct {
    s32 index;
    u8 pad4[0x44];
    s32 state;
    u8 pad4C[0xC];
    s32 target;
    u8 pad5C[0x1C];
    s32 move;
    u8 pad7C[0xA4];
    s32 *record;
    u8 pad124[0xE4];
    s32 stats[4];
    u8 pad218[0x254 - 0x218];
} Actor;

extern Actor D_00161B18[];
extern s32 D_00164AC8;
extern s32 func_0015BD28(Actor *);
extern s32 func_0015BC90(Actor *, s32, f32);
extern s32 func_0015C6A8(Actor *);
extern s32 func_0015B368(s32, s32);
extern s32 func_0015B810(Actor *, s32);
extern s32 func_0015B0B0(s32);
extern s32 func_0015BB80(Actor *, s32, s32);
extern s32 func_0015B970();
extern s32 func_0015BFF8(Actor *, s32);
extern s32 func_00159610(Actor *, s32, s32);
extern void func_0011A2C8(Actor *, s32);

void func_0015C7E8(Actor *actor) {
    f32 score[4];
    s32 best;
    s32 found;
    s32 i;

    if (func_0015BD28(actor) != 0) {
        return;
    }
    if (func_0015BC90(actor, 0, 0.3f) != 0) {
        return;
    }
    if (func_0015C6A8(actor) != 0) {
        return;
    }
    best = 0;
    score[0] = Random() * 0.5f + func_0015B368(1, 0);
    score[1] = Random() * 0.5f + func_0015B368(2, 0);
    score[2] = Random() * 0.5f + func_0015B368(4, 0);
    score[3] = Random() * 0.5f + func_0015B368(8, 0);
    if (score[best] < score[1]) {
        best = 1;
    }
    if (score[best] < score[2]) {
        best = 2;
    }
    if (score[best] < score[3]) {
        best = 3;
    }
    if (score[best] >= 1.0f) {
        found = 0;
        switch (best) {
        case 0:
            if (func_0015B810(actor, 0x18) != 0) {
                found = func_0015B0B0(1);
            }
            break;
        case 1:
            if (func_0015B810(actor, 0x12) != 0) {
                found = func_0015B0B0(2);
            }
            break;
        case 2:
            if (func_0015B810(actor, 0x1F) != 0) {
                found = func_0015B0B0(4);
            }
            break;
        case 3:
            if (func_0015B810(actor, 8) != 0) {
                found = func_0015B0B0(8);
            }
            break;
        }
        if (found != 0) {
            actor->target = found & 0xF;
            func_0011A2C8(actor, 0xA0);
            return;
        }
    }
    if (!(actor->stats[0] < 2 && func_0015B368(0xF, 5) > D_00164AC8 * 15)) {
        f32 roll = Random();

        if (roll < 0.6f) {
            if (roll < 0.1f) {
                if (func_0015B970(actor, 0) != 0) {
                    return;
                }
            }
            actor->target = func_00159610(actor, 0, 4);
            func_0011A2C8(actor, 0x85);
            return;
        }
    } else {
        if ((u32)(*actor->record - 5) < 2 && func_0015BB80(actor, 3, actor->index) != 0) {
            return;
        }
    }
    if (actor->stats[1] == 0) {
        for (i = 0; i < 4; i++) {
            if (D_00161B18[i].state == 0xA0 && D_00161B18[i].move == 0x12) {
                break;
            }
        }
        if (i >= 4 && func_0015B810(actor, 0x12) != 0) {
            actor->target = actor->index;
            func_0011A2C8(actor, 0xA0);
            return;
        }
    }
    if (func_0015BFF8(actor, 0) == 0) {
        actor->target = func_00159610(actor, 0, 4);
        func_0011A2C8(actor, 0x85);
    }
}
