#include "common.h"
#include "btl_actor.h"

typedef struct {
    u8 unk0[0x30];
    u8 status;
    u8 unk31[0x3B];
} Move;
extern Actor btlUnits[];
extern Move *gPartyMoves;
extern s32 AiSelectSpell(Actor *, s32);
extern s32 AiPickTarget(Actor *, s32, s32);
extern void BtlUnitSetState(Actor *, s32);

s32 AiUseSupportSpell(Actor *actor, s32 category) {
    f32 roll;
    s32 count;
    s32 i;
    if (((actor->status & 0x20) || (actor->egg < 700)) || (actor->options & 0x800)) {
        return 0;
    }
    {
        s32 ids[8];
        f32 weight[8];
        f32 total;
        switch (category) {
        case 1:
            ids[0] = 0x1E;
            weight[0] = 3.0f;
            ids[1] = 0x20;
            weight[1] = 4.0f;
            ids[2] = 9;
            weight[2] = 2.0f;
            ids[3] = 0x28;
            weight[3] = 2.0f;
            ids[4] = 2;
            weight[4] = 1.0f;
            ids[5] = 5;
            weight[5] = 1.0f;
            ids[6] = 0x10;
            weight[6] = 1.0f;
            count = 6;
            break;
        case 2:
            ids[0] = 0x1D;
            weight[0] = 1.0f;
            ids[1] = 0x13;
            weight[1] = 2.0f;
            ids[2] = 0x26;
            weight[2] = 1.0f;
            ids[3] = 0x27;
            weight[3] = 2.0f;
            count = 3;
            break;
        default:
            ids[0] = 0x18;
            weight[0] = 3.0f;
            ids[1] = 0x12;
            weight[1] = 3.0f;
            ids[2] = 0x1F;
            weight[2] = 1.0f;
            ids[3] = 8;
            weight[3] = 2.0f;
            count = 3;
            break;
        }
        total = 0.0f;
        for (i = count; i >= 0; i--) {
            if (AiSelectSpell(actor, ids[i]) != 0) {
                total += weight[i];
            } else {
                weight[i] = 0.0f;
            }
        }
        if (total <= 0.0f) {
            return 0;
        }
        total *= ((s32 (*)(void))(*((s32 *)0x101970)))() * 0.000030517578f;
        for (i = count; i > 0; i--) {
            total -= weight[i];
            if (total <= 0.0f) {
                break;
            }
        }
        if (AiSelectSpell(actor, ids[i]) == 0) {
            return 0;
        }
    }
    switch (category) {
    case 1: {
        actor->target = AiPickTarget(actor, 0, 7);
        if (gPartyMoves[actor->command].status & btlUnits[actor->target].ailmentResist) {
            return;
        }
        break;
    }
    case 2:
        actor->target = AiPickTarget(actor, 0, 4);
        switch (actor->command) {
        case 0x1D:
            if (btlUnits[actor->target].boosts[0] < (-4)) {
                return 0;
            }
            break;
        case 0x13:
            if (btlUnits[actor->target].boosts[1] < (-4)) {
                return 0;
            }
            break;
        case 0x26:
            if (btlUnits[actor->target].boosts[2] < (-4)) {
                return 0;
            }
            break;
        case 0x27:
            if (btlUnits[actor->target].boosts[3] < (-4)) {
                return 0;
            }
            break;
        }
        break;
    default:
        if (actor->command == 0x12) {
            if (btlUnits[actor->index].boosts[1] >= 5) {
                return 0;
            }
            actor->target = actor->index;
        } else if (actor->command == 8) {
            if (btlUnits[actor->index].boosts[3] >= 5) {
                return 0;
            }
            actor->target = actor->index;
        } else {
            f32 chance[7];
            s32 j;
            roll = 0.0f;
            if (actor->command == 0x18) {
                chance[0] = 3.0f;
                chance[1] = 1.0f;
                chance[2] = 1.0f;
                chance[3] = 2.0f;
                chance[4] = 2.0f;
                chance[5] = 3.0f;
                chance[6] = 2.0f;
            } else {
                chance[0] = 1.0f;
                chance[1] = 2.0f;
                chance[2] = 2.0f;
                chance[3] = 1.0f;
                chance[4] = 3.0f;
                chance[5] = 1.0f;
                chance[6] = 1.0f;
            }
            for (j = 3; j >= 0; j--) {
                if (btlUnits[j].life >= 0x40) {
                    roll += chance[*((s32 *)btlUnits[j].data)];
                } else {
                    chance[*((s32 *)btlUnits[j].data)] = 0.0f;
                }
            }
            roll *= ((s32 (*)(void))(*((s32 *)0x101970)))() * 0.000030517578f;
            for (j = 3; j > 0; j--) {
                roll -= chance[*((s32 *)btlUnits[j].data)];
                if (roll <= 0.0f) {
                    break;
                }
            }
            actor->target = j;
            if (actor->command == 0x18) {
                if (btlUnits[j].boosts[0] >= 5) {
                    return 0;
                }
            } else if (btlUnits[j].boosts[2] >= 5) {
                return 0;
            }
        }
        break;
    }
    BtlUnitSetState(actor, 0xA0);
    return 1;
}
