#include "common.h"
#include "field_draw.h"
#include "slots.h"

typedef struct {
    u8 unk0[0x14];
    f32 x;
    f32 y;
} Sprite;

extern Sprite *D_002378B8;
extern void func_001BF0A0(MenuWindow *window, s32 style);
extern const MenuWindow D_00240CC0;
extern void func_001B8C08(void);
extern const NJS_TEXANIM D_00240CE0;
extern NJS_TEXLIST gMenuHeadingTexList;
extern s32 D_002373E4;

void func_001B8AF0(void) {
    D_002378B8->x -= 1.0f;
    D_002378B8->y -= 1.0f;
    func_00258A78(D_002378B8);
}

void func_001B8B40(void) {
    MenuWindow window = D_00240CC0;

    func_001BF0A0(&window, 0);
}

void func_001B8BA0(void) {
    NJS_SPRITE unused;
    MenuWindow window = D_00240CC0;

    func_001BF0A0(&window, 0);
    func_001B8C08();
}

void func_001B8C08(void) {
    NJS_SPRITE sprite;
    MenuWindow window = D_00240CC0;
    NJS_TEXANIM tanim = D_00240CE0;

    if (!(D_002373E4 & 0xC0)) {
        sprite.tlist = &gMenuHeadingTexList;
        sprite.tanim = &tanim;
        sprite.p.x = window.x + 96.0f - 8.0f;
        sprite.ang = 0;
        sprite.sx = 1.0f;
        sprite.sy = 1.0f;
        sprite.p.z = 0.0f;
        sprite.p.y = window.y;
        DrawSprite2D(&sprite, 0, -16.0f, 0x22);
    }
}
