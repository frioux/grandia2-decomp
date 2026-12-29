#include "common.h"
#include "btl_actor.h"
#include "slots.h"

/* An actor as the choice of a move sees it. */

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

s32 AiSelectSpell(Actor *actor, s32 move) {
    Choice *choices;
    s32 i;

    if (!(actor->status & 0x20) && actor->egg >= 700 && !(actor->options & 0x800)) {
        choices = btlEggSpells + (actor->egg * 18 - 700 * 18);
        for (i = 0; i < 18; i++) {
            if (choices[i].move == move && choices[i].level > 0 &&
                actor->points >= (s32)floorf(gPartyMoves[choices[i].move].cost * btlUnitMpCostRate[actor->index] + 0.001f)) {
                actor->command = choices[i].move;
                actor->level = choices[i].level;
                return 1;
            }
        }
    }
    return 0;
}
