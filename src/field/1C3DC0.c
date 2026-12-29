#include "common.h"

extern s32 gMenuItemListCounts[];
extern s32 *gMenuItemLists;
extern void MenuDrawItemName(s32 handle, s32 n);

void ShopDrawItemNames(s32 first, s32 group) {
    s32 i;
    s32 end;
    s32 n;

    if (group != 5) {
        end = gMenuItemListCounts[group];
        if (end >= first + 6) {
            end = first + 6;
        }
        n = 0;
        for (i = first; i < end; i++) {
            MenuDrawItemName(gMenuItemLists[group * 0x100 + i], 3 + n++);
        }
    }
}
