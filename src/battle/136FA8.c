#include "common.h"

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
extern Gauge D_0016FF50[];
extern Actor D_00161B18[];
extern Sprite D_00168380[];
extern Sprite D_001684C0;
extern s32 *UnitPartPosition(s32, s32);
extern s32 func_0010BAF0(s32, s32 *);
extern void func_0010E080(s32, s32 *, Point *);
extern void func_00118B08(Glyph *, Sprite *, f32, f32, f32);

#define SetColor (*(void (**)(s32, u32))0x1009F4)
#define DrawQuad (*(void (**)(Quad *, f32))0x100600)
#define Sin (*(f32 (**)(s32))0x100A44)

/* Draws each unit's health bar and the number floating off it. */
void func_00136FA8(void) {
    Gauge *gauge = D_0016FF50;
    Point screen;
    Quad quad;
    Glyph glyph;
    s32 digits[8];
    s32 i;
    Actor *actors;
    for (i = 0; i < 12; i++, gauge++) {
        if (((gauge->amount >= 0) && (D_00161B18[i].alpha > 0.0f)) && (D_00161B18[i].flags & 1)) {
            SetColor(0, (((s32) (D_00161B18[i].alpha * 255.0f)) << 24) | 0xFFFFFF);
            actors = D_00161B18;
            func_0010E080(0, UnitPartPosition(i, 1), &screen);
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
                glyph.height = gauge->pop * (Sin(gauge->time << 12) + 1.0f);
                n = func_0010BAF0(gauge->amount, digits);
                x = screen.x - ((((8 - n) * 16.0f) * glyph.width) * 0.5f);
                for (; n < 8; n++) {
                    func_00118B08(&glyph, &D_00168380[digits[n]], x, screen.y - 12.0f, 0.41666666f);
                    x += glyph.width * 16.0f;
                }
                glyph.height = gauge->pop;
                func_00118B08(&glyph, &D_001684C0, x + 8.0f, screen.y - 12.0f, 0.41666666f);
            }
        }
    }
}

/* Counts damage on a unit's bar. A negative amount only holds it on screen. */
void func_00137438(s32 amount, Actor *unit) {
    Gauge *gauge = &D_0016FF50[unit->id];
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
