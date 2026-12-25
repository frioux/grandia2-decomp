#include "common.h"
#include "battle.h"

typedef struct {
    s32 flags;
    f32 unk4;
    u8 pad8[0xC];
    f32 unk14, unk18, unk1C, unk20, unk24;
    f32 unk28;
} Slot1217A0;

extern Slot1217A0 D_00164B98[];
extern s32 D_0016D74C;

s32 func_001217A0(s32 kind) {
    Slot1217A0 *slot = D_00164B98;
    s32 i = 0;
    while ((i < 16) && (slot->flags & 0x10000)) {
        i++;
        slot++;
    }
    if (i >= 16) {
        return -1;
    }
    slot->flags = kind | 0x10000;
    D_0016D74C++;
    slot->unk14 = slot->unk18 = slot->unk1C = slot->unk20 = slot->unk24 = 0.0f;
    slot->unk4 = 0.0f;
    slot->unk24 = 0.0f; /* stored twice: without it the stores are ordered otherwise */
    slot->unk28 = 1024.0f;
    return i;
}
