#include "common.h"

typedef struct {
    u8 unk0[0x44];
    u32 unk44;
    u32 unk48;
    u8 unk4C[4];
} Item;

typedef struct {
    s32 unk0;
    u8 unk4[0x20];
    u8 count[0x400];
} SaveItems;
extern s32 D_0023A3A4;
extern SaveItems *gSaveData;
extern Item *mapModelTable;
extern s8 gDebugEnabled;
extern s32 func_002068D8(void);

void DebugGiveAllItems(void) {
    SaveItems *save = gSaveData;
    Item *item = mapModelTable;
    s32 i;

    if (!(D_0023A3A4 & 1) && gDebugEnabled == 1 && func_002068D8() != 0) {
        item++;
        i = 1;
        do {
            do {
                if (item->unk44 != 0xFFFFFFFF || item->unk48 != item->unk44) {
                    if ((u32)(i - 0x2C3) > 1) {
                        save->count[i] = 10;
                    }
                } else {
                    save->count[i] = 0;
                }
                item++;
            } while (0);
            i++;
        } while (i < 800);
        save->unk0 = 0;
    }
}
