#include "common.h"
#include "battle.h"

typedef struct {
    u8 pad0[0x58];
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
    s32 *move;
} Actor15D8A0;

typedef struct {
    u8 pad0[0x22];
    s16 time;
    u8 pad24[0x2C];
} Record15D8A0;

extern Record15D8A0 *D_00161B00;
extern s32 gSpecialBattle;
extern s32 func_0015BD28(Actor15D8A0 *);
extern s32 func_00159610(Actor15D8A0 *, s32, s32);
extern void func_0011A2C8(Actor15D8A0 *, s32);
extern void func_0010C988(f32 *, s32);

/* A creature's choice when its turn comes: guard at random, or start a move. */
void func_0015D8A0(Actor15D8A0 *actor) {
    f32 spot[4];

    if (func_0015BD28(actor) != 0) {
        return;
    }
    if ((f32)(*(s32 (**)(void))0x101970)() * 3.0517578125e-05f < 0.7f) {
        actor->target = func_00159610(actor, 0, 4);
        func_0011A2C8(actor, 0x84);
        return;
    }
    if (gSpecialBattle < 101) {
        func_0010C988(spot, 1);
        actor->goal_x = spot[0];
        actor->goal_z = spot[1];
    }
    actor->action_kind = 1;
    actor->gauge = D_00161B00[*actor->move - 1].time * 0.0001f;
    actor->flags |= 0x10;
    func_0011A2C8(actor, 0x80);
}
