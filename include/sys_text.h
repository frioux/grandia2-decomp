/* The image the boot screens write their text into (src/main/boot_text.c). */
#ifndef SYS_TEXT_H
#define SYS_TEXT_H

#include "common.h"

typedef struct {
    u8 *data; /* sysBiosFontGetData's */
    s32 type; /* the character set asked of the BIOS */
    s32 unk8;
} SysTextFont;

extern SysTextFont *sysTextFont;
extern void *sysTextImage;

extern void sysFill32(void *destination, u32 value, s32 count);
extern void sysPutPixel16(u8 *base, s32 column, s32 row, s32 value);
extern void sysDrawFontChar(u8 *font, s32 type, s16 c, s16 x, s16 y);
extern void sysDrawFontString(u8 *text, s32 x, s32 y);
extern void sysLzExpand(u8 *dst, u8 *src);

#endif
