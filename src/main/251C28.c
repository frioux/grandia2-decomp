#include "common.h"

void sysPutPixel16(u8 *base, s32 column, s32 row, s16 value) {
    *(s16 *)(base + (row << 11) + (column << 1)) = value;
}

typedef struct {
    s32 unk0, unk4;
} W;
typedef struct {
    s32 v[7];
} R;
extern W *sysTextFont;
extern s32 sysTextImage;
extern u8 sysTextTexlist[];
extern void sysFill32(s32, u32, s32);
extern void sysDrawFontChar(s32, s32, s16, s16, s16);
extern void njSetTexture(u8 *);
extern void njReLoadRectangleTexturePartNum(s32, s32, s32, R *);

void sysDrawFontString(u8 *s, s32 x, s32 y) {
    s32 i = 0;
    R r;

    sysTextFont->unk4 = 4;
    sysFill32(sysTextImage, 0x80008000, 0x40000);
    while (*s != 0) {
        s32 c = *s++ << 8;

        c += *s++;
                sysDrawFontChar(sysTextFont->unk0, sysTextFont->unk4, (s16)c, x + i * 0x18, y);
        i++;
    }
    r.v[3] = y;
    r.v[1] = 0x18;
    r.v[5] = y;
    r.v[0] = 0x400;
    r.v[6] = 0x400;
    r.v[2] = 0;
    r.v[4] = 0;
    njSetTexture(sysTextTexlist);
    njReLoadRectangleTexturePartNum(0, sysTextImage, 0x40000000, &r);
}
