/* The damage and healing numbers that fly off units. */
#include "common.h"
#include "btl_hud.h"
#include "slots.h"
#include "btl_actor.h"

extern s32 btlActingUnit;
extern void UtilWorldToScreen(s32, HudVec *, HudPoint *);
extern HudSprite btlHudCriticalSprite;
extern HudSprite btlHudCancelSprite;
extern HudSprite btlHudCancelResistSprite;
extern HudSprite btlHudDamageDigitSprites[];
extern HudSprite btlHudSuffixSpritesByKind[];
extern HudSprite btlHudMpSuffixSprite;
extern s32 UtilSplitDigits(s32, s32 *);
extern void BtlSpriteDraw(HudStyle *, HudSprite *, f32, f32, f32);

inline static f32 Abs(f32 value) {
    return __builtin_fabsf(value);
}

void BtlHudDamageNumsUpdate(void) {
    HudNumber *popup = btlHudDamageNums;
    s32 i;
    s32 j;
    for (i = 0; i < 32; i++, popup++) {
        if (popup->kind == 0) {
            continue;
        }
        if (popup->time < 0) {
            if (btlActingUnit != 0xC) {
                continue;
            }
            popup->time = 0;
        }
        if (popup->kind & 0x1000) {
            if ((popup->time < 0x18) && (popup->time & 1)) {
                if (popup->time & 2) {
                    popup->rise += ((24.0f - (popup->time & 0xFC)) / 24.0f) * 16.0f;
                } else {
                    popup->rise -= ((24.0f - (popup->time & 0xFC)) / 24.0f) * 16.0f;
                }
            }
            if (popup->time >= 0x21) {
                popup->scale = ((popup->time - 0x20) * 0.015625f) + 2.0f;
            }
        } else if (popup->kind & 0x2000) {
            if (popup->time < 0x20) {
                f32 sine = njSin(popup->time << 9);

                popup->rise = -48.0f - sine * 48.0f;
                sine = 1.0f - (1.0f - sine) * (1.0f - sine);
                popup->scale = njCos((s32)(sine * 163840.0f + 32768.0f));
            } else {
                popup->scale = 1.0f - ((popup->time - 32.0f) * 0.0078125f);
            }
        } else {
            if (popup->time < 0x1C) {
                popup->rise += (popup->time * 0.5f) + (-10.0f);
            }
            popup->scale = (popup->time * 0.015625f) + 1.0f;
        }
        if ((++popup->time) >= 0x41) {
            popup->kind = 0;
        }
        if (popup->scale != 0.0f) {
            f32 size;
            f32 width;
            f32 count;
            f32 sumX;
            f32 sumY;
            UtilWorldToScreen(0, &popup->world, &popup->screen);
            sumX = count = sumY = 0.0f;
            size = Abs(popup->value);
            popup->screen.y += 64.0f;
            if (size >= 1000.0f) {
                width = (popup->scale * 12.0f) * 4.0f;
            } else if (size >= 100.0f) {
                width = (popup->scale * 12.0f) * 3.0f;
            } else if (size >= 10.0f) {
                width = 2.0f * (popup->scale * 12.0f);
            } else {
                width = popup->scale * 12.0f;
            }
            for (j = 0; j < 32; j++) {
                if (((j != i) && (btlHudDamageNums[j].kind != 0)) && (btlHudDamageNums[j].time >= 0)) {
                    f32 x = btlHudDamageNums[j].screen.x + btlHudDamageNums[j].push.x;
                    f32 y = (btlHudDamageNums[j].screen.y + btlHudDamageNums[j].push.y) + btlHudDamageNums[j].rise;
                    f32 dy = (((popup->screen.y + popup->push.y) + popup->rise) - y) * ((popup->scale * 24.0f) / width);
                    f32 dx = (popup->screen.x + popup->push.x) - x;
                    if (njSqrt((dx * dx) + (dy * dy)) < width) {
                        sumX += x;
                        sumY += y;
                        count += 1.0f;
                    }
                }
            }
            if (count > 0.0f) {
                f32 length;

                sumY = (((popup->screen.y + popup->push.y) + popup->rise) - (sumY / count)) *
                       ((popup->scale * 24.0f) / width);
                sumX = (popup->screen.x + popup->push.x) - (sumX / count);
                length = njSqrt((sumX * sumX) + (sumY * sumY));
                if (length > 1.0f) {
                    popup->push.x += 2.0f * (sumX / length);
                    popup->push.y += 2.0f * (sumY / length);
                } else {
                    popup->push.y -= 2.0f;
                }
            }
        }
    }
}

void BtlHudDamageNumsDraw(void) {
    HudStyle glyph;
    s32 digits[8];
    s32 i;
    HudNumber *popup = btlHudDamageNums;
    glyph.angle = 0;
    glyph.flags = 0;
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
                glyph.scaleX = 1.3f;
                glyph.scaleY = popup->scale;
            } else {
                glyph.scaleX = glyph.scaleY = popup->scale + 0.3f;
            }
            y = popup->screen.y + popup->rise;
        } else {
            glyph.scaleX = (glyph.scaleY = popup->scale);
            y = (popup->screen.y + popup->rise) - (popup->scale * 12.0f);
        }
        n = UtilSplitDigits(popup->value, digits);
        x = popup->screen.x - ((((8 - n) * 15.0f) * glyph.scaleX) * 0.5f);
        for (; n < 8; n++) {
            BtlSpriteDraw(&glyph, &btlHudDamageDigitSprites[digits[n]], x + popup->push.x, y + popup->push.y, 1.0f / 2.2f);
            x += glyph.scaleX * 15.0f;
        }
        color |= 0xFF;
        (*((void (**)(u32))njSetQuadTextureColorSlot))(color | 0xFFFF00);
        kind = popup->kind & 0xF;
        if (((u32)(kind - 2)) < 2) {
            BtlSpriteDraw(&glyph, &btlHudSuffixSpritesByKind[kind], x - ((glyph.scaleX * 15.0f) * 0.33f),
                y + ((glyph.scaleY * 24.0f) * 0.5f), 1.0f / 2.18f);
        } else if (popup->kind & 0x4000) {
            BtlSpriteDraw(&glyph, &btlHudMpSuffixSprite, x - ((glyph.scaleX * 15.0f) * 0.33f), y + ((glyph.scaleY * 24.0f) * 0.5f),
                1.0f / 2.18f);
        }
        if (popup->kind & 0x200) {
            if (popup->time < 10) {
                f32 t = popup->time * 0.1f;
                glyph.scaleY = t;
                glyph.scaleX = (((1.0f - t) * (1.0f - t)) * 4.0f) + 1.0f;
            } else {
                glyph.scaleY = 1.0f;
                glyph.scaleX = 1.0f;
            }
            BtlSpriteDraw(&glyph, &btlHudCriticalSprite, popup->screen.x, popup->screen.y - 48.0f, 1.0f / 2.2f);
        }
        if ((popup->kind & 0x100) && (popup->time >= 5)) {
            if (popup->time < 0x18) {
                f32 t = (popup->time - 4) * 0.05f;
                glyph.scaleY = 1.0f;
                glyph.scaleX = t * t;
            } else {
                glyph.scaleY = 1.0f;
                glyph.scaleX = 1.0f;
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
                glyph.scaleY = 1.0f;
                glyph.scaleX = 1.0f;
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

void BtlHudDamageNumSpawn(s32 value, HudVec *position, s32 flags) {
    HudNumber *p = btlHudDamageNums;
    s32 i;

    for (i = 0; i < 32; i++, p++) {
        if (p->kind == 0) {
            break;
        }
    }
    if (i < 32) {
        p->value = value;
        p->kind = flags;
        p->time = 0;
        p->world = *position;
        if (flags & 0x1000) {
            p->rise = -96.0f;
            p->scale = 2.0f;
        } else {
            p->rise = 0;
            if (flags & 0x2000) {
                p->scale = 1.3f;
            } else {
                p->scale = 1.0f;
            }
        }
        p->push.x = p->push.y = 0.0f;
    }
}
