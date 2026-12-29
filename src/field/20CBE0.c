#include "common.h"
#include "slots.h"

extern void MdlPoolSelect(s32 *);
extern void MdlPoolLayout(s32, s32);
extern void FieldPartyShownFree(s8);
extern void *PartyGetMemberById(s8);
extern s32 gFieldPartyModelPools;
extern s8 gFieldPartyModelSlots;

void FieldPartyModelsRelease(void) {
    s32 *var_s1;
    s32 *var_s2;
    s8 temp_s0;
    var_s1 = &gFieldPartyModelSlots;
    var_s2 = &gFieldPartyModelPools;
    do {
        if (((*((s8 *) (((u8 *) var_s1) + 1))) != 0) && ((*((s8 *) (((u8 *) var_s1) + 3))) == 0)) {
            temp_s0 = *((s8 *) (((u8 *) var_s1) + 0));
            njReleaseTexture(*((s32 *) (((u8 *) (*((void **) (((u8 *) PartyGetMemberById(temp_s0)) + 0x24)))) + 0x64)));
            *((s32 *) (((u8 *) var_s1) + 8)) = (s32) (*((s32 *) (((u8 *) var_s1) + 4)));
            *((s32 *) (((u8 *) var_s1) + 0x14)) = (s32) (*((s32 *) (((u8 *) var_s1) + 0x10)));
            *((s8 *) (((u8 *) var_s1) + 1)) = 0;
            *((s8 *) (((u8 *) var_s1) + 0)) = 0;
            *((s8 *) (((u8 *) var_s1) + 3)) = 0;
            MdlPoolSelect(var_s2);
            FieldPartyShownFree(temp_s0);
            MdlPoolLayout(*((s32 *) (((u8 *) var_s1) + 0x10)), *((s32 *) (((u8 *) var_s1) + 0x18)));
        }
        var_s1 += 7;
        var_s2 += 18;
    }
    while (((s32) var_s1) < ((s32) ((&gFieldPartyModelSlots) + 0x8C)));
}

typedef struct {
    u8 pad0[8];
    u16 flags;
} Shown;

extern s32 FieldPartyModelSlotFind(s32);
extern s32 FieldPartyModelSlotChoose(s32);
extern Shown *FieldPartyShownAlloc(void);
extern s32 FieldPartyModelLoad(s32, s32, s32);
extern void PartyMemberInit(Shown *, s32);

s32 FieldPartyModelAdd(s32 id) {
    if (FieldPartyModelSlotFind(id) == -1) {
        Shown *shown;
        s32 index = FieldPartyModelSlotChoose(id);

        if (index == -1) {
            return 0;
        }
        shown = FieldPartyShownAlloc();
        PartyMemberInit(shown, FieldPartyModelLoad(0, id, index));
        if (index == 0) {
            shown->flags |= 0x800;
        }
    }
    return 1;
}


s32 FieldPartyModelAddDeferred(s32 id) {
    if (FieldPartyModelSlotFind(id) == -1) {
        Shown *shown;
        s32 index = FieldPartyModelSlotChoose(id);

        if (index == -1) {
            return 0;
        }
        shown = FieldPartyShownAlloc();
        PartyMemberInit(shown, FieldPartyModelLoad(1, id, index));
        if (index == 0) {
            shown->flags |= 0x800;
        }
    }
    return 1;
}
