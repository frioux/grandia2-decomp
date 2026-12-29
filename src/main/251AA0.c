#include "common.h"

void sysFill32(s32 *arg0, s32 arg1, s32 arg2) {
    s32 *var_a0;
    s32 var_a2;

    var_a0 = arg0;
    var_a2 = arg2;
    if (var_a2 > 0) {
        do {
            *var_a0 = arg1;
            var_a2 -= 1;
            var_a0 += 1;
        } while (var_a2 != 0);
    }
}

extern s32 sysBiosFontGetCharSize(void *, s32, u8 *);
extern s32 sysBiosFontGetCharOffset();
extern s32 sysBiosFontLock(void);
extern void sysBiosFontUnlock(void);
extern void sysPutPixel16(void *, s32, s32, s32);
extern void njPrintC(s32, const char *);
extern void *sysTextImage;
extern char D_003FAB00[];

void sysDrawFontChar(u8 *font, void *text, s16 c, s16 x, s16 y) {
    u8 size[0x10];
    s32 i;
    s32 col;
    u8 *image;
    sysBiosFontGetCharSize(text, c, &size[0]);
    image = font;
    image += sysBiosFontGetCharOffset(text, c);
    if (sysBiosFontLock() == 0) {
        for (i = 0; i < (size[1] * size[0]);) {
            u32 bits = *image++;
            for (col = 0; col < 8; col++) {
                sysPutPixel16(sysTextImage, x + (i % size[0]), y + (i / size[0]), (bits & 0x80) ? (0x6318) : (0x8000));
                i++;
                bits = (bits << 1) & 0xFE;
                if (i >= (size[0] * size[1])) {
                    break;
                }
            }
        }
        sysBiosFontUnlock();
    } else {
        njPrintC(0xA0003, D_003FAB00);
    }
}
