#include "common.h"
#include "battle.h"
#include "btl_actor.h"

typedef struct {
    s32 flags;
    f32 unk4;
    u8 pad8[0xC];
    f32 unk14, unk18, unk1C, unk20, unk24;
    f32 unk28;
} Slot1217A0;

extern Slot1217A0 btlLightSlots[];
extern s32 btlLightSlotCount;

s32 EnvLightAlloc(s32 kind) {
    Slot1217A0 *slot = btlLightSlots;
    s32 i = 0;
    while ((i < 16) && (slot->flags & 0x10000)) {
        i++;
        slot++;
    }
    if (i >= 16) {
        return -1;
    }
    slot->flags = kind | 0x10000;
    btlLightSlotCount++;
    slot->unk14 = slot->unk18 = slot->unk1C = slot->unk20 = slot->unk24 = 0.0f;
    slot->unk4 = 0.0f;
    slot->unk24 = 0.0f; /* stored twice: without it the stores are ordered otherwise */
    slot->unk28 = 1024.0f;
    return i;
}
