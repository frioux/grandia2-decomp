#include "common.h"

#define SLOT(type, address) ((type)*(s32 *)(address))

typedef struct {
    f32 width;
    f32 height;
    s32 unk8;
    s32 unkC;
    s32 unk10[4];
} Style;

typedef struct {
    s32 type;
    s32 timer;
    f32 x;
    f32 z;
} Popup;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct {
    f32 x;
    f32 y;
} Vec2f;

extern Popup *btlHudLabelMarks[];
extern u8 btlHudEvadeSprite[];
extern void UtilWorldToScreen(s32, Vec3f *, Vec2f *);
extern void BtlSpriteDraw(Style *, u8 *, f32, f32, f32);

void BtlHudLabelMarksDraw(void) {
    Style style;
    Vec2f screen;
    Vec3f world;
    s32 i;

    style.unk8 = 0;
    style.unkC = 0;
    style.height = 1.25f;
    style.width = 1.25f;
    for (i = 0; i < 12; i++) {
        Popup *popup = btlHudLabelMarks[i];

        if (popup != 0) {
            world.x = popup->x;
            world.z = popup->z;
            world.y = 100.0f;
            UtilWorldToScreen(0, &world, &screen);
            switch (popup->type) {
            case 0: {
                f32 t = popup->timer * 0.0625f;

                SLOT(void (*)(s32, u32), 0x1009F4)(5, ((s32)(t * 128.0f) << 24) | 0xFFFFFF);
                t = 1.0f - t;
                t = t * t * 200.0f;
                BtlSpriteDraw(&style, btlHudEvadeSprite, screen.x - t, screen.y, 0.43103445f);
                BtlSpriteDraw(&style, btlHudEvadeSprite, screen.x + t, screen.y, 0.43103445f);
                break;
            }
            case 1:
                if (popup->timer < 0x20) {
                    SLOT(void (*)(s32, u32), 0x1009F4)(5, 0xFFFFFFFF);
                } else {
                    SLOT(void (*)(s32, u32), 0x1009F4)(5, ((s32)((0x40 - popup->timer) * 0xFF * 0.03125f) << 24) | 0xFFFFFF);
                }
                BtlSpriteDraw(&style, btlHudEvadeSprite, screen.x, screen.y, 0.43103445f);
                break;
            }
        }
    }
}
