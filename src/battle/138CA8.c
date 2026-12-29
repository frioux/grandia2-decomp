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

extern Popup *btlHudMissMarkers[];
extern u8 btlHudMissSprite[];
extern void UtilWorldToScreen(s32, Vec3f *, Vec2f *);
extern void BtlSpriteDraw(Style *, u8 *, f32, f32, f32);

void BtlHudMissMarkersDraw(void) {
    Style style;
    Vec2f screen;
    Vec3f world;
    s32 i;

    style.unk8 = 0;
    style.unkC = 0;
    style.height = 1.25f;
    style.width = 1.25f;
    for (i = 0; i < 12; i++) {
        Popup *popup = btlHudMissMarkers[i];

        if (popup != 0 && popup->type > 0) {
            world.x = popup->x;
            world.z = popup->z;
            world.y = 20.0f;
            UtilWorldToScreen(0, &world, &screen);
            switch (popup->type) {
            case 1: {
                f32 t = popup->timer * 0.05f;

                SLOT(void (*)(s32, u32), 0x1009F4)(5, ((s32)(t * 255.0f) << 24) | 0xFFFFFF);
                t = 1.0f - t;
                t = t * t * 70.0f;
                BtlSpriteDraw(&style, btlHudMissSprite, screen.x, screen.y - t, 0.43103445f);
                break;
            }
            case 2:
                if (popup->timer < 0x20) {
                    SLOT(void (*)(s32, u32), 0x1009F4)(5, 0xFFFFFFFF);
                } else {
                    SLOT(void (*)(s32, u32), 0x1009F4)(5, ((s32)((0x40 - popup->timer) * 0xFF * 0.03125f) << 24) | 0xFFFFFF);
                }
                BtlSpriteDraw(&style, btlHudMissSprite, screen.x, screen.y, 0.43103445f);
                break;
            }
        }
    }
}
