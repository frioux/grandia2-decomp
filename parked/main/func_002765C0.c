/* score 1205 */
/* 1580: draws a picture through a 16x16 tile; same shape, registers differ. */
#include "common.h"
/* G: 8 */

typedef struct  {
    s32 x;
    s32 y;
    s32 w;
    s32 h;
} Rect;
extern u32 *gsDmaTag();
extern u32 *gsGifTag(u32 *, u64, u32, u32, u32, u32, u32, u32);
extern u32 *gsSetBitbltbuf(u32 *, u32, u32, u32);
extern u32 *gsSetTrxreg(u32 *, u32, u32);
extern u32 *gsSetTrxpos(u32 *, u32, u32, u32);
extern u32 *gsSetTrxdir(u32 *, u32);
extern u32 *gsTexFlush(u32 *);
extern u32 *gsSetTest(u32 *, u32, u32, u32, u32, u32, u32, u32, u32);
extern u32 *gsSetTex1(u32 *, u32, u32, u32, u32, u32, u32, u32);
extern u32 *gsSetTex0(u32 *, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32);
extern u32 *gsNop(u32 *);
extern u32 gsFloatToFixed4(f32);
extern u32 *gsSpriteTex();
extern u32 movTextureBase;
extern f32 movPosX;
extern f32 movPosY;
extern s32 movHalfWidth;
extern s32 movHalfHeight;

void movSetImageTag(u32 packet, u8 *image, s32 width, s32 height) {
    s32 rows = height >> 6;
    u32 work = movTextureBase;
    s32 columns = width >> 4;
    u32 *p;
    s32 x;
    s32 strip;
    s32 row;
    u8 temp_new;
    p = gsDmaTag((u32 *) ((packet & 0x0FFFFFFF) | 0x20000000), 0, 0, 0, 1, 0, 3, strip);
    p = gsGifTag(p, 0xE, 1, 0, 0, 0, 0, 2);
    p = gsSetBitbltbuf(p, work, 1, 0);
    p = gsSetTrxreg(p, 0x10, 0x10);
    temp_new = rows << 8;
    for (x = 0; x < columns; x++) {
        for (strip = 0; strip < 4; strip++) {
            Rect to;
            Rect from;
            f32 left;
            f32 top;
            for (row = 0; row < rows; row++) {
                p = gsDmaTag(p, 0, 0, 0, 1, 0, 4);
                p = gsGifTag(p, 0xE, 1, 0, 0, 0, 0, 2);
                p = gsSetTrxpos(p, 0, 0, row * 16);
                p = gsSetTrxdir(p, 0);
                p = gsGifTag(p, 0, 0, 2, 0, 0, 0, 0x40);
                p = gsDmaTag(p, 0, ((u32) image) & 0x0FFFFFFF, 0, 3, 0, 0x40);
                image += 0x400;
            }
            p = gsDmaTag(p, 0, 0, 0, 1, 0, 0xA);
            p = gsGifTag(p, 0xE, 1, 0, 0, 0, 0, 9);
            p = gsTexFlush(p);
            p = gsSetTest(p, 0, 0, 0, 0, 0, 0, 0, 0);
            p = gsSetTex1(p, 0, 0, 0, 0, 0, 0, 0);
            p = gsSetTex0(p, work, 1, 0, 0xA, 0xA, 0, 1, 0, 0, 0, 0, 0);
            left = ((2048.0f - movHalfWidth) + movPosX) + (x * 16);
            top = (2048.0f - movHalfHeight) + movPosY;
            to.x = gsFloatToFixed4(left);
            to.y = gsFloatToFixed4(top + (strip * (rows * 16)));
            to.w = gsFloatToFixed4(16.0f);
            to.h = gsFloatToFixed4(rows * 16);
            from.x = 8;
            from.y = 8;
            from.w = 0x100;
            from.h = temp_new;
            p = gsSpriteTex(p, &to, &from, rows);
        }
    }
    p = gsDmaTag(p, 0, 0, 0, 7, 0, 2);
    p = gsGifTag(p, 0xE, 1, 0, 0, 0, 1, 1);
    gsNop(p);
}
