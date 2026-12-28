/* Parked: score 380 (permuter). Same size; the order of the constant stores and two register choices differ. */
#include "common.h"

typedef struct  {
    u8 unk0[0x30];
    u8 status;
    u8 unk31[0x3B];
} Move;
typedef struct  {
    s32 index;
    u8 unk4[0x44];
    s32 state;
    u8 unk4C[0xC];
    s32 target;
    u8 unk5C[8];
    u32 flags;
    u8 unk68[0x10];
    s32 move;
    u8 unk7C[0xA4];
    s32 *record;
    u8 unk124[0x50];
    s32 kind;
    u8 unk178[0x44];
    u32 ailments;
    u32 status;
    u8 unk1C4[0x44];
    s32 stats[4];
    u8 unk218[0x254 - 0x218];
} Actor;
extern Actor D_00161B18[];
extern Move *gPartyMoves;
extern s32 func_0015B810(Actor *, s32);
extern s32 func_00159610(Actor *, s32, s32);
extern void func_0011A2C8(Actor *, s32);

s32 func_0015BFF8(Actor *actor, s32 category) {
    f32 roll;
    s32 count;
    Actor *new_var;
    s32 i;
    if (((actor->status & 0x20) || (actor->kind < 700)) || (actor->flags & 0x800)) {
        return 0;
    }
    {
        s32 ids[8];
        f32 weight[8];
        f32 total;
        switch (category) {
            case 1:
                ids[0] = 0x1E;
                weight[0] = 3.0f;
                ids[1] = 0x20;
                weight[1] = 4.0f;
                ids[2] = 9;
                weight[2] = 2.0f;
                ids[3] = 0x28;
                weight[3] = 2.0f;
                ids[4] = 2;
                weight[4] = 1.0f;
                ids[5] = 5;
                weight[5] = 1.0f;
                ids[6] = 0x10;
                weight[6] = 1.0f;
                count = 6;
                break;
            case 2:
                ids[0] = 0x1D;
                weight[0] = 1.0f;
                ids[1] = 0x13;
                weight[1] = 2.0f;
                ids[2] = 0x26;
                weight[2] = 1.0f;
                ids[3] = 0x27;
                weight[3] = 2.0f;
                count = 3;
                break;
            default:
                ids[0] = 0x18;
                weight[0] = 3.0f;
                ids[1] = 0x12;
                weight[1] = 3.0f;
                ids[2] = 0x1F;
                weight[2] = 1.0f;
                ids[3] = 8;
                weight[3] = 2.0f;
                count = 3;
                break;
        }
        total = 0.0f;
        for (i = count; i >= 0; i--) {
            if (func_0015B810(actor, ids[i]) != 0) {
                total += weight[i];
            } else {
                weight[i] = 0.0f;
            }
        }
        if (total <= 0.0f) {
            return 0;
        }
        total *= ((s32 (*)(void)) (*((s32 *) 0x101970)))() * 0.000030517578f;
        for (i = count; i > 0; i--) {
            total -= weight[i];
            if (total <= 0.0f) {
                break;
            }
        }
        if (func_0015B810(actor, ids[i]) == 0) {
            return 0;
        }
    }
    switch (category) {
        case 1: {
            s32 blocked;
            actor->target = func_00159610(actor, 0, 7);
            new_var = &D_00161B18[actor->target];
            blocked = gPartyMoves[actor->move].status & (*new_var).ailments;
            if (blocked != 0) {
                return blocked;
            }
            do {
            }
            while (0);
            break;
        }
            do {
        }
        while (0);
        case 2:
            actor->target = func_00159610(actor, 0, 4);
            switch (actor->move) {
            case 0x1D:
                if (D_00161B18[actor->target].stats[0] < (-4)) {
                return 0;
            }
                break;
            case 0x13:
                if (D_00161B18[actor->target].stats[1] < (-4)) {
                return 0;
            }
                break;
            case 0x26:
                if (D_00161B18[actor->target].stats[2] < (-4)) {
                return 0;
            }
                break;
            case 0x27:
                if (D_00161B18[actor->target].stats[3] < (-4)) {
                return 0;
            }
                break;
        }
            break;
        default:
            if (actor->move == 0x12) {
            if (D_00161B18[actor->index].stats[1] >= 5) {
                return 0;
            }
            actor->target = actor->index;
        } else
            if (actor->move == 8) {
            if (D_00161B18[actor->index].stats[3] >= 5) {
                return 0;
            }
            actor->target = actor->index;
        } else {
            f32 chance[7];
            s32 j;
            roll = 0.0f;
            if (actor->move == 0x18) {
                chance[0] = 3.0f;
                chance[1] = 1.0f;
                chance[2] = 1.0f;
                chance[3] = 2.0f;
                chance[4] = 2.0f;
                chance[5] = 3.0f;
                chance[6] = 2.0f;
            } else {
                chance[0] = 1.0f;
                chance[1] = 2.0f;
                chance[2] = 2.0f;
                chance[3] = 1.0f;
                chance[4] = 3.0f;
                chance[5] = 1.0f;
                chance[6] = 1.0f;
            }
            for (j = 3; j >= 0; j--) {
                if (D_00161B18[j].state >= 0x40) {
                    roll += chance[*D_00161B18[j].record];
                } else {
                    chance[*D_00161B18[j].record] = 0.0f;
                }
            }
            roll *= ((s32 (*)(void)) (*((s32 *) 0x101970)))() * 0.000030517578f;
            for (j = 3; j > 0; j--) {
                roll -= chance[*D_00161B18[j].record];
                if (roll <= 0.0f) {
                    break;
                }
            }
            actor->target = j;
            if (actor->move == 0x18) {
                if (D_00161B18[j].stats[0] >= 5) {
                    return 0;
                }
            } else
                if (D_00161B18[j].stats[2] >= 5) {
                return 0;
            }
        }
            break;
    }
    func_0011A2C8(actor, 0xA0);
    return 1;
}
