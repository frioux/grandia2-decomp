#include "common.h"
#include "btl_actor.h"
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
extern Actor btlUnits[];
extern Move *gPartyMoves;

s32 AiFindAilingAlly(s32 mask) {
    s32 covered[4];
    s32 count = 0;
    s32 pick = 0;
    s32 i;
    Actor *actor;
    actor = btlUnits;
    for (i = 3; i >= 0; i--) {
        covered[i] = 0;
    }
    for (i = 0; i < 4; i++, actor++) {
        if ((actor->life == 0xA0) && (actor->target < 4)) {
            Move *move = &gPartyMoves[actor->command];
            if (((move->type < 5) || (move->type == 8)) && (move->status & mask)) {
                if (move->kind == 3) {
                    return 0;
                }
                if (move) {
                    covered[actor->target] = 1;
                } else {
                    covered[actor->target] = 1;
                }
            }
        }
    }
    for (i = 0, actor = btlUnits; i < 4; i++, actor++) {
        if (((actor->life != 0) && (actor->status & mask)) && (covered[i] == 0)) {
            count++;
            if ((((f32) syRand()) * 0.000030517578125f) <= (1.0f / count)) {
                pick = i;
            }
        }
    }
    return (count << 8) + pick;
}
