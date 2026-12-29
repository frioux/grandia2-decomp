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
extern Pack1C57C0 *gSaveData;
extern Item1C57C0 *mapModelTable;
extern Pack1C57C0 *gMenuPartyChanges;

s32 ShopSell(s32 id, s32 all, s32 check) {
    Pack1C57C0 *pack = gSaveData;
    Item1C57C0 *item = mapModelTable;
    s32 money;

    if (id == 0) {
        return -1;
    }
    item += id;
    money = pack->money;
    if (money > 9999998) {
        return -1;
    }
    if (money + (item->price >> 1) > 9999999) {
        return -1;
    }
    if (pack->count[id] == 0) {
        return -1;
    }
    if (check != 0) {
        if ((item->price >> 1) * pack->count[id] + money > 9999999) {
            return -1;
        }
    }
    if (all == 0) {
        if (check != 0) {
            gMenuPartyChanges->money += (item->price * pack->count[id]) >> 1;
            pack->count[id] = 0;
        } else {
            gMenuPartyChanges->money += item->price >> 1;
            pack->count[id]--;
        }
        gMenuPartyChanges->flags |= 0x80;
    }
    return 0;
}
