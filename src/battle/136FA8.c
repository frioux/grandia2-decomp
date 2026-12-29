#include "common.h"
#include "slots.h"

typedef struct  {
    f32 x;
    f32 y;
} Point;
typedef struct  {
    f32 x0;
    f32 y0;
    f32 x1;
    f32 y1;
    f32 u0;
    f32 v0;
    f32 u1;
    f32 v1;
} Quad;
typedef struct  {
    f32 width;
    f32 height;
    s32 unk8;
    s32 unkC;
    u8 unk10[0x10];
} Glyph;
typedef struct  {
    s32 amount;
    s32 bar;
    s32 lost;
    f32 pop;
    f32 shown;
    s32 time;
    s32 visible;
} Gauge;
typedef struct  {
    s32 id;
    u8 unk4[4];
    u32 flags;
    f32 alpha;
    u8 unk10[0x120];
    s32 maxHp;
    s32 hp;
    u8 unk138[0x11C];
} Actor;
typedef struct  {
    u8 unk0[0x20];
} Sprite;
extern Gauge btlHudUnitGauges[];
extern Actor btlUnits[];
extern Sprite btlHudHitDigitSprites[];
extern Sprite btlHudHitsSprite;
extern s32 *UnitPartPosition(s32, s32);
extern s32 UtilSplitDigits(s32, s32 *);
extern void UtilWorldToScreen(s32, s32 *, Point *);
extern void BtlSpriteDraw(Glyph *, Sprite *, f32, f32, f32);

#define DrawQuad (*(void (**)(Quad *, f32))njDrawQuadTextureSlot)

/* Draws each unit's health bar and the number floating off it. */
void DamageGaugesDraw(void) {
    Gauge *gauge = btlHudUnitGauges;
    Point screen;
    Quad quad;
    Glyph glyph;
    s32 digits[8];
    s32 i;
    Actor *actors;
    for (i = 0; i < 12; i++, gauge++) {
        if (((gauge->amount >= 0) && (btlUnits[i].alpha > 0.0f)) && (btlUnits[i].flags & 1)) {
            njSetQuadTexture(0, (((s32) (btlUnits[i].alpha * 255.0f)) << 24) | 0xFFFFFF);
            actors = btlUnits;
            UtilWorldToScreen(0, UnitPartPosition(i, 1), &screen);
            screen.x -= 41.0f;
            screen.y += 48.0f;
            if ((gauge->bar > 0) || (gauge->visible > 0)) {
                s32 max = actors[i].maxHp;
                f32 width = ((((f32) (max - gauge->lost)) / max) * 76.0f) + 4.0f;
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
                if ((quad.x1 - screen.x) < gauge->shown) {
                    quad.v0 = 0.8125f;
                    quad.v1 = 0.90234375f;
                    quad.u0 = gauge->shown * 0.00390625f;
                    quad.x0 = screen.x + gauge->shown;
                    DrawQuad(&quad, depth);
                }
                quad.v0 = 0.90625f;
                quad.v1 = 0.99609375f;
                quad.u0 = gauge->shown * 0.00390625f;
                quad.u1 = 0.328125f;
                quad.x0 = screen.x + gauge->shown;
                quad.x1 = screen.x + 84.0f;
                DrawQuad(&quad, depth);
            }
            if (gauge->amount >= 2) {
                f32 rest = 1.0f - gauge->pop;
                f32 x;
                s32 n;
                glyph.unk8 = 0;
                glyph.unkC = 0;
                glyph.width = ((rest * rest) * 4.0f) + 1.0f;
                glyph.height = gauge->pop * (njSin(gauge->time << 12) + 1.0f);
                n = UtilSplitDigits(gauge->amount, digits);
                x = screen.x - ((((8 - n) * 16.0f) * glyph.width) * 0.5f);
                for (; n < 8; n++) {
                    BtlSpriteDraw(&glyph, &btlHudHitDigitSprites[digits[n]], x, screen.y - 12.0f, 0.41666666f);
                    x += glyph.width * 16.0f;
                }
                glyph.height = gauge->pop;
                BtlSpriteDraw(&glyph, &btlHudHitsSprite, x + 8.0f, screen.y - 12.0f, 0.41666666f);
            }
        }
    }
}

/* Counts damage on a unit's bar. A negative amount only holds it on screen. */
void DamageGaugeAdd(s32 amount, Actor *unit) {
    Gauge *gauge = &btlHudUnitGauges[unit->id];
    s32 hits = gauge->amount;

    if (hits <= 0) {
        gauge->bar = 0;
        hits = 0;
        gauge->lost = unit->hp;
        gauge->shown = (f32)(unit->maxHp - gauge->lost) / (f32)unit->maxHp * 76.0f + 4.0f;
        gauge->amount = 0;
        gauge->pop = 0;
        gauge->visible = 0;
    }
    if (amount >= 0) {
        gauge->amount = hits + 1; /* matching quirk */
        hits++;
        gauge->bar += amount;
    } else {
        gauge->visible = 0x60;
    }
    if (hits >= 3) {
        gauge->time = 0xC;
    } else {
        gauge->time = 0;
    }
}
