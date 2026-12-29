#include "common.h"

extern s16 func_001CBB58(void);
extern s32 func_001CEE38(s32);

typedef struct {
    u8 pad0[0x2];
    s16 unk2;
} S20CDE0_temp_v0_2;

s32 func_0020CDE0(s32 arg0) {
    s16 temp_v0;
    S20CDE0_temp_v0_2 *temp_v0_2;
    s32 var_s0;
    s32 var_v0;
    var_s0 = 0;
    temp_v0 = func_001CBB58();
    do {
        if (temp_v0 > 0) {
            loop_2:
            temp_v0_2 = func_001CEE38(var_s0);
            var_s0 += 1;
            if (temp_v0_2 != 0) {
                if ((temp_v0_2->unk2) == arg0) {
                    return 1;
                }
                var_v0 = var_s0 < temp_v0;
                goto block_6;
            }
            var_v0 = var_s0 < temp_v0;
            block_6:
            if (var_v0 == 0) {
                return 0;
            }
            goto loop_2;
        }
    }
    while (0);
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

extern Area D_00239F20[];
extern s32 D_00248724;
extern s32 D_00248728;
extern void func_002093F8(Area *);
extern s32 func_0020BB40(s32);
extern void func_0020CBE0(void);
extern s32 func_0020CF50(s32);
extern void func_0020D130(s32);
extern Slot *func_0020D248(s32);
extern void func_00234088(s32, s32);
extern s32 func_00234278(s32);

/* swaps the party member shown in place of another, keeping its position */
s32 func_0020CE58(s32 from, s32 to) {
    Slot *slot = func_0020D248(from);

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
        func_0020D130(from);
        func_0020CBE0();
        func_0020CF50(to);
        func_00234088(D_00248724, D_00248728);
        slot = func_0020D248(to);
        func_002093F8(&D_00239F20[func_0020BB40(to)]);
        next = slot->model;
        buffer = func_00234278(next->animation->unk18);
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

extern Entry D_00248580[];
extern Party D_00239840;
extern s32 D_0023A890[];
extern s32 D_0023A88C;
extern s32 func_0020CCB0(s32);
extern Vec *func_001CF4E8(s32, s32);

s32 func_0020CF50(s32 id) {
    s32 result = func_0020CDE0(id);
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
    index = func_0020BB40(id);
    if (index == -1) {
        if (func_0020CCB0(id) == 0) {
            return 0;
        }
    } else {
        Entry *entry = &D_00248580[index];

        if (entry->count == 0) {
            entry->count = 1;
        }
    }
    member = (Member *)func_0020D248(id);
    count = D_00239840.count;
    if (count >= 4) {
        return 0;
    }
    key = D_0023A890[member->id];
    for (i = 0; i < count; i++) {
        if (key < D_0023A890[((Member *)func_001CEE38(i))->id]) {
            for (j = count - 1; j >= i; j--) {
                D_00239840.members[j + 1] = D_00239840.members[j];
            }
            D_00239840.members[i] = member;
            D_00239840.count++;
            return 0;
        }
    }
    D_00239840.members[count] = member;
    D_00239840.count++;
    D_0023A88C = 0;
    at = func_001CF4E8(D_00239840.unk44, 0);
    {
        PartyModel *model = member->model;

        model->position.x = at->x;
        model->position.y = at->y;
        model->position.z = at->z;
    }
    return 0;
}
