#include "common.h"

s32 pvrIsPaletted(u32 arg0) {
    s32 temp_a0;

    temp_a0 = (arg0 >> 0x10) & 0x7F00;
    if ((temp_a0 == 0x500) || (temp_a0 == 0x600) || (temp_a0 == 0x700) || (temp_a0 == 0x800)) {
        return 1;
    }
    return 0;
}

u32 thTexDataSize(void *arg0) {
    u16 temp_t1;
    u32 temp_a1;
    u32 temp_a2;
    u32 temp_v1;
    u32 var_a3;
    var_a3 = 0;
    temp_t1 = *((u16 *) (((u8 *) arg0) + 2));
    temp_a1 = temp_t1 & 0xFF;
    temp_a2 = (*((s32 *) (((u8 *) arg0) + 0xC))) * (*((s32 *) (((u8 *) arg0) + 0x10)));
    switch (temp_a1) {
        case 0:
        case 1:
        case 2:
        case 4:
        case 5:
            var_a3 = temp_a2 * 2;
            break;
        case 6:
            var_a3 = temp_a2 * 4;
            break;
        case 3:
            if (temp_a1) {
            var_a3 = temp_a2;
            break;
        } else {
            var_a3 = temp_a2;
            break;
        }
    }
    temp_v1 = temp_t1 & 0x7F00;
    switch (temp_v1) {
        case 0x500:
            var_a3 = temp_a2 >> 1;
            break;
        case 0x600:
            var_a3 = temp_a2 >> 1;
            break;
        case 0x700:
        case 0x800:
            var_a3 = temp_a2;
            break;
    }
    if ((*((s32 *) (((u8 *) arg0) + 0x18))) & 8) {
        var_a3 = (temp_a2 >> 2) + 0x800;
    }
    return var_a3;
}

typedef struct {
    u32 id;
    u8 pad[0x40];
} T;
extern T *njTexMemList;
extern u32 njTexMemCount;
extern u8 thTexCodebooks[][0x800];

u8 *thTexCodebookFind(u32 id) {
    u32 i;

    if (njTexMemList == 0) {
        return 0;
    }
    for (i = 0; i < njTexMemCount; i++) {
        if (njTexMemList[i].id == id) {
            return thTexCodebooks[i];
        }
    }
    return 0;
}
