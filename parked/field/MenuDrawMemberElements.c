/* Score 115: all but the digit arm, which the disc puts 4-aligned (0x4209C) with
 * no alignment nop. Every construct that keeps the two DrawSprite2D argument
 * setups apart (the do-while wrappers) also makes GCC 8-align the label that
 * follows a loop, adding a 4-byte nop before the digit arm. The store of
 * sprite.ang = 0 inside the loop (which the disc does not have) shifts the digit
 * arm to 8-aligned and drops that nop, but is itself an extra 4-byte store, so
 * the size stays 708 against the disc's 704. The compare also picks v0 where
 * the disc has v1. */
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
extern NJS_TEXANIM gMenuSkillIconAnim[];
extern NJS_TEXANIM gMenuSmallLabelAnim[];
extern NJS_TEXANIM gMenuSmallDigitAnim[];
extern void MenuDrawNumber(f32 pri, s32 value, NJS_SPRITE *sprite, s32 arg2, u8 digits);

/* a row of seven element icons and, under it, five signed resistances */
void MenuDrawMemberElements(Fighter *fighter, f32 x, f32 y) {
    NJS_SPRITE sprite;
    int new_var;
    int new_var2;
    ResistOrder order = D_00240E38;
    s32 i;
    sprite.tlist = &gMenuTexList;
    sprite.sx = 1.0f;
    sprite.sy = 1.0f;
    sprite.tanim = gMenuElementIconAnim;
    sprite.ang = 0;
    sprite.p.z = 0.0f;
    for (i = 0; i < 7; i++) {
        sprite.p.x = (x + (i * 36)) + 12.0f;
        new_var2 = 0x22;
        sprite.p.y = y;
        if ((fighter->elements >> i) & 1) {
            DrawSprite2D(&sprite, i, -16.0f, new_var2);
        } else {
            sprite.p.x += 4.0f;
            sprite.p.y = y + 4.0f;
            DrawSprite2D(&sprite, i + 8, -16.0f, 0x22);
        }
    }
    for (i = 0; i < 5; i++) {
        sprite.ang = 0;
        sprite.tanim = gMenuSkillIconAnim;
        sprite.p.y = y + 24.0f;
        sprite.p.x = ((x + (i * 48)) + 8.0f) + 12.0f;
        if (fighter->resist[i] == 0) {
            DrawSprite2D(&sprite, order.icon[i] + 17, -16.0f, 0x22);
        } else {
            DrawSprite2D(&sprite, order.icon[i], -16.0f, 0x22);
            new_var = (fighter->resist[i] < 0) ? (-fighter->resist[i]) : (fighter->resist[i]);
            {
                sprite.p.x += 24.0f;
            }
            do {
                ;
            }
            while (0);
            new_var = new_var;
            if (new_var >= 10) {
                do {
                    sprite.tanim = gMenuSmallLabelAnim;
                    sprite.p.y += 6.0f;
                    DrawSprite2D(&sprite, 1, -16.0f, 0x22);
                }
                while (0);
            } else {
                do {
                    sprite.tanim = gMenuSmallDigitAnim;
                    sprite.p.y += 6.0f;
                    MenuDrawNumber(-16.0f, (fighter->resist[i] < 0) ? (-fighter->resist[i]) : (fighter->resist[i]), &sprite, 1, 1);
                }
                while (0);
            }
        }
    }
}
