#include "common.h"

extern s32 gMenuLabelTexts[];
extern void *gMenuTextTexList;

void TextDrawSjisProportional(s32 id, void **out, s32 arg2, s32 arg3);

void MenuDrawLabel(s32 index, s32 arg1) {
    TextDrawSjisProportional(gMenuLabelTexts[index], &gMenuTextTexList, arg1, 0x100);
}

typedef struct  {
    u8 pad0[0x3A];
    u8 category;
    u8 pad3B[9];
    u32 effect;
    u8 pad48[8];
} Item;
extern u8 *gSaveData;
extern Item *gItemTable;
extern s32 *gMenuEntryLists;
extern s32 gMenuEntryListCounts[6];

void MenuBuildItemLists(s32 flag) {
    u8 *save = gSaveData;
    Item *item = gItemTable;
    s8 *held;
    s32 i;
    gMenuEntryListCounts[0] = (gMenuEntryListCounts[1] = (gMenuEntryListCounts[2] = (gMenuEntryListCounts[3] = (gMenuEntryListCounts[4] = (gMenuEntryListCounts[5] = 0)))));
((s32 (*)(void *, s32, s32)) *((s32 *) 0x10199C))(gMenuEntryLists, 0, 0x1800);
    held = ((s8 *) save) + 0x24;
    for (i = 1; i < 0x320; i++) {
        item++;
        if (held[i] != 0) {
            if (flag == 0) {
                if (i >= 0x65) {
                    if (i >= 0xC9) {
                        if (i >= 0x12D) {
                            if (i >= 0x1F5) {
                                if (i < 0x2BD) {
                                    gMenuEntryLists[(gMenuEntryListCounts[3]++) + 0x300] = i;
                                } else {
                                    gMenuEntryLists[(gMenuEntryListCounts[4]++) + 0x400] = i;
                                }
                            } else {
                                gMenuEntryLists[(gMenuEntryListCounts[2]++) + 0x200] = i;
                            }
                        } else {
                            gMenuEntryLists[(gMenuEntryListCounts[1]++) + 0x100] = i;
                        }
                    } else {
                        gMenuEntryLists[gMenuEntryListCounts[0]++] = i;
                    }
                } else {
                    gMenuEntryLists[(gMenuEntryListCounts[5]++) + 0x500] = i;
                }
            } else {
                u32 effect = item->effect;
                if ((effect != 0xFFFFFFFF) && ((((u8 *) gItemTable)[effect] >> (flag - 1)) & 1)) {
                    switch ((s8) (item->category - 4)) {
                        case 0:
                            gMenuEntryLists[gMenuEntryListCounts[0]++] = i;
                            break;
                        case 1:
                            gMenuEntryLists[(gMenuEntryListCounts[1]++) + 0x100] = i;
                            break;
                        case 2:
                            gMenuEntryLists[(gMenuEntryListCounts[2]++) + 0x200] = i;
                            break;
                        case 3:
                            gMenuEntryLists[(gMenuEntryListCounts[3]++) + 0x300] = i;
                            break;
                        case 4:
                            gMenuEntryLists[(gMenuEntryListCounts[4]++) + 0x400] = i;
                            break;
                        case 5:
                            gMenuEntryLists[(gMenuEntryListCounts[5]++) + 0x500] = i;
                            break;
                    }
                }
            }
        }
    }
}
