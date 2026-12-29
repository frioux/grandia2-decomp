#include "common.h"

extern s32 thTexIsFullSize(u32 *);
extern s32 pvrIsPaletted(u32);

u32 thTexWidth(u32 *t) {
    u32 size = t[0xC / 4];

    if (thTexIsFullSize(t) != 0) {
        return size;
    }
    if (pvrIsPaletted(t[0]) != 0) {
        return size;
    }
    return size >> 1;
}

u32 thTexHeight(u32 *t) {
    u32 size = t[0x10 / 4];

    if (thTexIsFullSize(t) != 0) {
        return size;
    }
    if (pvrIsPaletted(t[0]) != 0) {
        return size;
    }
    return size >> 1;
}
