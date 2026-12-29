#include "common.h"
#include "slots.h"

extern void *PartyGetMemberById();
typedef struct {
    s8 kind;
    s8 used;
    u8 pad2[0x1A];
} Entry;
extern Entry gFieldPartyModelSlots[];

typedef struct {
    u8 pad0[0x24];
    void *unk24;
} S20BAA8_temp_v0;

void FieldPartyModelRelease(s32 arg0) {
    s32 *var_a0;
    S20BAA8_temp_v0 *temp_v0;
    temp_v0 = PartyGetMemberById();
    if (temp_v0 != 0) {
        njReleaseTexture(*((s32 *) (((u8 *) (temp_v0->unk24)) + 0x64)));
        var_a0 = (s32 *)gFieldPartyModelSlots;
        do {
            if (((*((s8 *) (((u8 *) var_a0) + 1))) != 0) && ((*((s8 *) (((u8 *) var_a0) + 0))) == arg0)) {
                *((s32 *) (((u8 *) var_a0) + 8)) = (s32) (*((s32 *) (((u8 *) var_a0) + 4)));
                *((s32 *) (((u8 *) var_a0) + 0x14)) = (s32) (*((s32 *) (((u8 *) var_a0) + 0x10)));
                *((s8 *) (((u8 *) var_a0) + 1)) = 0;
                *((s8 *) (((u8 *) var_a0) + 2)) = 0;
                *((s8 *) (((u8 *) var_a0) + 0)) = 0;
                *((s8 *) (((u8 *) var_a0) + 3)) = 0;
            }
            var_a0 += 7;
        }
        while (((s32) var_a0) < ((s32) ((s8 *)gFieldPartyModelSlots + 0x8C)));
    }
}

s32 FieldPartyModelSlotFind(s32 kind) {
    s32 i;

    for (i = 0; i < 5; i++) {
        if (gFieldPartyModelSlots[i].used != 0 && gFieldPartyModelSlots[i].kind == kind) {
            return i;
        }
    }
    return -1;
}

s32 FieldPartyModelSlotChoose(s32 kind) {
    s32 i;

    if (kind == 1) {
        return 0;
    }
    if (kind == 2) {
        return 1;
    }
    for (i = 2; i < 5; i++) {
        if (gFieldPartyModelSlots[i].used != 1) {
            return i;
        }
    }
    return -1;
}
