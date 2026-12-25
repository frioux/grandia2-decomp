/* Score about 1700 by the scorer, same size and nearly the same code: the order of the prologue and sprite set-up stores. */
#include "common.h"
#include "field_draw.h"

typedef struct {
    u8 unk0[4];
    s32 money;
} SaveItems;

extern SaveItems *D_0023A358;
extern MovingWindow *D_0023848C;
extern s32 D_00246BCC;
extern u8 D_00239830;
extern NJS_TEXLIST D_002397D0;
extern NJS_TEXLIST D_002397D8;
extern NJS_TEXANIM D_00238370[];
extern NJS_TEXANIM D_002410E0[];
extern void func_00222518(f32 *a, f32 *b);
extern void func_001BF728(MovingWindow *window, s32 style);
extern void func_001BFD38(MovingWindow *window, s32 style);
extern void func_001BE7E0(s32 value, NJS_SPRITE *sprite, s32 arg2, u8 digits, f32 pri);

/* the frames of the shop screen: its windows, the money and the title */
void func_001C3E78(void) {
    NJS_SPRITE sprite;
    f32 a;
    f32 b;
    SaveItems *save = D_0023A358;
    s32 selling = D_00246BCC;
    MovingWindow *window;
    s32 i;

    sprite.tlist = &D_002397D0;
    sprite.tanim = D_00238370;
    sprite.sx = 1.0f;
    sprite.ang = 0;
    sprite.sy = 1.0f;
    sprite.p.z = 0.0f;
    window = D_0023848C;
    func_00222518(&a, &b);
    for (i = 4; i >= 0; i--, window++) {
        func_001BF728(window, 0);
    }
    func_001BFD38(window, 0);
    window = D_0023848C;
    if (window->frames == 0 && b == 0.0f) {
        sprite.p.x = 32.0f;
        sprite.p.y = 40.0f;
        DrawSprite2D(&sprite, 0, -16.0f, 0x22);
        sprite.tlist = &D_002397D8;
        sprite.p.x = 70.0f;
        sprite.p.y = 44.0f;
        sprite.tanim = D_00238370;
        DrawSprite2D(&sprite, 1, -16.0f, 0x22);
        D_00238370[2].texid = 13;
        sprite.p.x = window[1].window.x + 120.0f;
        sprite.p.y = (D_00239830 != 0x30 ? window[1].window.y : window[2].window.y) - 48.0f;
        DrawSprite2D(&sprite, 2, -16.0f, 0x22);
        sprite.p.x += 108.0f;
        sprite.tlist = &D_002397D0;
        sprite.tanim = D_002410E0;
        func_001BE7E0(save->money, &sprite, 1, 7, -16.0f);
        DrawSprite2D(&sprite, 24, -16.0f, 0x22);
    }
    sprite.tlist = &D_002397D8;
    sprite.tanim = D_00238370;
    if (D_00239830 == 0 || selling != 0) {
        sprite.p.x = window[2].window.x + 48.0f;
        sprite.p.y = window[2].window.y;
    } else {
        sprite.p.x = window[2].window.x + 96.0f;
        sprite.p.y = window[2].window.y + 24.0f;
    }
    if (selling == 0) {
        DrawSprite2D(&sprite, 8, -16.0f, 0x22);
    } else {
        DrawSprite2D(&sprite, 12, -16.0f, 0x22);
    }
}
