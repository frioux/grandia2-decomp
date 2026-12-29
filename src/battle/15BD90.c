#include "common.h"
#include "btl_actor.h"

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

#define SLOT(type, address) ((type)*(s32 *)(address))

extern s32 AiSelectSpell(Actor *, s32);
extern s32 AiPickTarget(Actor *, s32, s32);
extern void BtlUnitSetState(Actor *, s32);

s32 AiTryOffenseSpell(Actor *actor, s32 category) {
    s32 ids[8];
    f32 best = 1.0f;
    s32 move = 0;
    s32 level = 0;
    s32 i;

    if (!(actor->status & 0x20) && actor->egg >= 700 && !(actor->options & 0x800)) {
        switch (category) {
        case 1:
            ids[0] = 0x1B;
            ids[1] = 0x1C;
            ids[2] = 0x25;
            ids[3] = 0x17;
            ids[4] = 0x16;
            i = 4;
            break;
        case 2:
            ids[0] = 3;
            ids[1] = 4;
            ids[2] = 7;
            ids[3] = 0x11;
            ids[4] = 0x1A;
            i = 4;
            break;
        case 3:
            ids[0] = 2;
            ids[1] = 6;
            ids[2] = 0x10;
            ids[3] = 0x24;
            ids[4] = 0x19;
            ids[5] = 0x15;
            i = 5;
            break;
        case 4:
            ids[0] = 1;
            ids[1] = 5;
            ids[2] = 0x1E;
            i = 2;
            break;
        default:
            ids[0] = 1;
            ids[1] = 2;
            ids[2] = 5;
            ids[3] = 6;
            ids[4] = 0x10;
            i = 4;
            break;
        }
        for (; i >= 0; i--) {
            s32 ok = AiSelectSpell(actor, ids[i]);
            f32 score = ok + SLOT(s32 (*)(void), 0x101970)() * 0.000030517578f * 0.5f;

            if (best <= score) {
                move = actor->command;
                best = score;
                level = actor->level;
            }
        }
        if (level > 0) {
            actor->level = level;
            actor->command = move;
            if (gPartyMoves[move].usable == 5) {
                actor->target = AiPickTarget(actor, 0, 7);
            } else {
                actor->target = AiPickTarget(actor, 0, 4);
            }
            BtlUnitSetState(actor, 0xA0);
            return 1;
        }
    }
    return 0;
}
