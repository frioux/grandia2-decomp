#include "common.h"
#include "slots.h"

typedef struct {
    s32 kind;
    s32 frames;
} Status;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct {
    f32 scaleX;
    f32 scaleY;
    s32 angle;
    u32 flags;
    s32 colour;
    s32 specular;
} Style;

extern Status *btlHudStatusIcons[];
extern u8 btlHudStatusIconSprites[][0x20];
extern Vec3f *UnitPartPosition(u32, s32);
extern void UtilWorldToScreen(s32, Vec3f *, f32 *);
extern void BtlSpriteDraw(Style *, void *, f32, f32, f32);

void BtlHudStatusIconsDraw(void) {
    Style style;
    f32 screen[4];
    s32 i;

    style.angle = 0;
    style.flags = 0;
    ((void (*)(s32, u32)) * (s32 *)njSetQuadTextureSlot)(1, 0x80FFFFFF);
    for (i = 0; i < 12; i++) {
        Status *status = btlHudStatusIcons[i];

        if (status != 0 && status->frames >= 0 && status->kind < 8) {
            f32 alpha;

            UtilWorldToScreen(0, UnitPartPosition(i, 1), screen);
            screen[1] -= 64.0f;
            alpha = 1.0f - status->frames / 160.0f;
            style.scaleX = style.scaleY = alpha;
            BtlSpriteDraw(&style, btlHudStatusIconSprites[status->kind], screen[0], screen[1], 0.4273504f);
        }
    }
}
