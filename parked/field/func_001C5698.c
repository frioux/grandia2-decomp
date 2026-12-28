/* Score 920: 1 instructions longer than the disc. */
#include "common.h"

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

extern Pack1C5698 *D_0023A358;
extern Item1C5698 *D_0023A368;
extern s32 (*D_00246C0C)[0x100];
extern Pack1C5698 *D_0023A3A8;

/* buy a number of a shop's item, or only ask how many the party has */
s32 func_001C5698(s32 shop, s32 slot, s32 ask, s32 number) {
    Pack1C5698 copy;
    Pack1C5698 *pack = D_0023A358;
    Item1C5698 *items = D_0023A368;
    u32 cost;

    (*(void (**)(Pack1C5698 *, Pack1C5698 *, s32))0x1019A0)(&copy, pack, sizeof(Pack1C5698));
    cost = items[D_00246C0C[shop][slot]].price * number;
    if (pack->money >= cost) {
        if (copy.count[D_00246C0C[shop][slot]] + number < 100) {
            if (ask == 0) {
                D_0023A3A8->money -= cost;
                pack->count[D_00246C0C[shop][slot]] += number;
                D_0023A3A8->flags |= 0x80;
            }
            return pack->count[D_00246C0C[shop][slot]];
        }
    }
    return -1;
}
