/*
 * Small routines of the boot screens: memory fill, the console's font drawn
 * into a 16-bit image, and LZ expansion.
 */
#include "ninja_api.h"
#include "sys_text.h"

extern NJS_TEXLIST sysTextTexlist;

/* njPrint's column and row */
#define PRINT_AT(column, row) (((column) << 16) | (row))

/* a pixel of the console's font in the text image */
#define SYS_TEXT_INK 0x6318
#define SYS_TEXT_PAPER 0x8000

extern s32 sysBiosFontGetCharSize(s32 type, s32 c, u8 *size);
extern s32 sysBiosFontGetCharOffset(s32 type, s32 c);
extern s32 sysBiosFontLock(void);
extern void sysBiosFontUnlock(void);

void sysFill32(void *destination, u32 value, s32 count) {
    u32 *out = destination;

    if (count > 0) {
        do {
            *out = value;
            count--;
            out++;
        } while (count != 0);
    }
}

/* One character of the console's font into the text image, a bit a pixel. */
void sysDrawFontChar(u8 *font, s32 type, s16 c, s16 x, s16 y) {
    u8 size[0x10];
    s32 i;
    s32 col;
    u8 *image;
    sysBiosFontGetCharSize(type, c, &size[0]);
    image = font;
    image += sysBiosFontGetCharOffset(type, c);
    if (sysBiosFontLock() == 0) {
        for (i = 0; i < (size[1] * size[0]);) {
            u32 bits = *image++;
            for (col = 0; col < 8; col++) {
                sysPutPixel16(sysTextImage, x + (i % size[0]), y + (i / size[0]), (bits & 0x80) ? SYS_TEXT_INK : SYS_TEXT_PAPER);
                i++;
                bits = (bits << 1) & 0xFE;
                if (i >= (size[0] * size[1])) {
                    break;
                }
            }
        }
        sysBiosFontUnlock();
    } else {
        njPrintC(PRINT_AT(10, 3), STR_003FAB00);
    }
}

void sysPutPixel16(u8 *base, s32 column, s32 row, s32 value) {
    *(s16 *)(base + (row << 11) + (column << 1)) = value;
}

/* Draws two-byte characters in a row, 24 pixels apart, and loads the image
 * into the texture. */
void sysDrawFontString(u8 *text, s32 x, s32 y) {
    s32 i = 0;
    s32 rect[7];

    sysTextFont->type = 4;
    sysFill32(sysTextImage, (SYS_TEXT_PAPER << 16) | SYS_TEXT_PAPER, 0x40000);
    while (*text != 0) {
        s32 c = *text++ << 8;

        c += *text++;
        sysDrawFontChar(sysTextFont->data, sysTextFont->type, (s16)c, x + i * 0x18, y);
        i++;
    }
    rect[3] = y;
    rect[1] = 0x18;
    rect[5] = y;
    rect[0] = 0x400;
    rect[6] = 0x400;
    rect[2] = 0;
    rect[4] = 0;
    njSetTexture(&sysTextTexlist);
    njReLoadRectangleTexturePartNum(0, sysTextImage, NJD_TEXATTR_TYPE_MEMORY, rect);
}

/* Expands the game's LZ form: the size, then flag bytes whose bits say for
 * each step whether it is a byte or a run copied from behind. */
void sysLzExpand(u8 *dst, u8 *src) {
    /* matching quirks: the cast orders the four loads; `zero` is one byte of
     * difference */
    s32 size = (src[0] << 24) | (src[1] << 16) | (src[2] << 8) | (unsigned long long)src[3];
    u8 *in = src + 4;
    u8 *start = dst;
    u8 *from;
    int zero;
    s32 bits = 0;
    s32 flags;
    s32 c;
    s32 n;

    while (dst < start + size) {
        if (--bits <= 0) {
            flags = *in++;
            bits = 8;
        }
        c = *in++;
        if (flags & 1) {
            n = (c & 3) + 2;
            zero = 0;
            from = dst - (c >> 2) - 1;
            do {
                *dst++ = *from++;
            } while (--n > zero);
        } else {
            *dst++ = c;
        }
        flags >>= 1;
    }
}
