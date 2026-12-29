// Parked: score 295. The store of the angle and two address loads are scheduled earlier on the disc.
#include "common.h"
#include "field_draw.h"
#include "slots.h"

typedef struct {
    f32 a;
    f32 r;
    f32 g;
    f32 b;
} Argb181CE0;

extern NJS_TEXLIST D_00187C60;
extern NJS_TEXANIM D_0018C180;
extern s32 gPromptAngle;

void TitleDrawPrompt(void) {
    if (!(**(s32 **)0x104018 & 1)) {
        Argb181CE0 color;
        NJS_SPRITE sprite;

        sprite.ang = 0;
        sprite.tanim = &D_0018C180;
        sprite.tlist = &D_00187C60;
        sprite.p.x = 177.0f;
        sprite.p.y = 328.0f;
        sprite.sx = 1.0f;
        sprite.sy = 1.0f;
        sprite.p.z = 0;
        njControl3D(4);
        njSetConstantAttr(0xFFFFFFFF, 0x100000);
        gPromptAngle += 4;
        if (gPromptAngle % 360 < 180) {
            color.a = 1.0f;
        } else {
            color.a = sinf(gPromptAngle * 3.141592f / 180.0f) + 1.0f;
        }
        color.b = 1.0f;
        color.g = 1.0f;
        color.r = 1.0f;
        (*(void (**)(Argb181CE0 *))njSetConstantMaterialSlot)(&color);
        njDrawSprite2D(&sprite, 10, -16.0f, 0x22);
        njControl3D(0);
    }
}
