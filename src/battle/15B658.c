#include "common.h"
#include "slots.h"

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
extern Choice *btlEggSpells;
extern f32 btlUnitMpCostRate[];

s32 AiPickHealSpell(Actor *actor, s32 type) {
    Choice *choices;
    Move *move;
    s32 best;
    s32 chosen;
    s32 level;
    s32 i;

    if (!(actor->status & 0x20) && actor->kind >= 700 && !(actor->flags & 0x800)) {
        choices = btlEggSpells + (actor->kind * 18 - 700 * 18);
        best = 0;
        chosen = 0;
        for (i = 0; i < 18; i++) {
            if (choices[i].level > 0) {
                move = &gPartyMoves[choices[i].move];
                if (move->type == 1 &&
                    actor->unk13C >= (s32)floorf(move->cost * btlUnitMpCostRate[actor->index] + 0.001f) &&
                    (type != 0 || move->usable == 1) && (type != 1 || move->usable != type) && best < move->weight) {
                    chosen = choices[i].move;
                    best = move->weight;
                    level = choices[i].level;
                }
            }
        }
        if (chosen != 0) {
            actor->move = chosen;
            actor->level = level;
            return 1;
        }
    }
    return 0;
}
