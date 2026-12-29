#include "common.h"
#include "field_draw.h"
#include "slots.h"

typedef struct {
    f32 a;
    f32 r;
    f32 g;
    f32 b;
} Argb180640;

typedef struct {
    s32 unk0;
    s32 width;
    s32 height;
    f32 x;
    f32 y;
    f32 alpha;
    f32 pri;
} Window180640;

extern NJS_TEXLIST titleCardTexList;
extern NJS_TEXANIM gMenuWindowTexAnims;
extern void DrawSprite2D(NJS_SPRITE *, s32, f32, u32);

void MenuDrawWindowDivider(Window180640 *w) {
    NJS_SPRITE sprite;
    Argb180640 tint;
    Argb180640 white;
    f32 width;
    f32 right;
    s32 columns;
    s32 rows;
    s32 i;

    tint.a = w->alpha;
    tint.b = 1.0f;
    tint.g = 1.0f;
    tint.r = 1.0f;
    (*(void (**)(Argb180640 *))njSetConstantMaterialSlot)(&tint);
    width = w->width;
    sprite.tlist = &titleCardTexList;
    sprite.tanim = &gMenuWindowTexAnims;
    sprite.ang = 0;
    sprite.p.z = 0;
    right = width + 16.0f;
    if (w->width != 0) {
        columns = width * 0.0625f;
        sprite.p.y = w->y - 16.0f;
        sprite.sx = 1.0f;
        sprite.sy = 1.0f;
        sprite.p.x = w->x - 16.0f;
        DrawSprite2D(&sprite, 0x11, w->pri + 0.01f + 1.1, 0x22);
        sprite.p.x = w->x + right - 16.0f;
        DrawSprite2D(&sprite, 0x10, w->pri + 0.01f + 1.1, 0x22);
        sprite.p.x = w->x;
        for (i = 0; i < columns; i++) {
            DrawSprite2D(&sprite, 0x14, w->pri + 0.01f + 1.1, 0x22);
            sprite.p.x += 16.0f;
        }
        if (w->width % 16) {
            sprite.sy = 1.0f;
            sprite.sx = (w->width % 16) * 0.0625f;
            DrawSprite2D(&sprite, 0x14, w->pri + 0.01f + 1.1, 0x22);
            sprite.p.x += 16.0f;
        }
    }
    if (w->height != 0) {
        sprite.sx = 1.0f;
        sprite.p.y = w->y;
        sprite.p.x = w->x - 16.0f;
        rows = (s32)(w->height * 0.0625f) - 2;
        sprite.sy = 1.0f;
        for (i = 0; i < rows; i++) {
            DrawSprite2D(&sprite, 0x15, w->pri + 0.01f + 1.1, 0x22);
            sprite.p.y += 16.0f;
        }
        if (w->height % 16) {
            sprite.sx = 1.0f;
            sprite.sy = (w->height % 16) * 0.0625f;
            DrawSprite2D(&sprite, 0x15, w->pri + 0.01f + 1.1, 0x22);
            sprite.p.y += 16.0f;
        }
    }
    white.a = 1.0f;
    white.b = 1.0f;
    white.g = 1.0f;
    white.r = 1.0f;
    (*(void (**)(Argb180640 *))njSetConstantMaterialSlot)(&white);
}
