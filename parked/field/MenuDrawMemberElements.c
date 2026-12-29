/* Score 355: right but for the second loop, where the disc keeps the store of
 * p.x in the delay slot of the test. The absolute value is one abssi2 instruction.
 * The first scheduling pass moves nothing between the blocks of the disc's second
 * loop (it does in the first) and i * 48 stays a multiplication, so that loop was
 * larger until the last jump pass, over the limit of 10 blocks or 100 instructions.
 * In plain C, drawing the icon and moving p.x in two equal arms (resist > 0 or not)
 * gives 465 without any do-while; which arms were really doubled is not known (2234
 * combinations of the icon, the move and the two number arms: none under 465). */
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
    for (i = 0; i < 5; i++) { sprite.tanim = gMenuSkillIconAnim; sprite.p.y = y + 24.0f; sprite.p.x = x + i * 48 + 8.0f + 12.0f; if (fighter->resist[i] == 0) { DrawSprite2D(&sprite, order.icon[i] + 17, -16.0f, 0x22); } else {  DrawSprite2D(&sprite, order.icon[i], -16.0f, 0x22); do { sprite.p.x += 24.0f; } while (0); do { ; } while (0); if ((fighter->resist[i] < 0 ? -fighter->resist[i] : fighter->resist[i]) >= 10) { do { sprite.tanim = gMenuSmallLabelAnim; sprite.p.y += 6.0f; DrawSprite2D(&sprite, 1, -16.0f, 0x22); } while (0); } else { do { sprite.tanim = gMenuSmallDigitAnim; sprite.p.y += 6.0f; MenuDrawNumber(-16.0f, (fighter->resist[i] < 0 ? -fighter->resist[i] : fighter->resist[i]), &sprite, 1, 1); } while (0); } } } }
