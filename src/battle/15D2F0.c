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
    u8 pad4[0x44];
    s32 state;
    u8 pad4C[0xC];
    s32 target;
    u8 pad5C[4];
    u32 flags;
    u8 pad64[0x14];
    s32 move;
    u8 pad7C[4];
    f32 x;
    f32 y;
    f32 z;
    f32 goal_x;
    u8 pad90[4];
    f32 goal_z;
    u8 pad98[0x28];
    s32 action_kind;
    u8 padC4[4];
    f32 gauge;
    u8 padCC[0x54];
    s32 *record;
    u8 pad124[4];
    s32 rank;
    u8 pad12C[4];
    s32 max_hp;
    s32 hp;
    u8 pad138[0x254 - 0x138];
} Actor;

extern Record *D_00161B00;
extern Actor D_00161B18[];
extern Actor D_00162468[];
extern s32 gSpecialBattle;
extern s32 D_00164ACC;
extern s32 func_0015BC90(Actor *, s32, f32);
extern f32 func_0015B598(s32);
extern s32 func_0015BB80(Actor *, s32, s32);
extern s32 func_0015B810(Actor *, s32);
extern s32 func_0015B970();
extern s32 func_0015BD90(Actor *, s32);
extern s32 func_0015BFF8(Actor *, s32);
extern s32 func_00159610(Actor *, s32, s32);
extern void func_0011A2C8(Actor *, s32);
extern void func_0010C988(f32 *, s32);

void func_0015D2F0(Actor *actor) {
    f32 best;
    f32 roll;
    s32 i;
    s32 count;
    f32 spot[4];
    Actor *enemy;

    if (func_0015BC90(actor, 1, 0.3f) != 0) {
        return;
    }
    if ((f32)actor->hp / actor->max_hp <= 0.1f) {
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
    if (*actor->record == 3 && func_0015B598(0xF) == 0.0f) {
        actor->move = 0;
        func_0015BB80(actor, 1, 0);
        if (actor->move == 0 || Random() < 0.5f) {
            func_0015BB80(actor, 4, 0);
        }
        if (actor->move > 0) {
            best = 0.0f;
            for (i = 4, enemy = D_00162468; i < 12; i++, enemy++) {
                if (enemy->state >= 0x40) {
                    f32 value = enemy->rank + Random() * 0.5f;

                    if (best <= value) {
                        actor->target = i;
                        best = value;
                    }
                }
            }
            return;
        }
    }
    if (func_0015B598(8) <= -3.0f) {
        f32 *at;
        Actor *other;
        s32 j;

        actor->target = func_00159610(actor, 0, 0x1007);
        count = 0;
        at = &D_00161B18[actor->target].x;
        for (j = 7, other = &D_00161B18[4]; j >= 0; j--, other++) {
            if (other->state >= 0x40) {
                f32 dx = at[0] - other->x;
                f32 dz = at[2] - other->z;

                if (SLOT(f32 (*)(f32), 0x100A4C)(dx * dx + dz * dz) < 400.0f) {
                    count++;
                }
            }
        }
        if (count < D_00164ACC * 0.5f) {
            actor->target += 0x10;
        }
        if (actor->target >= 0x10) {
            actor->target -= 0x10;
            if (func_0015B810(actor, 0x14) != 0) {
                func_0011A2C8(actor, 0xA0);
                return;
            }
        }
        if (func_0015BFF8(actor, 1) != 0) {
            return;
        }
    }
    if (func_0015B598(0xF) <= -5.0f && (roll = Random(), roll < 0.6f)) {
        if (roll < 0.1f) {
            if (func_0015B970(actor, 0) != 0) {
                return;
            }
        } else if (roll < 0.2f) {
            if (func_0015BD90(actor, 0) != 0) {
                return;
            }
        }
        actor->target = func_00159610(actor, 0, 4);
        func_0011A2C8(actor, 0x85);
        return;
    } else {
        roll = Random();
        if (roll < 0.8f) {
            if (func_0015BFF8(actor, 2) != 0) {
                return;
            }
        } else if (roll < 0.9f) {
            actor->target = func_00159610(actor, 0, 4);
            func_0011A2C8(actor, 0x84);
            return;
        } else {
            if (gSpecialBattle < 101) {
                func_0010C988(spot, 1);
                actor->goal_x = spot[0];
                actor->goal_z = spot[1];
            }
            actor->action_kind = 1;
            actor->gauge = D_00161B00[*actor->record - 1].time * 0.0001f;
            actor->flags |= 0x10;
            func_0011A2C8(actor, 0x80);
        }
    }
    actor->target = func_00159610(actor, 0, 4);
    func_0011A2C8(actor, 0x85);
}
