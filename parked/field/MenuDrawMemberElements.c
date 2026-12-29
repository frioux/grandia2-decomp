/* Score 755: the disc takes the absolute value with one abs instruction (bgez, move, negu), as `v < 0 ? -v : v` gives,
   but then the second loop also loses its scheduling across blocks, so it had more blocks than this one. */
#include "common.h"
#include "field_draw.h"

typedef struct {
    u8 unk0[0x59];
    s8 resist[5];
    u8 elements;
} Fighter;

typedef struct {
    s8 icon[5];
} ResistOrder;

extern ResistOrder D_00240E38;
extern NJS_TEXLIST gMenuTexList;
extern NJS_TEXANIM gMenuElementIconAnim[];
extern NJS_TEXANIM D_00241FA8[];
extern NJS_TEXANIM gMenuSmallLabelAnim[];
extern NJS_TEXANIM gMenuSmallDigitAnim[];
extern void MenuDrawNumber(f32 pri, s32 value, NJS_SPRITE *sprite, s32 arg2, u8 digits);

/* a row of seven element icons and, under it, five signed resistances */
void MenuDrawMemberElements(Fighter *fighter, f32 x, f32 y) {
    NJS_SPRITE sprite;
    ResistOrder order = D_00240E38;
    s32 i;

    sprite.tlist = &gMenuTexList;
    sprite.sx = 1.0f;
    sprite.sy = 1.0f;
    sprite.tanim = gMenuElementIconAnim;
    sprite.ang = 0;
    sprite.p.z = 0.0f;
    for (i = 0; i < 7; i++) {
        sprite.p.x = x + i * 36 + 12.0f;
        sprite.p.y = y;
        if ((fighter->elements >> i) & 1) {
            DrawSprite2D(&sprite, i, -16.0f, 0x22);
        } else {
            sprite.p.x += 4.0f;
            sprite.p.y = y + 4.0f;
            DrawSprite2D(&sprite, i + 8, -16.0f, 0x22);
        }
    }
    for (i = 0; i < 5; i++) {
        sprite.tanim = D_00241FA8;
        sprite.p.y = y + 24.0f;
        sprite.p.x = x + i * 48 + 8.0f + 12.0f;
        if (fighter->resist[i] == 0) {
            DrawSprite2D(&sprite, order.icon[i] + 17, -16.0f, 0x22);
        } else {
            s32 value;

            DrawSprite2D(&sprite, order.icon[i], -16.0f, 0x22);
            do {
                sprite.p.x += 24.0f;
            } while (0);
            value = fighter->resist[i];
            do {
                if (value < 0) {
                    value = -value;
                }
            } while (0);
            if (value >= 10) {
                sprite.tanim = gMenuSmallLabelAnim;
                sprite.p.y += 6.0f;
                DrawSprite2D(&sprite, 1, -16.0f, 0x22);
            } else {
                sprite.tanim = gMenuSmallDigitAnim;
                sprite.p.y += 6.0f;
                MenuDrawNumber(-16.0f, value, &sprite, 1, 1);
            }
        }
    }
}
