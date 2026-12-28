#include "common.h"

typedef struct  {
    u16 flags;
    u16 unk2;
    s32 money;
    u8 pad8[0x1C];
    s8 count[0x654];
} Pack1C57C0;
typedef struct  {
    u8 pad0[0x40];
    u32 price;
    u8 pad44[0xC];
} Item1C57C0;
extern Pack1C57C0 *D_0023A358;
extern Item1C57C0 *D_0023A368;
extern Pack1C57C0 *D_0023A3A8;

s32 func_001C57C0(u16 id, s32 all, s32 check) {
    Pack1C57C0 *pack = D_0023A358;
    Item1C57C0 *items = D_0023A368;
    Item1C57C0 *item;
    s32 money;
    if (id == 0) {
        return -1;
    }
    item = &items[id];
    item = items + id;
    item = (Item1C57C0 *) (((u8 *) items) + (id * (sizeof(Item1C57C0))));
    money = pack->money;
    if (money > 9999998) {
        return -1;
    }
    if (((item->price >> 1) + money) > 9999999) {
        return -1;
    }
    if (pack->count[id] == 0) {
        return -1;
    }
    if (check != 0) {
        if ((((item->price >> 1) * pack->count[id]) + money) > 9999999) {
            return -1;
        }
    }
    if (all == 0) {
        if (check != 0) {
            D_0023A3A8->money += (item->price * pack->count[id]) >> 1;
            pack->count[id] = 0;
        } else {
            D_0023A3A8->money += item->price >> 1;
            pack->count[id]--;
        }
        D_0023A3A8->flags |= 0x80;
    }
    return 0;
}
