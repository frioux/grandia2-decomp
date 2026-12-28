/* Parked: score 2186. 32 bytes short: the disc keeps more constants in saved registers. */
#include "common.h"
#include "slots.h"

typedef struct  {
    u8 unk0[0x14];
    s16 cost;
    s8 type;
    s8 kind;
    u8 unk18[0x18];
    u8 status;
    u8 unk31[0x3B];
} Move;
typedef struct  {
    s32 index;
    u8 unk4[0x44];
    s32 state;
    u8 unk4C[0xC];
    s32 target;
    u8 unk5C[0x1C];
    s32 move;
    u8 unk7C[0x144];
    u32 status;
    u8 unk1C4[0x90];
} Actor;
extern Actor D_00161B18[];
extern Move *gPartyMoves;

s32 func_0015AE60(void) {
    f32 score[4];
    f32 best;
    s32 pick;
    s32 i;
    s32 j;
    s32 bit;

    for (i = 0; i < 4; i++) {
        score[i] = 0.0f;
        if (D_00161B18[i].state >= 0x40) {
            u32 status = D_00161B18[i].status;

            for (bit = 1; bit < 0x80; bit *= 2) {
                if (status & bit) {
                    for (j = 0; j < 4; j++) {
                        Actor *actor = &D_00161B18[j];

                        if (actor->state == 0xA0 && actor->target < 4) {
                            Move *move = &gPartyMoves[actor->move];

                            if ((move->type < 5 || move->type == 8) && (move->status & bit) && (actor->target == i || move->kind == 3)) {
                                break;
                            }
                        }
                    }
                    if (j >= 4) {
                        score[i] += 1.0f;
                    }
                }
            }
        }
    }
    for (i = 0; i < 4; i++) {
        score[i] += ((s32 (*)(void))*(s32 *)syRandSlot)() * 0.000030517578f * 0.5f;
    }
    best = 2.0f;
    pick = 4;
    for (i = 0; i < 4; i++) {
        if (best <= score[i]) {
            best = score[i];
            pick = i;
        }
    }
    return pick < 4 ? pick : -1;
}
