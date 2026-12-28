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
extern SaveItems *D_0023A358;
extern Item *mapModelTable;
extern s32 (*D_00246C0C)[0x100];

/* sorts the items held into the five lists of the screen */
void func_001C2A88(void) {
    SaveItems *save;
    Item *item;
    s8 *count;
    s32 i;

    save = D_0023A358;
    item = mapModelTable;
    D_00246BF8[4] = 0;
    D_00246BF8[3] = 0;
    D_00246BF8[2] = 0;
    D_00246BF8[1] = 0;
    D_00246BF8[0] = 0;
    sysMemset(D_00246C0C, 0, 0x1400);
    count = save->count;
    for (i = 0; i < 0x320; i++, item++) {
        if (count[i] != 0 && item->unk40 != 0 && i >= 0x65) {
            if (i < 0xC9) {
                D_00246C0C[0][D_00246BF8[0]++] = i;
            } else if (i < 0x12D) {
                D_00246C0C[1][D_00246BF8[1]++] = i;
            } else if (i < 0x1F5) {
                D_00246C0C[2][D_00246BF8[2]++] = i;
            } else if (i < 0x2BD) {
                D_00246C0C[3][D_00246BF8[3]++] = i;
            } else if (item->type == 8) {
                D_00246C0C[4][D_00246BF8[4]++] = i;
            }
        }
    }
}
