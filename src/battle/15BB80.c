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
extern Choice (*btlChrSkills)[6];
extern f32 btlUnitSpCostRate[];
extern void BtlUnitSetState(void *object, s32 command);

s32 AiTrySkill(Actor *actor, s32 slot, s32 target) {
    Choice *choice = &btlChrSkills[*actor->record][slot];

    if (!(actor->status & 0x40) && choice->level > 0) {
        if (actor->unk144 >= (s32)floorf(gPartyMoves[choice->move].cost * btlUnitSpCostRate[actor->index] + 0.001f)) {
            actor->move = choice->move;
            actor->level = choice->level;
            actor->target = target;
            BtlUnitSetState(actor, 0xA1);
            return 1;
        }
    }
    return 0;
}

typedef struct {
    u8 unk0[0x58];
    s32 target;
} Object;

extern s32 AiFindWoundedAlly();
extern s32 AiPickHealSpell(void *object, s32 a);

s32 AiTryHeal(Object *object, s32 stronger) {
    s32 found = AiFindWoundedAlly();
    if (found == 0) {
        return 0;
    }
    if ((((stronger != 0) && (found >= 0x200)) && (AiPickHealSpell(object, 1) != 0)) || (AiPickHealSpell(object, 0) != 0)) {
        object->target = found & 0xF;
        BtlUnitSetState(object, 0xA0);
        return 1;
    }
    return 0;
}
