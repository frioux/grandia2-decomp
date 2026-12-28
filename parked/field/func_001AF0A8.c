/* Score 430: the equipment screen. Structure matches; the order of a few loads
 * and of the sprite stores in the figure loop differ. */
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
    u8 pad0[0x12];
    s8 level;
    u8 pad13[0x21];
    s16 stat[4];
    u8 pad3C[0x30];
} Member;
typedef struct  {
    f32 x;
    f32 y;
    s16 unk8;
    s16 side;
} MemberPlace;
typedef struct  {
    s32 value;
    s32 digits;
    s32 padding;
    f32 pri;
    s32 color;
    s32 wide;
    s32 suffix;
} Number;
typedef struct  {
    u8 pad0[0x28];
    MovingWindow items;
    MovingWindow info;
    u8 pad78[0x28];
    MovingWindow help;
} Screen;
typedef struct  {
    MenuWindow window[10];
} Windows;
typedef struct  {
    s16 id;
    s16 unk2;
} Item;
extern Windows D_00240300;
extern s32 D_002372C0[];
extern s32 D_002373A0[];
extern s32 D_002373C0[];
extern Member *D_0023A360;
extern Screen *D_0023848C;
extern u16 D_002397EC;
extern Item *D_00237398;
extern NJS_TEXANIM D_00237BE8[];
extern NJS_TEXANIM D_002410E0[];
extern NJS_TEXLIST D_002397D0;
extern NJS_TEXLIST D_002397D8;
extern void func_001B9070(void);
extern void func_001BF0A0(MenuWindow *window, s32 style);
extern void func_001BBD20(s32 n, f32 x, f32 y);
extern void func_001BBC70(NJS_TEXANIM *tanim, s32 n, f32 x, f32 y);
extern void func_001B9518(MemberPlace *place, s32 state, s32 member, s32 level);
extern s32 func_001C9288(Member *member, s16 slot, s32 item, s32 arg3, s32 mode);
extern void func_001C8998(Member *member, s8 slot, s32 item, s32 mode);
extern void func_001BE7E0(s32 value, NJS_SPRITE *sprite, f32 pri, s32 arg2, u8 digits);
extern void func_001BE838(NJS_SPRITE *sprite, Number *number);
extern void func_001B9E58(Member *member, f32 x, f32 y);
extern void func_001BFD38(MovingWindow *window, s32 style);

void func_001AF0A8(void) {
    Windows windows = D_00240300;
    Screen *screen = D_0023848C;
    NJS_SPRITE sprite;
    MemberPlace place;
    Member buf[2];
    Number number;
    MovingWindow w;
    s32 who = D_002372C0[0x30 / 4];
    s32 slot = D_002372C0[0x34 / 4];
    s32 row = D_002372C0[0x38 / 4];
    Member *m = D_0023A360;
    s32 state;
    s32 i;
    s32 diff;
    f32 step;
    m += D_002373A0[who];
    state = D_002373C0[who];
    switch (D_002397EC) {
        case 0x2000:
            func_001B9070();
            func_001BF0A0(windows.window, 0);
            break;
        case 0x2100:
        case 0x2200:
            sprite.tlist = &D_002397D0;
            sprite.tanim = D_00237BE8;
            sprite.ang = 0;
            sprite.sx = 1.0f;
            sprite.sy = 1.0f;
            sprite.p.z = 0.0f;
            func_001BBD20(2, 32.0f, 40.0f);
            func_001BBC70(D_00237BE8, 1, 70.0f, 44.0f);
            place.x = screen->items.window.x;
            place.y = screen->items.window.y;
            place.side = 0;
            func_001B9518(&place, state, who, m->level);
            (*((void (**)(void *, void *, s32)) 0x1019A0))(&buf[0], m, sizeof(Member));
            func_001C9288(&buf[0], 0, 0, 0, 3);
            func_001C8998(&buf[0], -1, 0, 3);
            if (D_002397EC == 0x2200) {
            (*((void (**)(void *, void *, s32)) 0x1019A0))(&buf[1], m, sizeof(Member));
            func_001C9288(&buf[1], 0, 0, 0, 3);
            func_001C8998(&buf[1], slot, D_00237398[(slot << 8) + row].id, 0);
        }
            D_00237BE8[2].texid = 1;
            for (i = 0; i < 4; i++) {
            func_001BBC70(D_00237BE8, 2, screen->items.window.x + 120.0f, screen->items.window.y + (i * 0x18));
            sprite.p.x = screen->items.window.x + 120.0f;
            sprite.tlist = &D_002397D0;
            sprite.tanim = D_002410E0;
            D_00237BE8[2].texid++;
            sprite.p.x += 60.0f;
            sprite.p.y = screen->items.window.y + (i * 0x18);
            switch (i) {
                case 0:
                    func_001BE7E0(buf[0].stat[0], &sprite, -16.0f, 1, 3);
                    break;
                case 1:
                    func_001BE7E0(buf[0].stat[1], &sprite, -16.0f, 1, 3);
                    break;
                case 2:
                    func_001BE7E0(buf[0].stat[2], &sprite, -16.0f, 1, 3);
                    break;
                case 3:
                    func_001BE7E0(buf[0].stat[3], &sprite, -16.0f, 1, 3);
                    break;
            }
            if (D_002397EC == 0x2200) {
                switch (i) {
                    case 0:
                        number.value = buf[1].stat[0];
                        diff = number.value - buf[0].stat[0];
                        break;
                    case 1:
                        number.value = buf[1].stat[1];
                        diff = number.value - buf[0].stat[1];
                        break;
                    case 2:
                        number.value = buf[1].stat[2];
                        diff = number.value - buf[0].stat[2];
                        break;
                    case 3:
                        number.value = buf[1].stat[3];
                        diff = number.value - buf[0].stat[3];
                        break;
                }
                number.padding = 1;
                number.wide = 0;
                number.pri = -16.0f;
                number.digits = 3;
                if (diff != 0) {
                    sprite.tlist = &D_002397D8;
                    sprite.tanim = D_00237BE8;
                    DrawSprite2D(&sprite, 7, -16.0f, 0x22);
                    step = 12.0f;
                    number.color = 0;
                    number.suffix = 0;
                    sprite.p.x = (sprite.p.x + step) + step;
                    if (diff > 0) {
                        number.color = 3;
                    } else
                        if (diff <= -1) {
                        number.color = 2;
                    }
                    func_001BE838(&sprite, &number);
                }
            }
        }
            if (D_002397EC == 0x2200) {
            func_001B9E58(&buf[1], screen->items.window.x, (windows.window[2].y + 120.0f) - 4.0f);
        } else {
            func_001B9E58(&buf[0], screen->items.window.x, (windows.window[2].y + 120.0f) - 4.0f);
        }
            if (D_002397EC == 0x2100) {
            (*((void (**)(void *, void *, s32)) 0x1019A0))(&w, &screen->info, sizeof(MovingWindow));
            w.window.height = 0;
            w.window.y += 40.0f;
            func_001BFD38(&w, 0);
        }
            (*((void (**)(void *, void *, s32)) 0x1019A0))(&w, &screen->items, sizeof(MovingWindow));
            w.window.height = 0;
            w.window.y += 112.0f;
            func_001BFD38(&w, 0);
            (*((void (**)(void *, void *, s32)) 0x1019A0))(&w, &screen->help, sizeof(MovingWindow));
            w.window.height = 0;
            w.window.y += 40.0f;
            func_001BFD38(&w, 0);
            break;
    }
}
