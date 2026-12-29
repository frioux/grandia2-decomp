#include "common.h"

extern s16 PartyGetCount(void);
extern void *PartyMemberGet(s32);

typedef struct {
    u8 pad0[2];
    s16 id;
} PartyMember;

/* whether the character is in the party */
s32 PartyHasMember(s32 id) {
    s16 count = PartyGetCount();
    s32 i;

    for (i = 0; i < count; i++) {
        PartyMember *member = PartyMemberGet(i);

        if (member != 0 && member->id == id) {
            return 1;
        }
    }
    return 0;
}

typedef struct {
    u8 pad0[8];
    s32 unk8;
    u8 padC[0xC];
    s32 unk18;
} Animation;

typedef struct {
    u8 pad0[8];
    f32 x;
    f32 y;
    f32 z;
    u8 pad14[0x28];
    Animation *animation;
    u8 pad40[0x24];
    s32 buffer;
} Model;

typedef struct {
    u8 pad0[0x24];
    Model *model;
} Slot;

typedef struct {
    u8 data[0x48];
} Area;

extern Area gFieldPartyModelPools[];
extern s32 gFieldPartyTexBuffer;
extern s32 gFieldPartyTexSize;
extern void MdlPoolSelect(Area *);
extern s32 FieldPartyModelSlotFind(s32);
extern void FieldPartyModelsRelease(void);
extern s32 PartyAddMember(s32);
extern void FieldPartyRemove(s32);
extern Slot *PartyGetMemberById(s32);
extern void TexChunksLoadFree(s32, s32);
extern s32 TexListCreate(s32);

/* swaps the party member shown in place of another, keeping its position */
s32 PartySwapMember(s32 from, s32 to) {
    Slot *slot = PartyGetMemberById(from);

    if (slot == 0) {
        return 0;
    }
    {
        Model *model = slot->model;
        f32 z;
        f32 x;
        f32 y;
        Model *next;
        s32 buffer;

        x = model->x;
        y = model->y;
        z = model->z;
        FieldPartyRemove(from);
        FieldPartyModelsRelease();
        PartyAddMember(to);
        TexChunksLoadFree(gFieldPartyTexBuffer, gFieldPartyTexSize);
        slot = PartyGetMemberById(to);
        MdlPoolSelect(&gFieldPartyModelPools[FieldPartyModelSlotFind(to)]);
        next = slot->model;
        buffer = TexListCreate(next->animation->unk18);
        next->buffer = buffer;
        next->animation->unk8 = buffer;
        next->x = x;
        next->y = y;
        next->z = z;
    }
    return 0;
}

typedef struct {
    s8 kind;
    s8 used;
    u8 pad2;
    s8 count;
    u8 pad4[0x18];
} Entry;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec;

typedef struct {
    u8 pad0[8];
    Vec position;
} PartyModel;

typedef struct {
    u8 pad0[2];
    s16 id;
    u8 pad4[0x20];
    PartyModel *model;
} Member;

typedef struct {
    u8 pad0[2];
    s16 count;
    Member *members[16];
    s32 unk44;
} Party;

extern Entry gFieldPartyModelSlots[];
extern Party gParty;
extern s32 gPartyOrderKeys[];
extern s32 D_0023A88C;
extern s32 FieldPartyModelAdd(s32);
extern Vec *ChrTrailGet(s32, s32);

s32 PartyAddMember(s32 id) {
    s32 result = PartyHasMember(id);
    s32 index;
    Member *member;
    s32 count;
    s32 key;
    s32 i;
    s32 j;
    Vec *at;

    if (result != 0) {
        return result;
    }
    index = FieldPartyModelSlotFind(id);
    if (index == -1) {
        if (FieldPartyModelAdd(id) == 0) {
            return 0;
        }
    } else {
        Entry *entry = &gFieldPartyModelSlots[index];

        if (entry->count == 0) {
            entry->count = 1;
        }
    }
    member = (Member *)PartyGetMemberById(id);
    count = gParty.count;
    if (count >= 4) {
        return 0;
    }
    key = gPartyOrderKeys[member->id];
    for (i = 0; i < count; i++) {
        if (key < gPartyOrderKeys[((Member *)PartyMemberGet(i))->id]) {
            for (j = count - 1; j >= i; j--) {
                gParty.members[j + 1] = gParty.members[j];
            }
            gParty.members[i] = member;
            gParty.count++;
            return 0;
        }
    }
    gParty.members[count] = member;
    gParty.count++;
    D_0023A88C = 0;
    at = ChrTrailGet(gParty.unk44, 0);
    {
        PartyModel *model = member->model;

        model->position.x = at->x;
        model->position.y = at->y;
        model->position.z = at->z;
    }
    return 0;
}
