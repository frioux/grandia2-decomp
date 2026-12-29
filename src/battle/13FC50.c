#include "common.h"
#include "btl_panel.h"
#include "slots.h"

typedef struct {
    f32 width;
    f32 height;
    u8 unk8[0x18];
} Glyph;

typedef struct {
    f32 sx;
    f32 sy;
    s32 unk8;
    s32 unkC;
    u8 pad[0x10];
} Scale;

typedef struct {
    f32 u0;
    f32 v0;
    f32 u1;
    f32 v1;
} Uv;

typedef struct {
    f32 x0;
    f32 y0;
    f32 x1;
    f32 y1;
    Uv uv;
} Rect;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 ax;
    f32 ay;
    f32 bx;
    f32 by;
    f32 unk1C;
    f32 cx;
    f32 cy;
    f32 u;
    f32 unk30;
    f32 v;
    f32 w;
} Banner;

typedef struct {
    f32 a;
    f32 r;
    f32 g;
    f32 b;
} Tint;

typedef struct {
    s32 kind;
} Actor;

typedef struct {
    s32 state;
    s32 pages;
    u8 unk8[4];
    f32 slide;
    Actor *actor;
    s32 gauge;
    s32 bank;
    f32 open;
    s32 spin;
    s32 counts[5];
    u8 texture0[8];
    u8 texture1[8];
    u8 texture2[8];
    u8 unk50[0xD8];
    Panel name;
    Panel list;
    s32 items[200];
    s32 flags[200];
    s32 delay;
    s32 value;
    s32 trail;
} Select;

typedef struct {
    s32 mode;
    s32 page;
    s32 top[5];
    s32 cursor[5];
} Cursor;

typedef struct {
    u8 unk0[0x24];
    s8 counts[0x400];
} Save;

typedef struct {
    struct {
        s8 id;
        s8 count;
        u8 unk2[2];
    } spells[18];
} Egg;

typedef struct {
    u8 unk0;
    s8 type;
    u8 unk2[0x12];
    s16 cost;
    u8 unk16;
    s8 icon;
    u8 unk18[0x54];
} Move;

typedef struct {
    u8 unk0[0x3E];
    s8 icon;
    u8 unk3F[9];
    u32 effect;
    u8 unk4C[4];
} Item;

extern Select *btlUnitInfo;
extern Cursor btlSelectMenuMemory;
extern s32 btlFrameCount;
extern u8 btlFxTexList[];
extern void *btlMenuTextures;
extern Egg *btlEggSpells;
extern Save btlOptions;
extern s32 btlCmdListTextLong;
extern f32 btlUnitSpCostRate[];
extern f32 btlUnitMpCostRate[];
extern Glyph D_001680B0[];
extern Glyph D_001680D0[];
extern Glyph btlListPageGlyph[];
extern Glyph btlListLessGlyph[];
extern Glyph btlListMoreGlyph[];
extern Glyph btlMoveLevelGlyph[];
extern Glyph D_00168EA0[];
extern Glyph btlMoveTypeGlyph[];
extern s32 D_00169220[];
extern const Uv btlListDigitUv[];
extern Glyph btlItemIconGlyph[];
extern Item *gItems;
extern Move *gPartyMoves;
extern void WindowDraw(Panel *);
extern void BtlDrawNumber(s32, s32, Rect *, const Uv *, f32);
extern void BtlSpriteDraw(Scale *, Glyph *, f32, f32, f32);
extern void BtlMenuDrawCursorFrame(f32, f32, f32, f32, f32, f32);
extern f32 fabsf(f32);

#define DrawRect ((void (*)(Rect *, f32)) * (s32 *)njDrawQuadTextureSlot)
#define DrawBanner ((void (*)(Banner *)) * (s32 *)njDrawQuadTextureExSlot)
#define SetTint ((void (*)(Tint *)) * (s32 *)njSetConstantMaterialSlot)

#define SEL btlSelectMenuMemory
/* how many rows there are from the first shown one on */
#define LEFT (w->counts[SEL.page] - SEL.top[SEL.page])
/* used after `w->`: the entry under the cursor */
#define PICKED items[SEL.cursor[SEL.page]]
#define NAME_SCALE (1.0f / 1.98f)
#define LIST_SCALE (1.0f / 1.75f)
#define COST(move, rate) ((s32)floorf(gPartyMoves[move].cost * rate[w->actor->kind] + 0.001f))

/* Draws the list of items or moves, and what is chosen in it. */
void BtlUnitInfoDraw(void) {
    Select *w = btlUnitInfo;
    Panel *name;
    Panel *list;
    Rect rect;
    Banner banner;
    s32 color;

    if (w == 0 || w->state < 0x10 || w->state >= 0x20) {
        return;
    }
    if (w->PICKED > 0) {
        WindowDraw(&w->name);
    }
    WindowDraw(&btlUnitInfo->list);
    color = 0xFFFFFF;
    name = &btlUnitInfo->name;
    list = &btlUnitInfo->list;
    color |= (s32)(name->alpha * 255.0f) << 24;
    njQuadTextureStart(1);
    rect.uv.u1 = 0.93359375f;
    rect.uv.v1 = 0.75f;
    rect.uv.u0 = 0.0f;
    rect.uv.v0 = 0.0f;
    if (w->PICKED > 0) {
        njSetTexture(w->texture1);
        njSetQuadTexture(w->bank * 2, color);
        rect.x0 = name->x + 8.0f;
        rect.x1 = rect.x0 + 240.0f;
        rect.y0 = name->y + 32.0f;
        rect.y1 = rect.y0 + 24.0f;
        if (btlCmdListTextLong != 0) {
            rect.y0 += 50.0f;
            rect.y1 += 50.0f;
        }
        DrawRect(&rect, NAME_SCALE);
        njSetQuadTexture(w->bank * 2 + 1, color);
        rect.y0 += 24.0f;
        rect.y1 += 24.0f;
        DrawRect(&rect, NAME_SCALE);
    }
    njSetTexture(w->texture0);
    if (SEL.mode == 0 && SEL.page != 4) {
        njSetQuadTexture(0, color);
        rect.uv.u0 = 0.71875f;
        rect.uv.u1 = 0.99609375f;
        rect.x0 = name->x + 72.0f;
        rect.x1 = rect.x0 + 72.0f;
        rect.y0 = name->y + 4.0f;
        rect.y1 = rect.y0 + 24.0f;
        DrawRect(&rect, NAME_SCALE);
    }
    rect.x0 = w->trail * (2.0f / 3.0f) + 484.0f - (256 - w->value) * (4.0f / 3.0f);
    njSetQuadTexture(w->gauge, color);
    rect.x1 = rect.x0 + (256 - w->value) * (4.0f / 3.0f);
    rect.y0 = 80.0f;
    rect.y1 = 116.0f;
    rect.uv.u0 = 0.0f;
    rect.uv.u1 = (256 - w->value) * (1.0f / 256.0f);
    rect.uv.v1 = 0.84375f;
    DrawRect(&rect, NAME_SCALE);

    njSetTexture(w->texture2);
    banner.cx = banner.cy = banner.unk30 = banner.v = banner.ay = 0.0f;
    banner.u = 0.84375f;
    banner.w = 0.75f;
    banner.ax = 216.0f;
    banner.bx = -8.0f;
    banner.by = 24.0f;
    if (w->PICKED > 0) {
        njSetQuadTexture(SEL.cursor[SEL.page] - SEL.top[SEL.page] + w->bank * 6, color);
        banner.x = name->x + 24.0f - w->slide + 8.0f;
        banner.y = 108.0f;
        banner.z = (1.0f / 1.88f);
        DrawBanner(&banner);
    }
    {
        s32 i;
        s32 end;
        s32 *flags;

        banner.bx = 0.0f;
        banner.x = list->x + 4.0f + 24.0f;
        banner.y = list->y + 8.0f;
        banner.z = LIST_SCALE;
        i = w->bank * 6;
        flags = &w->flags[SEL.top[SEL.page]];
        end = LEFT <= 5 ? LEFT + i : i + 6;
        for (; i < end; i++, flags++) {
            if (*flags & 0x100) {
                njSetQuadTexture(i, (color & 0xFF000000) | 0x7F7F7F);
            } else {
                njSetQuadTexture(i, color);
            }
            DrawBanner(&banner);
            banner.y += 28.0f;
        }
    }
    njSetTexture(btlMenuTextures);
    njSetQuadTexture(3, color);
    {
        Rect number;

        number.x0 = name->x + 96.0f + 40.0f;
        number.y0 = name->y + 12.0f - 8.0f;
        if (SEL.mode == 0) {
            if (SEL.page != 4) {
                BtlDrawNumber(btlOptions.counts[w->PICKED], 2, &number, btlListDigitUv, NAME_SCALE);
            }
            if (w->PICKED >= 0x2BD && w->PICKED < 0x2C7) {
                Egg *egg = &btlEggSpells[w->PICKED - 0x2BC];
                f32 x = name->x;
                s32 total = 0;
                s32 i;

                for (i = 0; i < 18; i++) {
                    if (egg->spells[i].id > 0) {
                        total += (egg->spells[i].count > 0) * egg->spells[i].count;
                    }
                }
                number.x0 = x + 188.0f + 28.0f;
                BtlDrawNumber(total, 2, &number, btlListDigitUv, NAME_SCALE);
            }
        } else if (w->PICKED > 0) {
            if (SEL.page == 0) {
                BtlDrawNumber(COST(w->PICKED, btlUnitSpCostRate), 2, &number, btlListDigitUv, NAME_SCALE);
            } else {
                BtlDrawNumber(COST(w->PICKED, btlUnitMpCostRate), 2, &number, btlListDigitUv, NAME_SCALE);
            }
        }
        {
            s32 i;
            s32 end;
            s32 *item;

            number.y0 = list->y + 8.0f;
            i = w->bank * 6;
            item = &w->items[SEL.top[SEL.page]];
            end = LEFT <= 5 ? LEFT + i : i + 6;
            if (SEL.mode == 0) {
                for (; i < end; i++, item++) {
                    if (SEL.page != 4 && btlOptions.counts[*item] >= 2) {
                        const Uv *uv = &btlListDigitUv[25];
                        f32 off = btlListDigitUv[24].v1;

                        number.uv = *uv;
                        number.x0 = list->x + 4.0f + 24.0f + 212.0f - btlListDigitUv[24].u0;
                        number.x1 = list->x + 4.0f + 24.0f + 212.0f;
                        number.y0 -= off;
                        number.y1 = number.y0 + btlListDigitUv[24].v0;
                        DrawRect(&number, LIST_SCALE);
                        number.y0 += off;
                        number.x0 = list->x + 4.0f + 24.0f + 212.0f;
                        BtlDrawNumber(btlOptions.counts[*item], 2, &number, btlListDigitUv, LIST_SCALE);
                    }
                    number.y0 += 28.0f;
                }
            } else {
                for (; i < end; i++, item++) {
                    number.x0 = list->x + 4.0f + 24.0f + 212.0f + 24.0f;
                    if (*item > 0) {
                        if (SEL.page == 0) {
                            BtlDrawNumber(COST(*item, btlUnitSpCostRate), -2, &number, btlListDigitUv, LIST_SCALE);
                        } else {
                            BtlDrawNumber(COST(*item, btlUnitMpCostRate), -2, &number, btlListDigitUv, LIST_SCALE);
                        }
                    }
                    number.y0 += 28.0f;
                }
            }
        }
    }
    {
        Tint tint;
        Tint white;
        Scale scale;
        Panel *panel;

        scale.unk8 = 0;
        scale.unkC = 0;
        scale.sx = scale.sy = 1.0f;
        if (w->pages >= 2) {
            BtlSpriteDraw(&scale, btlListPageGlyph, 312.0f - fabsf((btlFrameCount & 0x1F) - 16.0f), 80.0f, LIST_SCALE);
            BtlSpriteDraw(&scale, &btlListPageGlyph[1], fabsf((btlFrameCount & 0x1F) - 16.0f) + 584.0f, 80.0f, LIST_SCALE);
        }
        if (SEL.top[SEL.page] > 0) {
            BtlSpriteDraw(&scale, btlListLessGlyph, list->x - 32.0f + 8.0f - (btlFrameCount & 0xF), list->y + 88.0f - 16.0f,
                1.0f / 1.73f);
        }
        if (SEL.top[SEL.page] + 6 < w->counts[SEL.page]) {
            BtlSpriteDraw(&scale, btlListMoreGlyph, list->x + 272.0f - 8.0f + (btlFrameCount & 0xF), list->y + 88.0f - 16.0f,
                1.0f / 1.73f);
        }
        if (SEL.mode == 0) {
            if (gItems[w->PICKED].effect != 0xFFFFFFFF) {
                BtlSpriteDraw(&scale, &D_00168EA0[D_00169220[((s8 *)gItems + gItems[w->PICKED].effect)[1]]],
                    name->x + 176.0f, name->y + 4.0f, NAME_SCALE);
            }
            if (w->PICKED >= 0x2BD && w->PICKED < 0x2C7) {
                njSetTexture(btlFxTexList);
                njSetQuadTexture(4, color);
                BtlSpriteDraw(&scale, btlMoveLevelGlyph, name->x + 188.0f, name->y + 4.0f, 1.0f / 1.9f);
                njSetTexture(btlMenuTextures);
            }
        } else if (w->PICKED > 0) {
            f32 x;
            f32 z;
            s32 i;

            BtlSpriteDraw(&scale, &D_00168EA0[D_00169220[gPartyMoves[w->PICKED].icon]], name->x + 176.0f,
                name->y + 4.0f, NAME_SCALE);
            if (SEL.page == 0) {
                BtlSpriteDraw(&scale, D_001680D0, name->x + 96.0f, name->y + 12.0f, NAME_SCALE);
            } else {
                BtlSpriteDraw(&scale, D_001680B0, name->x + 96.0f, name->y + 12.0f, NAME_SCALE);
            }
            njSetTexture(btlFxTexList);
            z = -1.9f;
            njSetQuadTexture(4, color);
            x = name->x + 8.0f;
            for (i = 0; i < (w->flags[SEL.cursor[SEL.page]] & 0xF); i++) {
                s32 angle = (w->spin << 10) - i * 0x3000;
                if (w->open >= 1.0f && angle > 0) {
                    BtlSpriteDraw(&scale, btlMoveLevelGlyph, x + njSin(angle) * 1.5f,
                        name->y + 4.0f + (njCos(angle) - 1.0f) * 4.0f, -1.0f / z);
                } else {
                    BtlSpriteDraw(&scale, btlMoveLevelGlyph, x, name->y + 4.0f, -1.0f / z);
                }
                x += njSin((s32)(w->open * 16384.0f)) * 14.0f;
                z -= 0.02f;
            }
            njSetTexture(btlMenuTextures);
        }
        {
            s32 i;
            s32 end;
            s32 *item;

            f32 y;
            item = &w->items[SEL.top[SEL.page]];
            i = w->bank * 6;
            end = LEFT <= 5 ? LEFT + i : i + 6;
            if (SEL.mode == 0) {
                f32 big;

                y = list->y + 8.0f;
                njSetQuadTexture(4, color);
                for (; i < end; i++, item++) {
                    BtlSpriteDraw(&scale, &btlItemIconGlyph[gItems[*item].icon], list->x + 4.0f, y, LIST_SCALE);
                    y += 28.0f;
                }
                scale.sx = scale.sy = (njCos(btlFrameCount << 9) - 1.0f) * -0.15f + 1.5f;
                big = scale.sx - 1.0f;
                BtlSpriteDraw(&scale, &btlItemIconGlyph[gItems[w->PICKED].icon],
                    name->x + 24.0f - w->slide - big * 12.0f - 18.0f, 108.0f - big * 24.0f, NAME_SCALE);
            } else {
                y = list->y + 8.0f;
                for (; i < end; i++, item++) {
                    if (*item > 0) {
                        s32 type = gPartyMoves[*item].type;

                        if (type < 11) {
                            njSetQuadTexture(1, color);
                        } else {
                            njSetQuadTexture(4, color);
                        }
                        BtlSpriteDraw(&scale, &btlMoveTypeGlyph[type], list->x + 4.0f, y, LIST_SCALE);
                    }
                    y += 28.0f;
                }
                if (w->PICKED > 0) {
                    s32 type = gPartyMoves[w->PICKED].type;
                    f32 big;

                    if (type < 11) {
                        njSetQuadTexture(1, color);
                    } else {
                        njSetQuadTexture(4, color);
                    }
                    scale.sx = scale.sy = (njCos(btlFrameCount << 9) - 1.0f) * -0.15f + 1.5f;
                    big = scale.sx - 1.0f;
                    BtlSpriteDraw(&scale, &btlMoveTypeGlyph[type], name->x + 24.0f - w->slide - big * 12.0f - 18.0f,
                        108.0f - big * 24.0f, NAME_SCALE);
                }
            }
        }
        scale.sx = scale.sy = 1.0f;
        njQuadTextureEnd();
        panel = &btlUnitInfo->list;
        tint.a = btlUnitInfo->name.alpha;
        tint.r = tint.g = tint.b = 1.0f;
        SetTint(&tint);
        BtlMenuDrawCursorFrame(panel->x + 136.0f,
            panel->y + 8.0f - 4.0f + (SEL.cursor[SEL.page] - SEL.top[SEL.page]) * 28.0f + 14.0f, 136.0f, 14.0f,
            panel->alpha, -1.7099999f);
        white.a = white.r = white.g = white.b = 1.0f;
        SetTint(&white);
    }
}
