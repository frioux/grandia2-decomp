/* Parked: score 150. Draws the status icons; the zeroing of the color tail is placed later than in the disc. */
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

extern Status *btlHudStatusIcons[];
extern u8 D_00168860[][0x20];
extern Vec3f *UnitPartPosition(u32, s32);
extern void UtilWorldToScreen(s32, Vec3f *, f32 *);
extern void BtlSpriteDraw(f32 *, void *, f32, f32, f32);

void BtlHudStatusIconsDraw(void) {
    f32 color[8];
    f32 screen[4];
    s32 i;

    njSetQuadTexture(1, 0x80FFFFFF);
    color[2] = 0;
    color[3] = 0;
    for (i = 0; i < 12; i++) {
        Status *status = btlHudStatusIcons[i];

        if (status != 0 && status->frames >= 0 && status->kind < 8) {
            f32 alpha;

            UtilWorldToScreen(0, UnitPartPosition(i, 1), screen);
            screen[1] -= 64.0f;
            alpha = 1.0f - status->frames / 160.0f;
            color[0] = color[1] = alpha;
            BtlSpriteDraw(color, D_00168860[status->kind], screen[0], screen[1], 0.4273504f);
        }
    }
}
