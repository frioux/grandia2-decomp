#include "common.h"

/* An actor as the choice of a move sees it. */
typedef struct {
    s32 index;
    u8 unk4[0x54];
    s32 target;
    u8 unk5C[8];
    u32 flags;
    u8 unk68[0x10];
    s32 move;
    s32 level;
    u8 unk80[0xA0];
    s32 *record;
    u8 unk124[0x18];
    s32 unk13C;
    u8 unk140[4];
    s32 unk144;
    u8 unk148[0x2C];
    s32 kind;
    u8 unk178[0x48];
    u32 status;
} Actor;

typedef struct {
    s8 move;
    s8 level;
    u8 unk2[2];
} Choice;

typedef struct {
    u8 unk0[0x14];
    s16 cost;
    s8 type;
    s8 usable;
    u8 unk18[2];
    s16 weight;
    u8 unk1C[0x50];
} Move;

extern Move *gPartyMoves;
extern Choice *D_00161AF4;
extern f32 D_00166058[];

s32 func_0015B810(Actor *actor, s32 move) {
    Choice *choices;
    s32 i;

    if (!(actor->status & 0x20) && actor->kind >= 700 && !(actor->flags & 0x800)) {
        choices = D_00161AF4 + (actor->kind * 18 - 700 * 18);
        for (i = 0; i < 18; i++) {
            if (choices[i].move == move && choices[i].level > 0 &&
                actor->unk13C >= (s32)(*(f32 (**)(f32))0x10193C)(gPartyMoves[choices[i].move].cost * D_00166058[actor->index] + 0.001f)) {
                actor->move = choices[i].move;
                actor->level = choices[i].level;
                return 1;
            }
        }
    }
    return 0;
}
