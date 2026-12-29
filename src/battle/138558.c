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
    s32 stat;
    s32 timer;
} Popup;

typedef struct {
    f32 x;
    f32 y;
} Vec2f;

typedef struct {
    u8 unk0[0x48];
    s32 state;
    u8 unk4C[0x1BC];
    s32 stats[4];
    u8 unk218[0x3C];
} Unit;

typedef struct {
    u8 unk0[0x20];
} Sprite;

extern Popup *btlHudStatChanges[];
extern Unit btlUnits[];
extern Sprite btlHudStatChangeSprites[];
extern Sprite btlHudStatDownSprite;
extern Sprite btlHudStatAmountSprites[];
extern void *UnitPartPosition(s32, s32);
extern void UtilWorldToScreen(s32, void *, Vec2f *);
extern void BtlSpriteDraw(Style *, Sprite *, f32, f32, f32);

void BtlHudStatChangesDraw(void) {
    Style style;
    Vec2f screen;
    s32 i;
    s32 value;

    style.unk8 = 0;
    style.unkC = 0;
    style.height = 1.0f;
    style.width = 1.0f;
    for (i = 0; i < 12; i++) {
        Popup *popup = btlHudStatChanges[i];

        if (popup != 0 && btlUnits[i].state >= 0x40 && popup->timer >= 0 && popup->stat < 4) {
            UtilWorldToScreen(0, UnitPartPosition(i, 1), &screen);
            screen.x += 32.0f;
            screen.y += 16.0f;
            SLOT(void (*)(s32, u32), 0x1009F4)(0, 0xFFFFFFFF);
            BtlSpriteDraw(&style, &btlHudStatChangeSprites[popup->stat], screen.x, screen.y, 0.41666666f);
            switch (popup->stat) {
            case 0:
                value = btlUnits[i].stats[0];
                break;
            case 1:
                value = btlUnits[i].stats[1];
                break;
            case 2:
                value = btlUnits[i].stats[2];
                break;
            case 3:
                value = btlUnits[i].stats[3];
                break;
            }
            if (value < 0) {
                SLOT(void (*)(s32, u32), 0x1009F4)(0, 0xFFC00020);
                value = -value;
                BtlSpriteDraw(&style, &btlHudStatDownSprite, screen.x, screen.y + 8.0f, 0.4237288f);
            }
            BtlSpriteDraw(&style, &btlHudStatAmountSprites[value], screen.x, screen.y + 8.0f, 0.42016804f);
        }
    }
}
