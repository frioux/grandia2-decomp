/* score 910: the disc keeps a separate copy of the entry pointer for each field. */
#include "common.h"

typedef struct Menu {
    char *title;
    char **labels;
    s32 *flags;
    s32 count;
    s32 unk10;
    s32 box;
    s32 dx;
    s32 dy;
    u32 w;
    u32 h;
    s32 unk28;
    s32 type;
    s32 unk30;
    s32 unk34;
    s16 unk38;
    s16 unk3A;
    s32 unk3C[3];
} Menu;
extern Menu D_01144090[];
extern void func_00293EB8();

Menu *func_00294258(char *title, char **labels, s32 *flags, s32 count, u32 width, u32 height, s32 type, s32 attr) {
    u32 w;
    u32 h;
    u32 top;
    s32 i;
    top = height;
    for (i = 0x7F; (i >= 0) && (D_01144090[i].box != 0); i--) {
    }
    w = width;
    h = height;
    D_01144090[i].type = type;
    D_01144090[i].title = title;
    D_01144090[i].flags = flags;
    D_01144090[i].labels = labels;
    D_01144090[i].count = count;
    D_01144090[i].unk10 = 0;
    D_01144090[i].unk30 = 0;
    func_00293EB8(&w, &h, &top, &D_01144090[i], 0);
    D_01144090[i].dx = 0;
    D_01144090[i].dy = 0;
    D_01144090[i].w = w;
    D_01144090[i].h = h;
    do {
        D_01144090[i].box = -1;
    }
    while (0);
    D_01144090[i].unk28 = 1;
    D_01144090[i].unk34 = attr;
    D_01144090[i].unk38 = 0;
    return &D_01144090[i];
}
