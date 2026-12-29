#include "common.h"
#include "slots.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec;
typedef struct {
    f32 x;
    f32 y;
} Point;
typedef struct {
    s32 kind;
    s32 time;
    s32 value;
    Vec world;
    f32 rise;
    f32 scale;
    Point screen;
    Point push;
} Popup;
typedef struct {
    f32 width;
    f32 height;
    s32 unk8;
    s32 unkC;
    u8 unk10[0x10];
} Glyph;
typedef struct {
    u8 unk0[0x20];
} Sprite;
extern Popup btlHudDamageNums[];
extern Sprite btlHudCriticalSprite;
extern Sprite btlHudCancelSprite;
extern Sprite btlHudCancelResistSprite;
extern Sprite btlHudDamageDigitSprites[];
extern Sprite btlHudSuffixSpritesByKind[];
extern Sprite btlHudMpSuffixSprite;
extern void UtilWorldToScreen(s32, Vec *, Point *);
extern s32 UtilSplitDigits(s32, s32 *);
extern void BtlSpriteDraw(Glyph *, Sprite *, f32, f32, f32);

void BtlHudDamageNumsDraw(void) {
    Glyph glyph;
    s32 digits[8];
    s32 i;
    Popup *popup = btlHudDamageNums;
    glyph.unk8 = 0;
    glyph.unkC = 0;
    for (i = 0; i < 32; i++, popup++) {
        s32 color;
        f32 x;
        f32 y;
        s32 n;
        s32 kind;
        if ((popup->kind == 0) || (popup->time < 0)) {
            continue;
        }
        UtilWorldToScreen(0, &popup->world, &popup->screen);
        color = -1;
        popup->screen.y += 64.0f;
        if ((popup->kind & 0xF) <= 3) {
            color = 0xFFE0C000;
        }
        if (popup->time >= 0x21) {
            color &= 0xFFFFFF;
            color |= (((s32)(((64.0f - popup->time) * 0.03125f) * 255.0f)) << 24);
        }
        njSetQuadTexture(0, color);
        if (popup->kind & 0x2000) {
            if (popup->time < 0x20) {
                glyph.width = 1.3f;
                glyph.height = popup->scale;
            } else {
                glyph.width = glyph.height = popup->scale + 0.3f;
            }
            y = popup->screen.y + popup->rise;
        } else {
            glyph.width = (glyph.height = popup->scale);
            y = (popup->screen.y + popup->rise) - (popup->scale * 12.0f);
        }
        n = UtilSplitDigits(popup->value, digits);
        x = popup->screen.x - ((((8 - n) * 15.0f) * glyph.width) * 0.5f);
        for (; n < 8; n++) {
            BtlSpriteDraw(&glyph, &btlHudDamageDigitSprites[digits[n]], x + popup->push.x, y + popup->push.y, 1.0f / 2.2f);
            x += glyph.width * 15.0f;
        }
        color |= 0xFF;
        (*((void (**)(u32))njSetQuadTextureColorSlot))(color | 0xFFFF00);
        kind = popup->kind & 0xF;
        if (((u32)(kind - 2)) < 2) {
            BtlSpriteDraw(&glyph, &btlHudSuffixSpritesByKind[kind], x - ((glyph.width * 15.0f) * 0.33f),
                y + ((glyph.height * 24.0f) * 0.5f), 1.0f / 2.18f);
        } else if (popup->kind & 0x4000) {
            BtlSpriteDraw(&glyph, &btlHudMpSuffixSprite, x - ((glyph.width * 15.0f) * 0.33f), y + ((glyph.height * 24.0f) * 0.5f),
                1.0f / 2.18f);
        }
        if (popup->kind & 0x200) {
            if (popup->time < 10) {
                f32 t = popup->time * 0.1f;
                glyph.height = t;
                glyph.width = (((1.0f - t) * (1.0f - t)) * 4.0f) + 1.0f;
            } else {
                glyph.height = 1.0f;
                glyph.width = 1.0f;
            }
            BtlSpriteDraw(&glyph, &btlHudCriticalSprite, popup->screen.x, popup->screen.y - 48.0f, 1.0f / 2.2f);
        }
        if ((popup->kind & 0x100) && (popup->time >= 5)) {
            if (popup->time < 0x18) {
                f32 t = (popup->time - 4) * 0.05f;
                glyph.height = 1.0f;
                glyph.width = t * t;
            } else {
                glyph.height = 1.0f;
                glyph.width = 1.0f;
            }
            BtlSpriteDraw(&glyph, &btlHudCancelSprite, popup->screen.x, popup->screen.y, 1.0f / 2.2f);
        } else if (popup->kind & 0x800) {
            if (popup->time < 48.0f) {
                s32 fade = -1;
                f32 top;
                if (popup->time >= 0x21) {
                    fade &= 0xFFFFFF;
                    fade |= ((s32)(((48.0f - popup->time) * 0.0625f) * 255.0f)) << 24;
                }
                (*((void (**)(u32))njSetQuadTextureColorSlot))(fade);
                glyph.height = 1.0f;
                glyph.width = 1.0f;
                top = popup->screen.y;
                if ((popup->time < 0x18) && (popup->time & 1)) {
                    if (popup->time & 2) {
                        top += ((24.0f - (popup->time & 0xFC)) / 24.0f) * 32.0f;
                    } else {
                        top -= ((24.0f - (popup->time & 0xFC)) / 24.0f) * 32.0f;
                    }
                }
                BtlSpriteDraw(&glyph, &btlHudCancelResistSprite, popup->screen.x, top, 1.0f / 2.2f);
            }
        }
    }
}
