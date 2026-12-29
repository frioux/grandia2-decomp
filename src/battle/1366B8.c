#include "common.h"

#define SLOT(type, address) ((type)*(s32 *)(address))

typedef struct {
    s32 value;
    f32 slide;
    f32 y;
    f32 width;
    s32 timer;
    s32 count;
    s32 bonus;
    s32 kind;
    s32 name;
} Popup;
typedef struct {
    f32 scaleX;
    f32 scaleY;
    s32 unk8;
    s32 unkC;
    u8 unk10[0x10];
} Sprite;

extern u8 btlFxTexList[];
extern u8 *btlMenuTextures;
extern u8 D_00168380[][0x20];
extern u8 D_001684C0[];
extern u8 D_001684E0[][0x20];
extern u8 D_00168660[];
extern u8 D_001695D8[][0x20];
extern u8 D_001696B8[][0x20];
extern s32 UtilSplitDigits(s32, s32 *);
extern void BtlSpriteDraw(Sprite *, u8 *, f32, f32, f32);

void BtlHudComboPopupsDraw(Popup *popups) {
    Sprite sprite;
    s32 digits[8];
    s32 others[8];
    s32 i;
    s32 j;
    s32 k;
    f32 x;

    sprite.unk8 = 0;
    sprite.unkC = 0;
    sprite.scaleX = sprite.scaleY = 1.0f;
    for (i = 0; i < 8; i++, popups++) {
        if (popups->value <= 0) {
            continue;
        }
        if (popups->kind >= 4) {
            SLOT(void (*)(s32, u32), 0x1009F4)(1, 0xFFFFFFFF);
            x = 20.0f;
            if (popups->timer < 0x10) {
                x = (1.0f - SLOT(f32 (*)(s32), 0x100A44)(popups->timer << 10)) * popups->slide + 20.0f;
            }
            BtlSpriteDraw(&sprite, D_001696B8[popups->name], x, popups->y - 12.0f, 0.41666666f);
        } else {
            x = 620.0f;
            SLOT(void (*)(u8 *), 0x100A14)(btlMenuTextures);
            SLOT(void (*)(s32, u32), 0x1009F4)(3, 0xFFFFFFFF);
            if (popups->timer < 0x10) {
                x = (1.0f - SLOT(f32 (*)(s32), 0x100A44)(popups->timer << 10)) * popups->slide + 620.0f;
            }
            BtlSpriteDraw(&sprite, D_001695D8[popups->name], x - 24.0f, popups->y - 12.0f, 0.41666666f);
            SLOT(void (*)(u8 *), 0x100A14)(btlFxTexList);
        }
        SLOT(void (*)(s32, u32), 0x1009F4)(0, 0xFFFFFFFF);
        x += popups->width;
        if (popups->count >= 2) {
            for (k = UtilSplitDigits(popups->count, digits); k < 8; k++) {
                BtlSpriteDraw(&sprite, D_00168380[digits[k]], x, popups->y, 0.42016804f);
                x += 16.0f;
            }
            x += 8.0f;
            BtlSpriteDraw(&sprite, D_001684C0, x, popups->y, 0.42016804f);
            x += 32.0f;
        }
        for (j = UtilSplitDigits(popups->bonus, others); j < 8; j++) {
            BtlSpriteDraw(&sprite, D_001684E0[others[j]], x, popups->y, 0.42016804f);
            x += 15.0f;
        }
        BtlSpriteDraw(&sprite, D_00168660, x + 4.0f, popups->y, 0.42016804f);
    }
}
