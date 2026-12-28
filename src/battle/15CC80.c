#include "common.h"

#define SLOT(type, address) ((type)*(s32 *)(address))
#define Random() (SLOT(s32 (*)(void), 0x101970)() * 0.000030517578f)

typedef struct {
    u8 pad0[0x22];
    s16 time;
    u8 pad24[0x2C];
} Record;

typedef struct {
    s32 index;
    u8 pad4[0x54];
    s32 target;
    u8 pad5C[4];
    u32 flags;
    u8 pad64[0x28];
    f32 goal_x;
    u8 pad90[4];
    f32 goal_z;
    u8 pad98[0x28];
    s32 action_kind;
    u8 padC4[4];
    f32 gauge;
    u8 padCC[0x54];
    s32 *record;
    u8 pad124[0xC];
    s32 max_hp;
    s32 hp;
} Actor;

extern Record *D_00161B00;
extern s32 gSpecialBattle;
extern s32 func_0015BD28(Actor *);
extern s32 func_0015BC90(Actor *, s32, f32);
extern s32 func_0015AC90(s32);
extern s32 func_0015AB38(f32);
extern s32 func_0015BB80(Actor *, s32, s32);
extern s32 func_0015AE60(void);
extern s32 func_0015B810(Actor *, s32);
extern s32 func_0015BD90(Actor *, s32);
extern s32 func_00159610(Actor *, s32, s32);
extern void func_0011A2C8(Actor *, s32);
extern void func_0010C988(f32 *, s32);

void func_0015CC80(Actor *actor) {
    f32 spot[4];
    f32 roll;
    s32 mask;

    if (func_0015BD28(actor) != 0) {
        return;
    }
    if (func_0015BC90(actor, 1, 0.6f) != 0) {
        return;
    }
    if (*actor->record == 2) {
        if (func_0015AC90(0x80) + func_0015AB38(0.3f) >= 0x200) {
            if (func_0015BB80(actor, 2, actor->index) != 0) {
                return;
            }
        }
    } else if (*actor->record == 4 || *actor->record == 7) {
        if (func_0015AC90(0x7F) >= 0x200) {
            if (func_0015BB80(actor, 3, actor->index) != 0) {
                return;
            }
        }
    }
    mask = func_0015AE60();
    if (mask >= 0 && func_0015B810(actor, 0x23) != 0) {
        actor->target = mask;
        func_0011A2C8(actor, 0xA0);
        return;
    }
    mask = func_0015AC90(0x1A);
    if (mask != 0 && func_0015B810(actor, 0x23) != 0) {
        actor->target = mask & 0xF;
        func_0011A2C8(actor, 0xA0);
        return;
    }
    mask = func_0015AC90(5);
    if (mask != 0 && func_0015B810(actor, 0x21) != 0) {
        actor->target = mask & 0xF;
        func_0011A2C8(actor, 0xA0);
        return;
    }
    mask = func_0015AC90(0x60);
    if (mask != 0 && func_0015B810(actor, 0x22) != 0) {
        actor->target = mask & 0xF;
        func_0011A2C8(actor, 0xA0);
        return;
    }
    if ((f32)actor->hp / actor->max_hp <= 0.3f) {
        if (Random() < 0.7f) {
            goto defend;
        }
        goto wait;
    }
    roll = Random();
    if (roll < 0.1f) {
        if (func_0015BD90(actor, 0) != 0) {
            return;
        }
    } else if (roll < 0.2f) {
        if (func_0015B810(actor, 0xA) != 0) {
            actor->target = func_00159610(actor, 0, 7);
            func_0011A2C8(actor, 0xA0);
            return;
        }
    } else if (roll < 0.4f) {
    defend:
        actor->target = func_00159610(actor, 0, 4);
        func_0011A2C8(actor, 0x84);
        return;
    } else if (roll < 0.5f) {
    wait:
        if (gSpecialBattle < 101) {
            func_0010C988(spot, 1);
            actor->goal_x = spot[0];
            actor->goal_z = spot[1];
        }
        actor->action_kind = 1;
        actor->gauge = D_00161B00[*actor->record - 1].time * 0.0001f;
        actor->flags |= 0x10;
        func_0011A2C8(actor, 0x80);
        return;
    }
    actor->target = func_00159610(actor, 0, 4);
    func_0011A2C8(actor, 0x85);
}
