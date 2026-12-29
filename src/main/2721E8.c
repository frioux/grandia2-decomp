#include "common.h"

extern s32 njTexShadingMode;
extern s32 njMipmapAdjustValue;
extern s32 thTexBufferCount;
extern s32 thTexManCount;
extern s32 njTexFilterMode;
extern s32 njTexClamp;
extern s32 njTexFlip;
extern s32 D_002E8470;
extern s32 njSuperSample;

void thTexStateReset(void) {
    thTexBufferCount = 0;
    thTexManCount = 0;
    njTexFilterMode = 0;
    njTexClamp = 0;
    njTexFlip = 0;
    D_002E8470 = 0;
    njTexShadingMode = 2;
    njMipmapAdjustValue = 4;
    njSuperSample = 0;
}

static __inline__ s32 bit(u32 x) { return x != 0; }
#define BIT(x) bit(x)

s32 thCnkSetTextureAttr(u16 flags, s32 mode) {
    s32 v;

    if (flags & 0x8000) {
        v = (flags & 0x4000) ? 3 : 2;
    } else {
        v = BIT(flags & 0x4000);
    }
    njTexFlip = v;
    if (flags & 0x2000) {
        v = (flags & 0x1000) ? 3 : 2;
    } else {
        v = BIT(flags & 0x1000);
    }
    njMipmapAdjustValue = (flags >> 8) & 0xF;
    njTexClamp = v;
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

        njTexFilterMode = v;
        v = bit13 != 0;
        njSuperSample = v;
    }
    return 1;
}
