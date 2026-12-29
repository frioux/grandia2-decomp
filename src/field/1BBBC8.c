#include "common.h"
#include "field_draw.h"

extern NJS_TEXLIST gMsgTexList;
extern NJS_TEXLIST gMenuTexList;
extern NJS_TEXLIST gMenuTextTexList;
extern NJS_TEXANIM gMenuScreenIconAnim;
extern NJS_TEXANIM gMenuMiscIconAnim;
extern NJS_TEXANIM gMenuSkillKindIconAnim;
extern NJS_TEXANIM gMenuArrowAnim;

void MenuDrawSkillKindIcon(s32 n, f32 x, f32 y) {
    NJS_SPRITE sprite;

    sprite.tlist = &gMenuTexList;
    sprite.tanim = &gMenuSkillKindIconAnim;
    sprite.ang = 0;
    sprite.sx = 1.0f;
    sprite.sy = 1.0f;
    sprite.p.x = x;
    sprite.p.z = 0.0f;
    sprite.p.y = y;
    if (n < 9) {
        DrawSprite2D(&sprite, n, -16.0f, 0x22);
    } else if (n == 16) {
        DrawSprite2D(&sprite, 10, -16.0f, 0x22);
    } else {
        DrawSprite2D(&sprite, 9, -16.0f, 0x22);
    }
}

void MenuDrawTextCell(NJS_TEXANIM *tanim, s32 n, f32 x, f32 y) {
    NJS_SPRITE sprite;

    sprite.tlist = &gMenuTextTexList;
    sprite.tanim = tanim;
    sprite.p.x = x;
    sprite.ang = 0;
    sprite.sx = 1.0f;
    sprite.sy = 1.0f;
    sprite.p.z = 0.0f;
    sprite.p.y = y;
    DrawSprite2D(&sprite, n, -16.0f, 0x22);
}

void MenuDrawCell(NJS_TEXANIM *tanim, s32 n, f32 x, f32 y) {
    NJS_SPRITE sprite;

    sprite.tlist = &gMenuTexList;
    sprite.tanim = tanim;
    sprite.p.x = x;
    sprite.ang = 0;
    sprite.sx = 1.0f;
    sprite.sy = 1.0f;
    sprite.p.z = 0.0f;
    sprite.p.y = y;
    DrawSprite2D(&sprite, n, -16.0f, 0x22);
}

void MenuDrawScreenIcon(s32 n, f32 x, f32 y) {
    NJS_SPRITE sprite;

    sprite.tlist = &gMenuTexList;
    sprite.tanim = &gMenuScreenIconAnim;
    sprite.ang = 0;
    sprite.sx = 1.0f;
    sprite.sy = 1.0f;
    sprite.p.x = x + 16.0f;
    sprite.p.z = 0.0f;
    sprite.p.y = y + 16.0f;
    DrawSprite2D(&sprite, n, -16.0f, 0x22);
}

void MenuDrawArrowScaled(s32 n, f32 x, f32 y, f32 scale) {
    NJS_SPRITE sprite;

    sprite.tlist = &gMenuTexList;
    sprite.tanim = &gMenuArrowAnim;
    sprite.p.x = x;
    sprite.ang = 0;
    sprite.sx = scale;
    sprite.sy = scale;
    sprite.p.z = 0.0f;
    sprite.p.y = y;
    DrawSprite2D(&sprite, n, -16.0f, 0x22);
}

void MenuDrawIcon(s32 n, f32 x, f32 y) {
    NJS_SPRITE sprite;

    if (n < 2 || n == 7) {
        sprite.tlist = &gMenuTexList;
    } else {
        sprite.tlist = &gMsgTexList;
    }
    sprite.tanim = &gMenuMiscIconAnim;
    sprite.p.x = x;
    sprite.ang = 0;
    sprite.sx = 1.0f;
    sprite.p.z = 0.0f;
    sprite.sy = 1.0f;
    sprite.p.y = y;
    if (n < 3 || n == 7) {
        DrawSprite2D(&sprite, n, -16.0f, 0x22);
    } else {
        DrawSprite2D(&sprite, n, -15.0f, 0x22);
    }
}
