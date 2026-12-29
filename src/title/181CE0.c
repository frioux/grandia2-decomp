#include "common.h"
#include "field_draw.h"
#include "slots.h"

typedef struct {
    f32 a, r, g, b;
} NJS_ARGB;

extern NJS_TEXLIST titleScreenTexList;
extern NJS_TEXANIM gTitleTexAnims;
extern s32 gPromptAngle; /* angle in degrees, for the pulse */

/* the pulsing prompt below the title, unless bit 0 of the word at 0x104018 hides it */
void TitleDrawPrompt(void) {
    if (!(**(s32 **)0x104018 & 1)) {
        NJS_ARGB color;
        NJS_SPRITE sprite;

        sprite.ang = 0;
        sprite.tlist = &titleScreenTexList;
        sprite.tanim = &gTitleTexAnims;
        sprite.p.x = 177.0f;
        sprite.p.y = 328.0f;
        sprite.sx = 1.0f;
        sprite.sy = 1.0f;
        sprite.p.z = 0;
        /* matching quirk: this slot read through an s32 */
        ((void (*)(s32)) (*((s32 *) 0x100594)))(4);
        njSetConstantAttr(0xFFFFFFFF, 0x100000);
        gPromptAngle += 4;
        if (gPromptAngle % 360 < 180) {
            color.a = 1.0f;
        } else {
            color.a = sinf(gPromptAngle * 3.141592f / 180.0f) + 1.0f;
        }
        color.r = color.g = color.b = 1.0f;
        (*(void (**)(NJS_ARGB *))njSetConstantMaterialSlot)(&color);
        njDrawSprite2D(&sprite, 10, -16.0f, 0x22);
        njControl3D(0);
    }
}
