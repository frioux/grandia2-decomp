#include "common.h"
#include "slots.h"

extern void func_001C39D8();
extern void func_001C3E78();
extern void func_001C4148(s32);
extern void func_001C5308(void *, s32);
extern s32 D_00246BE8;
extern void func_001C4298(s32);
extern s32 func_001C43D8();
extern s32 D_246BC8;

void func_001C55C8(s32 arg0) {
    u8 sp[32];
    s32 temp_s1;
    temp_s1 = D_00246BE8;
    func_001C3E78();
    func_001C39D8();
    if (arg0 != 0) {
        func_001C5308(sp, 1);
    } else {
        func_001C5308(sp, 0);
    }
    func_001C4148(temp_s1);
}

s32 func_001C5630(void) {
    u8 sp[32];
    unsigned int temp_s0;
    u8 *new_var;
    s32 temp_s1;
    new_var = (u8 *) (&D_246BC8);
    temp_s1 = new_var + 0x20;
    temp_s0 = *((s32 *) temp_s1);
    temp_s1 = *((s32 *) (((u8 *) (&D_246BC8)) + 0x28));
    func_001C3E78();
    func_001C39D8();
    func_001C5308(sp, 1);
    func_001C4148(temp_s0);
    func_001C4298(temp_s1);
    return func_001C43D8();
}

typedef struct {
    u16 flags;
    u16 unk2;
    u32 money;
    u8 pad8[0x1C];
    s8 count[0x654];
} Pack1C5698;

typedef struct {
    u8 pad0[0x40];
    s32 price;
    u8 pad44[0xC];
} Item1C5698;

extern Pack1C5698 *gSaveData;
extern Item1C5698 *mapModelTable;
extern s32 *gMenuItemLists;
extern Pack1C5698 *D_0023A3A8;

/* buy a number of a shop's item, or only ask how many the party has */
s32 func_001C5698(s32 shop, s32 slot, s32 ask, s32 number) {
    Pack1C5698 copy;
    Pack1C5698 *pack = gSaveData;
    Item1C5698 *items = mapModelTable;
    u32 cost;
    s32 index;

    (*(s32 (**)(Pack1C5698 *, Pack1C5698 *, s32))memcpySlot)(&copy, pack, sizeof(Pack1C5698));
    index = (shop << 8) + slot;
    items += gMenuItemLists[index];
    cost = items->price * number;
    if (pack->money < cost || copy.count[gMenuItemLists[index]] + number >= 100) {
        return -1;
    }
    if (ask == 0) {
        D_0023A3A8->money -= cost;
        pack->count[gMenuItemLists[index]] += number;
        D_0023A3A8->flags |= 0x80;
    }
    return pack->count[gMenuItemLists[index]];
}
