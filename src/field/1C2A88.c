#include "common.h"
#include "field_draw.h"
#include "field_shop.h"
#include "slots.h"

typedef struct {
    u8 unk0[0x3A];
    s8 type;
    u8 unk3B[5];
    s32 unk40;
    u8 unk44[0xC];
} Item;

typedef struct {
    u8 unk0[0x24];
    s8 count[0x400];
} SaveItems;
#define sysMemset (((void *(**)(void *, s32, s32))memsetSlot)[0])
extern SaveItems *gSaveData;
extern Item *mapModelTable;
extern s32 (*gMenuItemLists)[0x100];

/* sorts the items held into the five lists of the screen */
void ShopBuildSellLists(void) {
    SaveItems *save;
    Item *item;
    s8 *count;
    s32 i;

    save = gSaveData;
    item = mapModelTable;
    gMenuItemListCounts[4] = 0;
    gMenuItemListCounts[3] = 0;
    gMenuItemListCounts[2] = 0;
    gMenuItemListCounts[1] = 0;
    gMenuItemListCounts[0] = 0;
    sysMemset(gMenuItemLists, 0, 0x1400);
    count = save->count;
    for (i = 0; i < 0x320; i++, item++) {
        if (count[i] != 0 && item->unk40 != 0 && i >= 0x65) {
            if (i < 0xC9) {
                gMenuItemLists[0][gMenuItemListCounts[0]++] = i;
            } else if (i < 0x12D) {
                gMenuItemLists[1][gMenuItemListCounts[1]++] = i;
            } else if (i < 0x1F5) {
                gMenuItemLists[2][gMenuItemListCounts[2]++] = i;
            } else if (i < 0x2BD) {
                gMenuItemLists[3][gMenuItemListCounts[3]++] = i;
            } else if (item->type == 8) {
                gMenuItemLists[4][gMenuItemListCounts[4]++] = i;
            }
        }
    }
}
