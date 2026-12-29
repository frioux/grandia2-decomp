#include "common.h"
#include "field_draw.h"
#include "slots.h"

typedef struct {
    u8 unk0[0x14];
    f32 x;
    f32 y;
} Sprite;

extern Sprite *D_002378B8;
extern void MenuDrawWindow(MenuWindow *window, s32 style);
extern const MenuWindow D_00240CC0;
extern void MenuDrawDescriptionText(void);
extern const NJS_TEXANIM D_00240CE0;
extern NJS_TEXLIST gMenuHeadingTexList;
extern s32 gMenuRedrawFlags;

void MenuBackgroundDraw(void) {
    D_002378B8->x -= 1.0f;
    D_002378B8->y -= 1.0f;
    njDrawScroll(D_002378B8);
}

void MenuDrawDescriptionFrame(void) {
    MenuWindow window = D_00240CC0;

    MenuDrawWindow(&window, 0);
}

void MenuDrawDescriptionWindow(void) {
    NJS_SPRITE unused;
    MenuWindow window = D_00240CC0;

    MenuDrawWindow(&window, 0);
    MenuDrawDescriptionText();
}

void MenuDrawDescriptionText(void) {
    NJS_SPRITE sprite;
    MenuWindow window = D_00240CC0;
    NJS_TEXANIM tanim = D_00240CE0;

    if (!(gMenuRedrawFlags & 0xC0)) {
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
