#include "common.h"
#include "field_draw.h"
#include "slots.h"

typedef struct {
    u8 unk0[0x14];
    f32 x;
    f32 y;
} Sprite;

extern Sprite *gMenuBackground;
extern NJS_TEXLIST titleCardTexList;
extern NJS_TEXLIST titleCardTextTexList;
extern NJS_TEXANIM D_0018D050;
extern NJS_TEXANIM D_0018D7F8;
extern NJS_TEXANIM gMenuArrowAnim;
extern void DrawSprite2D(NJS_SPRITE *sprite, s32 n, f32 pri, u32 attr);

void MenuBackgroundDraw(void) {
    gMenuBackground->x -= 1.0f;
    gMenuBackground->y -= 1.0f;
    njDrawScroll(gMenuBackground);
}

void MenuDrawTextCell(f32 x, f32 y, NJS_TEXANIM *tanim, s32 n) {
    NJS_SPRITE sprite;

    sprite.p.x = x;
    sprite.tlist = &titleCardTextTexList;
    sprite.ang = 0;
    sprite.sx = 1.0f;
    sprite.sy = 1.0f;
    sprite.p.z = 0;
    sprite.p.y = y;
    sprite.tanim = tanim;
    DrawSprite2D(&sprite, n, -16.0f, 0x22);
}

void MenuDrawCell(f32 x, f32 y, NJS_TEXANIM *tanim, s32 n) {
    NJS_SPRITE sprite;

    sprite.p.x = x;
    sprite.tlist = &titleCardTexList;
    sprite.ang = 0;
    sprite.sx = 1.0f;
    sprite.sy = 1.0f;
    sprite.p.z = 0;
    sprite.p.y = y;
    sprite.tanim = tanim;
    DrawSprite2D(&sprite, n, -16.0f, 0x22);
}

void MenuDrawScreenIcon(s32 n, f32 x, f32 y) {
    NJS_SPRITE sprite;

    sprite.tlist = &titleCardTexList;
    sprite.ang = 0;
    sprite.tanim = &D_0018D050;
    sprite.sx = 1.0f;
    sprite.sy = 1.0f;
    sprite.p.x = x + 16.0f;
    sprite.p.z = 0;
    sprite.p.y = y + 16.0f;
    DrawSprite2D(&sprite, n, -16.0f, 0x22);
}

void MenuDrawArrowScaled(s32 n, f32 x, f32 y, f32 scale) {
    NJS_SPRITE sprite;

    sprite.p.x = x;
    sprite.tlist = &titleCardTexList;
    sprite.ang = 0;
    sprite.tanim = &gMenuArrowAnim;
    sprite.sx = scale;
    sprite.sy = scale;
    sprite.p.z = 0;
    sprite.p.y = y;
    DrawSprite2D(&sprite, n, -16.0f, 0x22);
}

void func_00182AB8(s32 n, f32 x, f32 y) {
    NJS_SPRITE sprite;

    sprite.ang = 0;
    sprite.tlist = &titleCardTexList;
    sprite.tanim = &D_0018D7F8;
    sprite.sx = 1.0f;
    sprite.sy = 1.0f;
    sprite.p.x = x;
    sprite.p.y = y;
    sprite.p.z = 0;
    if (n < 3 || n == 7) {
        DrawSprite2D(&sprite, n, -16.0f, 0x22);
    } else {
        DrawSprite2D(&sprite, n, -15.0f, 0x22);
    }
}
