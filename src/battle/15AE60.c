#include "common.h"
#include "btl_actor.h"
#include "slots.h"

typedef struct {
    u8 unk0[0x14];
    s16 cost;
    s8 type;
    s8 kind;
    u8 unk18[0x18];
    u8 status;
    u8 unk31[0x3B];
} Move;
extern Actor btlUnits[];
extern Move *gPartyMoves;

s32 AiFindMostAiling(void) {
    f32 score[4];
    f32 best;
    s32 pick;
    s32 i;
    s32 j;
    s32 bit;
    Actor *actor;

    for (i = 0; i < 4; i++) {
        score[i] = 0.0f;
        if (btlUnits[i].life >= 0x40) {

            for (bit = 1; bit < 0x80; bit *= 2) {
                if (btlUnits[i].status & bit) {
                    actor = btlUnits;
                    for (j = 0; j < 4; j++, actor++) {
                        if (actor->life == 0xA0 && actor->target < 4) {
                            Move *move = &gPartyMoves[actor->command];
                            if ((move->type < 5 || move->type == 8) && (move->status & bit) &&
                                (actor->target == i || move->kind == 3)) {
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
        score[i] += ((s32 (*)(void)) * (s32 *)syRandSlot)() * 0.000030517578f * 0.5f;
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
