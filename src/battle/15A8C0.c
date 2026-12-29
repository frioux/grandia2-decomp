#include "common.h"

#define SLOT(type, address) ((type)*(s32 *)(address))
#define Random() (SLOT(s32 (*)(void), 0x101970)() * 0.000030517578f)

typedef struct {
    s32 index;
    u8 pad4[0x54];
    s32 target;
    u8 pad5C[0xC4];
    s32 *record;
    u8 pad124[0x9C];
    u32 status;
    u8 pad1C4[0x24];
    s32 behaviour;
} Actor;

typedef struct {
    u8 unk0[0x23];
    u8 options;
} Flags;

extern Flags btlOptions;
extern s32 btlRageTimer[];
extern void AiTacticScripted(Actor *);
extern s32 AiPickTarget(Actor *, s32, s32);
extern void BtlUnitSetState(Actor *, s32);
extern void BtlSchedActStart(Actor *);
extern s32 AiAnyEnemyOutranks(Actor *);
extern void AiTacticSupport(Actor *);
extern void AiTacticSaving(Actor *);
extern void AiTacticAllOut(Actor *);
extern void AiTacticHealer(Actor *);
extern void AiTacticOffense(Actor *);
extern void AiTacticBasic(Actor *);

void AiPartyChooseCommand(Actor *actor) {
    s32 mode;
    s32 low;

    if (btlRageTimer[0] > 0 && *actor->record == 3) {
        AiTacticScripted(actor);
        return;
    }
    if (actor->status & 8) {
        do {
            actor->target = AiPickTarget(actor, 2, 1);
        } while (actor->target == actor->index);
        if (Random() < 0.5f) {
            BtlUnitSetState(actor, 0x85);
        } else {
            BtlUnitSetState(actor, 0x86);
        }
        return;
    }
    if (!(btlOptions.options & 0x10)) {
        BtlSchedActStart(actor);
        BtlUnitSetState(actor, 0x81);
        return;
    }
    low = btlOptions.options & 0xF;
    if (low == 0) {
        if (actor->behaviour == 0) {
            BtlSchedActStart(actor);
            BtlUnitSetState(actor, 0x81);
            return;
        }
        mode = actor->behaviour;
    } else {
        mode = low;
    }
    if (mode == 7) {
        switch (*actor->record) {
        case 1:
            mode = AiAnyEnemyOutranks(actor) != 0 ? 4 : 1;
            break;
        case 2:
            mode = 5;
            break;
        case 3:
            mode = 4;
            break;
        case 4:
            mode = AiAnyEnemyOutranks(actor) != 0 ? 5 : 6;
            break;
        case 5:
            mode = AiAnyEnemyOutranks(actor) != 0 ? 6 : 5;
            break;
        case 6:
            mode = AiAnyEnemyOutranks(actor) != 0 ? 2 : 1;
            break;
        case 7:
            mode = AiAnyEnemyOutranks(actor) != 0 ? 6 : 1;
            break;
        }
    }
    switch (mode) {
    case 2:
        AiTacticSupport(actor);
        break;
    case 3:
        AiTacticSaving(actor);
        break;
    case 4:
        AiTacticAllOut(actor);
        break;
    case 5:
        AiTacticHealer(actor);
        break;
    case 6:
        AiTacticOffense(actor);
        break;
    default:
        AiTacticBasic(actor);
        break;
    }
}
