#include "common.h"
#include "field_draw.h"

typedef struct {
    u8 unk0[0x67];
    u8 status;
} Fighter;
extern NJS_TEXLIST gMenuTexList;
extern NJS_TEXANIM gMenuDigitAnim[];
extern NJS_TEXANIM gMenuElementIconAnim[];

/* the status icons of one character */
void MenuDrawMemberAilments(Fighter *fighter, f32 x, f32 y) {
    NJS_SPRITE sprite;
    u16 bits;

    sprite.p.x = x;
    sprite.p.x = sprite.p.x + 12.0f;
    sprite.p.y = y + 6.0f;
    sprite.tlist = &gMenuTexList;
    sprite.tanim = gMenuDigitAnim;
    sprite.ang = 0;
    sprite.sx = 1.0f;
    sprite.sy = 1.0f;
    sprite.p.z = 0.0f;
    DrawSprite2D(&sprite, 20, -16.0f, 0x22);
    sprite.p.y = sprite.p.y - 6.0f + 24.0f;
    if (fighter->status == 0) {
        DrawSprite2D(&sprite, 21, -16.0f, 0x22);
        return;
    }
    sprite.tanim = gMenuElementIconAnim;
    if (fighter->status & 0x80) {
        DrawSprite2D(&sprite, 7, -16.0f, 0x22);
        return;
    }
    bits = fighter->status & 0x10;
    if (bits) {
        DrawSprite2D(&sprite, 4, -16.0f, 0x22);
    } else if (fighter->status & 1) {
        DrawSprite2D(&sprite, 0, -16.0f, 0x22);
    }
    sprite.p.x += 28.0f;
    if (fighter->status & 0x20) {
        DrawSprite2D(&sprite, 5, -16.0f, 0x22);
    }
    sprite.p.x += 28.0f;
    if (fighter->status & 0x40) {
        DrawSprite2D(&sprite, 6, -16.0f, 0x22);
    }
}
