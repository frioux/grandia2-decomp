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
extern Menu dbgMenus[];
extern void dbgMenuMeasure();

Menu *dbgMenuAlloc(char *title, char **labels, s32 *flags, s32 count, u32 width, u32 height, s32 type, s32 attr) {
    u32 w;
    u32 h;
    u32 top;
    s32 i;
    top = height;
    for (i = 0x7F; (i >= 0) && (dbgMenus[i].box != 0); i--) {
    }
    w = width;
    h = height;
    dbgMenus[i].type = type;
    dbgMenus[i].title = title;
    dbgMenus[i].flags = flags;
    dbgMenus[i].labels = labels;
    dbgMenus[i].count = count;
    dbgMenus[i].unk10 = 0;
    dbgMenus[i].unk30 = 0;
    dbgMenuMeasure(&w, &h, &top, &dbgMenus[i], 0);
    dbgMenus[i].dx = 0;
    dbgMenus[i].dy = 0;
    dbgMenus[i].w = w;
    dbgMenus[i].h = h;
    do {
        dbgMenus[i].box = -1;
    }
    while (0);
    dbgMenus[i].unk28 = 1;
    dbgMenus[i].unk34 = attr;
    dbgMenus[i].unk38 = 0;
    return &dbgMenus[i];
}
