#include "common.h"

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

s32 func_0015AC90(s32 mask) {
    s32 covered[4];
    s32 count = 0;
    s32 pick = 0;
    s32 i;
    Actor *actor;
    actor = D_00161B18;
    for (i = 3; i >= 0; i--) {
        covered[i] = 0;
    }
    for (i = 0; i < 4; i++, actor++) {
        if ((actor->state == 0xA0) && (actor->target < 4)) {
            Move *move = &gPartyMoves[actor->move];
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
    for (i = 0, actor = D_00161B18; i < 4; i++, actor++) {
        if (((actor->state != 0) && (actor->status & mask)) && (covered[i] == 0)) {
            count++;
            if ((((f32) (*((s32 (**)(void)) 0x101970))()) * 0.000030517578125f) <= (1.0f / count)) {
                pick = i;
            }
        }
    }
    return (count << 8) + pick;
}
