#include "common.h"

#define SLOT(type, address) ((type)*(s32 *)(address))
#define Random() (SLOT(s32 (*)(void), 0x101970)() * 0.000030517578f)

typedef struct {
    u8 unk0[0x17];
    s8 kind;
    u8 unk18[0x54];
} Move;

typedef struct {
    s32 choice[6];
} Plan;

typedef struct {
    u8 unk0[0x58];
    s32 target;
    u8 unk5C[0x1C];
    s32 move;
    u8 unk7C[0xA4];
    s32 *kind;
} Actor;

extern Plan D_0016C098[];
extern Move *gPartyMoves;
extern s32 func_0015BB80(Actor *, s32, s32);
extern s32 func_0015BD90(Actor *, s32);
extern void func_0015C630(Actor *);
extern s32 func_00159610(Actor *, s32, s32);
extern void func_0011A2C8(Actor *, s32);

void func_0015D040(Actor *actor) {
    s32 i;
    s32 rank;

    if (Random() < 0.6f) {
        s32 *choice = D_0016C098[*actor->kind].choice;

        for (rank = 6; rank > 0; rank--) {
            for (i = 0; i < 6; i++, choice++) {
                if ((*choice & 0xF) == rank && func_0015BB80(actor, i, 0) != 0) {
                    if (gPartyMoves[actor->move].kind == 5) {
                        actor->target = func_00159610(actor, 0, 7);
                    } else {
                        actor->target = func_00159610(actor, 0, 4);
                    }
                    return;
                }
            }
            choice -= 6;
        }
    }
    if ((Random() < 0.6f && func_0015BD90(actor, 1) != 0) || (Random() < 0.6f && func_0015BD90(actor, 2) != 0) || func_0015BD90(actor, 3) != 0 || func_0015BD90(actor, 4) != 0) {
        return;
    }
    if (Random() < 0.7f) {
        func_0015C630(actor);
        return;
    }
    actor->target = func_00159610(actor, 0, 4);
    func_0011A2C8(actor, 0x85);
}
