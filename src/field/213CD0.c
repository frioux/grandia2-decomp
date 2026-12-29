#include "common.h"

extern s32 *camScrTable;

u8 *CamScrTableEntry(s32 index) {
    s32 *base = camScrTable;
    s32 *table = base + base[0];
    s32 *p = table + 1;

    if (p[0] < index) {
        return 0;
    }
    if (index < 0) {
        return 0;
    }
    {
        s32 *e = &p[index];
        return (u8 *) base + e[1];
    }
}
