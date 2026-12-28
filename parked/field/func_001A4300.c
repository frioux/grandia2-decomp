/* PARKED at score 30: the list pointer and the item pointer are loaded in the
 * other order before the clearing call. */
#include "common.h"

typedef struct  {
    u8 pad0[0x3A];
    u8 category;
    u8 pad3B[9];
    u32 effect;
    u8 pad48[8];
} Item;
extern u8 *D_0023A358;
extern Item *mapModelTable;
extern s32 *D_00237398[];
extern s32 D_002468A8[6];

void func_001A4300(s32 flag) {
    u8 *save = D_0023A358;
    Item *item = mapModelTable;
    s8 *held;
    s32 i;
    D_002468A8[0] = (D_002468A8[1] = (D_002468A8[2] = (D_002468A8[3] = (D_002468A8[4] = (D_002468A8[5] = 0)))));
((s32 (*)(void *, s32, s32)) *((s32 *) 0x10199C))
(D_00237398[0], 0, 0x1800);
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
                                    D_00237398[0][(D_002468A8[3]++) + 0x300] = i;
                                } else {
                                    D_00237398[0][(D_002468A8[4]++) + 0x400] = i;
                                }
                            } else {
                                D_00237398[0][(D_002468A8[2]++) + 0x200] = i;
                            }
                        } else {
                            D_00237398[0][(D_002468A8[1]++) + 0x100] = i;
                        }
                    } else {
                        D_00237398[0][D_002468A8[0]++] = i;
                    }
                } else {
                    D_00237398[0][(D_002468A8[5]++) + 0x500] = i;
                }
            } else {
                u32 effect = item->effect;
                if ((effect != 0xFFFFFFFF) && ((((u8 *) mapModelTable)[effect] >> (flag - 1)) & 1)) {
                    switch ((s8) (item->category - 4)) {
                        case 0:
                            D_00237398[0][D_002468A8[0]++] = i;
                            break;
                        case 1:
                            D_00237398[0][(D_002468A8[1]++) + 0x100] = i;
                            break;
                        case 2:
                            D_00237398[0][(D_002468A8[2]++) + 0x200] = i;
                            break;
                        case 3:
                            D_00237398[0][(D_002468A8[3]++) + 0x300] = i;
                            break;
                        case 4:
                            D_00237398[0][(D_002468A8[4]++) + 0x400] = i;
                            break;
                        case 5:
                            D_00237398[0][(D_002468A8[5]++) + 0x500] = i;
                            break;
                    }
                }
            }
        }
    }
}
