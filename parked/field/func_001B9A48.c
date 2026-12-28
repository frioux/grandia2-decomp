/* Score 320: right length; registers, operands or order differ. */
#include "common.h"

typedef struct  {
    f32 x;
    f32 y;
    f32 z;
} NJS_POINT3;
typedef struct  {
    f32 x;
    f32 y;
} NJS_POINT2;
typedef struct NJS_TEXLIST NJS_TEXLIST;
typedef struct  {
    s16 sx;
    s16 sy;
    s16 cx;
    s16 cy;
    s16 u1;
    s16 v1;
    s16 u2;
    s16 v2;
    s16 texid;
    u16 attr;
} NJS_TEXANIM;
typedef struct  {
    NJS_POINT3 p;
    f32 sx;
    f32 sy;
    s32 ang;
    NJS_TEXLIST *tlist;
    NJS_TEXANIM *tanim;
} NJS_SPRITE;
typedef struct  {
    NJS_POINT2 *p;
    void *col;
    void *tex;
    u32 num;
} NJS_POINT2COL;
typedef struct  {
    f32 unk0;
    f32 unk4;
    f32 x;
    f32 y;
    f32 spriteY;
} ScreenScale;
extern ScreenScale gScreenScale[];
extern s32 gScreenScaleIndex;

typedef struct  {
    s32 unk0;
    s32 width;
    s32 height;
    f32 x;
    f32 y;
    f32 alpha;
    f32 pri;
} MenuWindow;
typedef struct  {
    MenuWindow window;
    f32 dx;
    f32 dy;
    s32 frames;
} MovingWindow;
void DrawSprite2D(NJS_SPRITE *sprite, s32 n, f32 pri, u32 attr);
void ScreenUnscalePoint(void *a, void *b, NJS_POINT2 *out);
s32 SplitDigits(s32 value, u8 *digits);
typedef struct  {
    u8 unk0[0x28];
    s16 stats[6];
    u8 unk34[0x38];
} Member;
extern NJS_TEXANIM D_00240E00;
extern Member *D_0023A360;
extern NJS_TEXLIST D_002397D0;
extern NJS_TEXLIST D_002397D8;
extern NJS_TEXANIM D_002410E0[];
extern void func_001C9288(Member *member, s32 a, s32 b, s32 c, s32 d);
extern void func_001BE7E0(s32 value, f32 pri, NJS_SPRITE *sprite, s32 arg2, u8 digits);

void func_001B9A48(s32 index, s32 label, f32 x, f32 y) {
    Member member;
    NJS_SPRITE sprite;
    NJS_TEXANIM anim;
    s32 column;
    s32 row;
    //{
    //P
    anim = D_00240E00;
    sprite.ang = 0;
    sprite.sx = 1.0f;
    sprite.sy = 1.0f;
    sprite.p.z = 0.0f;
    ((void *(**)(void *, void *, s32)) 0x1019A0)[0](&member, &D_0023A360[index], sizeof(Member));
    //E
    //|
    //P
    anim = D_00240E00;
    sprite.ang = 0;
    sprite.sx = sprite.sy = 1.0f;
    sprite.p.z = 0.0f;
    ((void *(**)(void *, void *, s32)) 0x1019A0)[0](&member, &D_0023A360[index], sizeof(Member));
    //E
    //}
    func_001C9288(&member, 0, 0, 0, 3);
    anim.texid = label;
    for (column = 0; column < 2; column++) {
        for (row = 0; row < 3; row++) {
            sprite.tlist = &D_002397D8;
            sprite.p.x = (x + 16.0f) + (column * 112);
            sprite.tanim = &anim;
            sprite.p.y = y + (row * 24);
            DrawSprite2D(&sprite, 0, -16.0f, 0x22);
            anim.texid++;
            sprite.tlist = &D_002397D0;
            sprite.tanim = D_002410E0;
            sprite.p.x += 56.0f;
            switch (row + (column * 3)) {
                case 0:
                    func_001BE7E0(member.stats[0], -16.0f, &sprite, 1, 3);
                    break;
                case 1:
                    func_001BE7E0(member.stats[2], -16.0f, &sprite, 1, 3);
                    break;
                case 2:
                    func_001BE7E0(member.stats[4], -16.0f, &sprite, 1, 3);
                    break;
                case 3:
                    func_001BE7E0(member.stats[1], -16.0f, &sprite, 1, 3);
                    break;
                case 4:
                    func_001BE7E0(member.stats[3], -16.0f, &sprite, 1, 3);
                    break;
                case 5:
                    func_001BE7E0(member.stats[5], -16.0f, &sprite, 1, 3);
                    break;
            }
        }
    }
}
