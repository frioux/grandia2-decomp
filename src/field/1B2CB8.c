#include "common.h"
#include "field_draw.h"

typedef struct {
    u8 pad0[0x12];
    s8 level;
    u8 pad13[9];
    s16 hp;
    u8 pad1E[2];
    s16 sp;
    u8 pad22[2];
    s16 mp;
    u8 pad26[2];
    s16 stat[6];
    u8 pad34[0x19];
    s8 worn[0x1F];
} Member;

typedef struct {
    f32 x;
    f32 y;
    s16 unk8;
    s16 side;
} MemberPlace;

typedef struct {
    s32 value;
    s32 digits;
    s32 padding;
    f32 pri;
    s32 color;
    s32 wide;
    s32 suffix;
} Number;

typedef struct {
    u8 pad0[0x28];
    MovingWindow items;
    MovingWindow info;
} Screen;

typedef struct {
    MenuWindow window[9];
} Windows;

typedef struct {
    s16 id;
    s16 unk2;
} Item;

extern Windows D_00240798;
extern s32 D_002372C0[];
extern s32 D_002373A0[];
extern s32 D_002373C0[];
extern Member *D_0023A360;
extern Screen *D_0023848C;
extern u16 D_002397EC;
extern Item D_00246908[];
extern NJS_TEXANIM D_00237E08[];
extern NJS_TEXANIM D_002410E0[];
extern NJS_TEXLIST D_002397D0;
extern NJS_TEXLIST D_002397D8;
extern void func_001B9070(void);
extern void func_001BF0A0(MenuWindow *window, s32 style);
extern void func_001BF8F8(MenuWindow *window, s32 style);
extern void func_001BBD20(s32 n, f32 x, f32 y);
extern void func_001BBC70(NJS_TEXANIM *tanim, s32 n, f32 x, f32 y);
extern void func_001B9518(MemberPlace *place, s32 state, s32 member, s32 level);
extern s32 func_001C9288(Member *member, s16 slot, s32 item, s16 arg3, s32 mode);
extern void func_001BE838(NJS_SPRITE *sprite, Number *number);
extern void func_001BFD38(MovingWindow *window, s32 style);
extern void func_001BBBC8(s32 n, f32 x, f32 y);

/* the accessory screen: the member's figures, and what another one would
 * change */
void func_001B2CB8(void) {
    Windows windows = D_00240798;
    s32 level;
    NJS_SPRITE sprite;
    MemberPlace place;
    Member buf[2];
    Number number;
    MovingWindow w;
    s32 slot;
    s32 diff0;
    s32 diff1;
    s32 diff2;
    s32 diff3;
    s32 diff4;
    s32 diff5;
    s32 diff6;
    s32 diff7;
    s32 diff8;
    s32 who;
    s32 entry;
    s32 state;
    Screen *screen;
    Member *m = D_0023A360;
    s32 change;
    s32 i;
    s32 j;
    slot = D_002372C0[0x7C / 4];
    who = D_002372C0[0x78 / 4];
    entry = D_002372C0[0x80 / 4];
    level = D_002372C0[0x84 / 4];
    screen = D_0023848C;
    diff0 = (diff1 = (diff2 = (diff3 = (diff4 = (diff5 = (diff6 = (diff7 = (diff8 = 0))))))));
    m += D_002373A0[who];
    state = D_002373C0[who];
    switch (D_002397EC) {
        case 0x5000:
            func_001B9070();
            func_001BF0A0(windows.window, 0);
            break;
        case 0x5100:
        case 0x5200:
            sprite.tlist = &D_002397D0;
            sprite.tanim = D_00237E08;
            sprite.ang = 0;
            sprite.sx = 1.0f;
            sprite.sy = 1.0f;
            sprite.p.z = 0.0f;
            func_001BBD20(5, 32.0f, 40.0f);
            func_001BBC70(D_00237E08, 1, 70.0f, 44.0f);
            place.x = screen->items.window.x;
            place.y = screen->items.window.y;
            place.side = 0;
            func_001B9518(&place, state, who, m->level);
            sprite.tlist = &D_002397D0;
            sprite.tanim = D_002410E0;
            if (D_002397EC == 0x5200) {
            (*(void (**)(void *, void *, s32))0x1019A0)(&buf[0], m, sizeof(Member));
            (*(s32 (**)(void *, void *, s32))0x1019A0)(&buf[1], m, sizeof(Member));
            func_001C9288(&buf[0], 0, 0, 0, 3);
            func_001C9288(&buf[1], slot, D_00246908[entry].id, level, 0);
            diff0 = buf[1].hp - buf[0].hp;
            diff1 = buf[1].sp - buf[0].sp;
            diff2 = buf[1].mp - buf[0].mp;
            diff3 = buf[1].stat[0] - buf[0].stat[0];
            diff4 = buf[1].stat[1] - buf[0].stat[1];
            diff5 = buf[1].stat[2] - buf[0].stat[2];
            diff6 = buf[1].stat[3] - buf[0].stat[3];
            diff7 = buf[1].stat[4] - buf[0].stat[4];
            diff8 = buf[1].stat[5] - buf[0].stat[5];
        } else {
            (*(void (**)(void *, void *, s32))0x1019A0)(&buf[1], m, sizeof(Member));
            func_001C9288(&buf[1], 0, 0, 0, 3);
        }
            number.padding = 1;
            sprite.tlist = &D_002397D8;
            number.pri = -16.0f;
            number.wide = 0;
            sprite.tanim = D_00237E08;
            for (i = 0; i < 3; i++) {
            D_00237E08[7].texid = i + 0x12;
            sprite.p.x = (screen->items.window.x + 96.0f) + 12.0f;
            sprite.p.y = (screen->items.window.y + (i * 24.0f)) + 12.0f;
            DrawSprite2D(&sprite, 7, -16.0f, 0x22);
            switch (i) {
                case 0:
                    number.value = buf[1].hp;
                    number.digits = 4;
                    sprite.p.x += 96.0f;
                    change = diff0;
                    break;
                case 1:
                    number.value = buf[1].sp;
                    sprite.p.x += 108.0f;
                    change = diff1;
                    number.digits = 3;
                    break;
                case 2:
                    number.value = buf[1].mp;
                    sprite.p.x += 108.0f;
                    change = diff2;
                    number.digits = 3;
                    break;
            }
            number.color = 0;
            number.suffix = 0;
            if (change > 0) {
                number.suffix = 1;
                number.color = 3;
            } else
                if (change < 0) {
                number.suffix = 2;
                number.color = 2;
            }
            func_001BE838(&sprite, &number);
        }
            sprite.tlist = &D_002397D8;
            D_00237E08[2].texid = 12;
            sprite.tanim = D_00237E08;
            for (i = 0; i < 2; i++) {
            for (j = 0; j < 3; j++) {
                sprite.p.x = (screen->items.window.x + (i * 144.0f)) + 12.0f;
                sprite.p.y = ((screen->items.window.y + 120.0f) + (j * 24.0f)) - 4.0f;
                DrawSprite2D(&sprite, 2, -16.0f, 0x22);
                sprite.p.x += 60.0f;
                D_00237E08[2].texid++;
                switch (j + (i * 3)) {
                    case 0:
                        number.value = buf[1].stat[0];
                        change = diff3;
                        break;
                    case 1:
                        number.value = buf[1].stat[2];
                        change = diff5;
                        break;
                    case 2:
                        number.value = buf[1].stat[4];
                        change = diff7;
                        break;
                    case 3:
                        number.value = buf[1].stat[1];
                        change = diff4;
                        break;
                    case 4:
                        number.value = buf[1].stat[3];
                        change = diff6;
                        break;
                    case 5:
                        number.value = buf[1].stat[5];
                        change = diff8;
                        break;
                }
                number.color = 0;
                number.suffix = 0;
                if (change > 0) {
                    number.suffix = 1;
                    number.color = 3;
                } else
                    if (change < 0) {
                    number.suffix = 2;
                    number.color = 2;
                }
                func_001BE838(&sprite, &number);
            }
        }
            if (D_002397EC == 0x5100) {
            (*(void (**)(void *, void *, s32))0x1019A0)(&w, &screen->items, sizeof(MovingWindow));
            w.window.y += 112.0f;
            w.window.height = 0;
            func_001BFD38(&w, 0);
        } else {
            func_001BF0A0(&windows.window[4], 0);
            func_001BF8F8(&windows.window[7], 0);
            func_001BF8F8(&windows.window[8], 0);
        }
            (*(void (**)(void *, void *, s32))0x1019A0)(&w, &screen->info, sizeof(MovingWindow));
            w.window.y += 40.0f;
            w.window.height = 0;
            func_001BFD38(&w, 0);
            if (D_002397EC == 0x5100) {
            if (m->worn[slot] != 0) {
                func_001BBBC8(0x10, 40.0f, 408.0f);
            }
        } else {
            func_001BBBC8(0x10, 40.0f, 408.0f);
        }
            break;
    }
}
