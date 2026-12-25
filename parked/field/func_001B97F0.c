#include "common.h"
/* G: 8 */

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
    u8 unk0[0x1C];
    s16 hp;
    s16 hpMax;
    s16 mp;
    s16 mpMax;
    s16 sp;
    s16 spMax;
    u8 unk28[0x44];
} Member;
extern Member *D_0023A360;
extern NJS_TEXLIST D_002397D0;
extern NJS_TEXANIM D_002410E0[];
extern void func_001C9288(Member *member, s32 a, s32 b, s32 c, s32 d);
extern void func_001BE7E0(s32 value, NJS_SPRITE *sprite, f32 pri, s32 arg2, u8 digits);

void func_001B97F0(s32 index, f32 x, f32 y) {
    Member member;
    NJS_SPRITE sprite;
    {
        Member *m = D_0023A360;
        m += index;
        ((void *(**)()) 0x1019A0)[0](&member, m);
    }
    sprite.tlist = &D_002397D0;
    sprite.tanim = D_002410E0;
    sprite.ang = 0;
    sprite.sy = (sprite.sx = 1.0f);
    sprite.p.z = 0.0f;
    ((void *(**)(void *, void *, s32)) 0x1019A0)[0](&member, &D_0023A360[index], sizeof(Member));
    ((void *(**)()) 0x1019A0)[0](&member);
    func_001C9288(&member, 0, 0, 0, 3);
    sprite.p.y = y;
    DrawSprite2D(&sprite, 13, -16.0f, 0x22);
    sprite.p.x += 36.0f;
    func_001BE7E0(member.hpMax, &sprite, -16.0f, 1, 4);
    DrawSprite2D(&sprite, 12, -16.0f, 0x22);
    sprite.p.x += 12.0f;
    func_001BE7E0(member.hp, &sprite, -16.0f, 1, 4);
    sprite.p.x = x;
    sprite.p.x = x;
    sprite.p.y = y + 24.0f;
    DrawSprite2D(&sprite, 14, -16.0f, 0x22);
    sprite.p.x += 36.0f;
    func_001BE7E0(member.mpMax, &sprite, -16.0f, 1, 4);
    DrawSprite2D(&sprite, 12, -16.0f, 0x22);
    sprite.p.x += 12.0f;
    func_001BE7E0(member.mp, &sprite, -16.0f, 1, 4);
    sprite.p.x = x;
    sprite.p.y = y + 48.0f;
    DrawSprite2D(&sprite, 15, -16.0f, 0x22);
    sprite.p.x += 36.0f;
    func_001BE7E0(member.spMax, &sprite, -16.0f, 1, 4);
    DrawSprite2D(&sprite, 12, -16.0f, 0x22);
    sprite.p.x += 12.0f;
    func_001BE7E0(member.sp, &sprite, -16.0f, 1, 4);
}
