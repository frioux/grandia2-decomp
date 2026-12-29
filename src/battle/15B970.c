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
    s8 kind;
    u8 unk18[2];
    s16 weight;
    u8 unk1C[0x50];
} Move;

typedef struct {
    s32 flags[6];
} Usable;

extern Move *gPartyMoves;
extern Choice (*btlChrSkills)[6];
extern Usable aiSkillUse[];
extern f32 btlUnitSpCostRate[];
extern void BtlUnitSetState(void *object, s32 command);
extern s32 AiPickTarget(void *, s32, s32);

s32 AiTryRandomSkill(Actor *actor) {
    s32 i;

    actor->command = 0;
    if (!(actor->status & 0x40)) {
        Choice *choices = btlChrSkills[*((s32 *)actor->data)];
        s32 *usable = aiSkillUse[*((s32 *)actor->data)].flags;
        s32 count = 0;

        for (i = 0; i < 6; i++, choices++, usable++) {
            if ((*usable & 0x10) && choices->level > 0) {
                if (actor->points2 >= (s32)floorf(gPartyMoves[choices->move].cost * btlUnitSpCostRate[actor->index] + 0.001f)) {
                    count++;
                    if ((f32)syRand() * 0.000030517578125f <= 1.0f / count) {
                        actor->command = choices->move;
                        actor->level = choices->level;
                    }
                }
            }
        }
    }
    if (actor->command != 0) {
        if (gPartyMoves[actor->command].kind == 5) {
            actor->target = AiPickTarget(actor, 0, 7);
        } else {
            actor->target = AiPickTarget(actor, 0, 4);
        }
        BtlUnitSetState(actor, 0xA1);
        return 1;
    }
    return 0;
}
