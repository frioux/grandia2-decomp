/* The health bar and hit count beside a unit being attacked. */
#include "common.h"
#include "btl_hud.h"
#include "btl_actor.h"
#include "slots.h"

#define DrawQuad (*(void (**)(Quad *, f32))njDrawQuadTextureSlot)

typedef struct {
    f32 x0;
    f32 y0;
    f32 x1;
    f32 y1;
    f32 u0;
    f32 v0;
    f32 u1;
    f32 v1;
} Quad;

extern Actor btlUnits[];
extern HudSprite btlHudHitDigitSprites[];
extern HudSprite btlHudHitsSprite;
extern s32 *UnitPartPosition(s32, s32);
extern s32 UtilSplitDigits(s32, s32 *);
extern void UtilWorldToScreen(s32, s32 *, HudPoint *);
extern void BtlSpriteDraw(HudStyle *, HudSprite *, f32, f32, f32);

void BtlHudGaugeUpdate(void) {
    s32 i;
    f32 target;

    HudGauge *p = btlHudUnitGauges;

    for (i = 0; i < 12; i++, p++) {
        if (p->hits < 0) {
            continue;
        }
        target = (f32)(btlUnits[i].sheet.maxHp - btlUnits[i].sheet.hp) / (f32)btlUnits[i].sheet.maxHp * 76.0f + 4.0f;
        if (target < p->width) {
            p->width -= 2.0f;
            if (p->width < target) {
                p->width = target;
            }
        } else if (p->width < target) {
            p->width += 2.0f;
            if (target < p->width) {
                p->width = target;
            }
        }
        if (p->hits >= 2) {
            if (p->pop < 1.0f) {
                p->pop += 0.1f;
            } else {
                p->pop = 1.0f;
            }
        }
        if (p->flash > 0) {
            p->flash--;
        }
        if (p->hold > 0) {
            p->hold--;
            if (p->hits == 0 && p->hold <= 0) {
                p->hits = -1;
            }
        }
    }
}

/* Draws each unit's health bar and the number floating off it. */
void DamageGaugesDraw(void) {
    HudGauge *gauge = btlHudUnitGauges;
    HudPoint screen;
    Quad quad;
    HudStyle glyph;
    s32 digits[8];
    s32 i;
    Actor *actors;
    for (i = 0; i < 12; i++, gauge++) {
        if (((gauge->hits >= 0) && (btlUnits[i].fade > 0.0f)) && (btlUnits[i].visible & 1)) {
            njSetQuadTexture(0, (((s32) (btlUnits[i].fade * 255.0f)) << 24) | 0xFFFFFF);
            actors = btlUnits;
            UtilWorldToScreen(0, UnitPartPosition(i, 1), &screen);
            screen.x -= 41.0f;
            screen.y += 48.0f;
            if ((gauge->damage > 0) || (gauge->hold > 0)) {
                s32 max = actors[i].sheet.maxHp;
                f32 width = ((((f32) (max - gauge->startHealth)) / max) * 76.0f) + 4.0f;
                f32 depth = (-1.0f) / ((i * 0.01f) + (-2.4f));
                quad.y0 = screen.y;
                quad.x0 = screen.x;
                quad.x1 = screen.x + width;
                quad.u0 = 0.0f;
                quad.v0 = 0.71875f;
                quad.v1 = 0.80859375f;
                quad.y1 = screen.y + 24.0f;
                quad.u1 = width * 0.00390625f;
                DrawQuad(&quad, depth);
                if ((quad.x1 - screen.x) < gauge->width) {
                    quad.v0 = 0.8125f;
                    quad.v1 = 0.90234375f;
                    quad.u0 = gauge->width * 0.00390625f;
                    quad.x0 = screen.x + gauge->width;
                    DrawQuad(&quad, depth);
                }
                quad.v0 = 0.90625f;
                quad.v1 = 0.99609375f;
                quad.u0 = gauge->width * 0.00390625f;
                quad.u1 = 0.328125f;
                quad.x0 = screen.x + gauge->width;
                quad.x1 = screen.x + 84.0f;
                DrawQuad(&quad, depth);
            }
            if (gauge->hits >= 2) {
                f32 rest = 1.0f - gauge->pop;
                f32 x;
                s32 n;
                glyph.angle = 0;
                glyph.flags = 0;
                glyph.scaleX = ((rest * rest) * 4.0f) + 1.0f;
                glyph.scaleY = gauge->pop * (njSin(gauge->flash << 12) + 1.0f);
                n = UtilSplitDigits(gauge->hits, digits);
                x = screen.x - ((((8 - n) * 16.0f) * glyph.scaleX) * 0.5f);
                for (; n < 8; n++) {
                    BtlSpriteDraw(&glyph, &btlHudHitDigitSprites[digits[n]], x, screen.y - 12.0f, 0.41666666f);
                    x += glyph.scaleX * 16.0f;
                }
                glyph.scaleY = gauge->pop;
                BtlSpriteDraw(&glyph, &btlHudHitsSprite, x + 8.0f, screen.y - 12.0f, 0.41666666f);
            }
        }
    }
}

/* Counts damage on a unit's bar. A negative amount only holds it on screen. */
void DamageGaugeAdd(s32 amount, Actor *unit) {
    HudGauge *gauge = &btlHudUnitGauges[unit->index];
    s32 hits = gauge->hits;

    if (hits <= 0) {
        gauge->damage = 0;
        hits = 0;
        gauge->startHealth = unit->sheet.hp;
        gauge->width = (f32)(unit->sheet.maxHp - gauge->startHealth) / (f32)unit->sheet.maxHp * 76.0f + 4.0f;
        gauge->hits = 0;
        gauge->pop = 0;
        gauge->hold = 0;
    }
    if (amount >= 0) {
        gauge->hits = hits + 1; /* matching quirk */
        hits++;
        gauge->damage += amount;
    } else {
        gauge->hold = 0x60;
    }
    if (hits >= 3) {
        gauge->flash = 0xC;
    } else {
        gauge->flash = 0;
    }
}
