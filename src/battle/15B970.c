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

    actor->move = 0;
    if (!(actor->status & 0x40)) {
        Choice *choices = btlChrSkills[*actor->record];
        s32 *usable = aiSkillUse[*actor->record].flags;
        s32 count = 0;

        for (i = 0; i < 6; i++, choices++, usable++) {
            if ((*usable & 0x10) && choices->level > 0) {
                if (actor->unk144 >= (s32)floorf(gPartyMoves[choices->move].cost * btlUnitSpCostRate[actor->index] + 0.001f)) {
                    count++;
                    if ((f32)syRand() * 0.000030517578125f <= 1.0f / count) {
                        actor->move = choices->move;
                        actor->level = choices->level;
                    }
                }
            }
        }
    }
    if (actor->move != 0) {
        if (gPartyMoves[actor->move].kind == 5) {
            actor->target = AiPickTarget(actor, 0, 7);
        } else {
            actor->target = AiPickTarget(actor, 0, 4);
        }
        BtlUnitSetState(actor, 0xA1);
        return 1;
    }
    return 0;
}
