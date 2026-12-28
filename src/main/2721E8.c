#include "common.h"

extern s32 D_002E8474;
extern s32 D_002E8478;
extern s32 mapModelCount;
extern s32 D_002E8480;
extern s32 D_002E8464;
extern s32 D_002E8468;
extern s32 D_002E846C;
extern s32 D_002E8470;
extern s32 D_002E847C;

void func_002721E8(void) {
    mapModelCount = 0;
    D_002E8480 = 0;
    D_002E8464 = 0;
    D_002E8468 = 0;
    D_002E846C = 0;
    D_002E8470 = 0;
    D_002E8474 = 2;
    D_002E8478 = 4;
    D_002E847C = 0;
}

static __inline__ s32 bit(u32 x) { return x != 0; }
#define BIT(x) bit(x)

s32 func_00272240(u16 flags, s32 mode) {
    s32 v;

    if (flags & 0x8000) {
        v = (flags & 0x4000) ? 3 : 2;
    } else {
        v = BIT(flags & 0x4000);
    }
    D_002E846C = v;
    if (flags & 0x2000) {
        v = (flags & 0x1000) ? 3 : 2;
    } else {
        v = BIT(flags & 0x1000);
    }
    D_002E8478 = (flags >> 8) & 0xF;
    D_002E8468 = v;
    switch (mode & 0xC000) {
    case 0:
        v = 0;
        break;
    case 0x4000:
        v = 1;
        break;
    case 0x8000:
    case 0xC000:
        v = 2;
        break;
    }
    {
        u32 bit13 = mode & 0x2000;

        D_002E8464 = v;
        v = bit13 != 0;
        D_002E847C = v;
    }
    return 1;
}
