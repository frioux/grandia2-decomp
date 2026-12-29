/* Parked, score 28102. The command list window drawing as real C. Saved register
 * and float allocation differ throughout; the disc keeps some list pointers that
 * this code indexes. */
#include "common.h"
#include "slots.h"

typedef struct {
    u8 unk0[0x20];
} Glyph;

typedef struct {
    f32 sx;
    f32 sy;
    s32 unk8;
    s32 unkC;
    u8 pad[0x10];
} Scale;

typedef struct {
    f32 v0;
    f32 u0;
    f32 v1;
    f32 u1;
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
    f32 scale;
    f32 width;
    Uv uv;
} Line;

typedef struct {
    f32 r;
    f32 b;
    f32 g;
    f32 a;
} Tint;

typedef struct {
    u8 unk0[8];
    f32 x;
    f32 y;
    f32 alpha;
    u8 unk14[0x18];
} Box;

typedef struct {
    s32 kind;
} Actor;

typedef struct {
    s32 state;
    s32 pages;
    u8 unk8[4];
    f32 scroll;
    Actor *actor;
    s32 gaugeColor;
    s32 column;
    f32 open;
    s32 spin;
    s32 counts[5];
    u8 tex38[8];
    u8 tex40[8];
    u8 tex48[8];
    u8 unk50[0xD8];
    Box name;
    Box list;
    s32 entries[200];
    s32 flags[201];
    s32 value;
    s32 trail;
} Window;

typedef struct {
    s32 mode;
    s32 who;
    s32 top[5];
    s32 pick[5];
} Cursor;

typedef struct {
    u8 unk0[0x24];
    s8 counts[0x100];
} Stock;

typedef struct {
    s8 first;
    s8 second;
    u8 unk2[2];
} Pair;

typedef struct {
    Pair pairs[18];
} Set;

typedef struct {
    u8 unk0[1];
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
    u32 info;
    u8 unk4C[4];
} Item;

extern Window *btlUnitInfo;
extern Cursor btlSelectMenuMemory;
extern s32 btlFrameCount;
extern u8 btlFxTexList[];
extern void *btlMenuTextures;
extern Set *btlEggSpells;
extern Stock btlOptions;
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
extern Uv btlListDigitUv[];
extern Glyph btlItemIconGlyph[];
extern Item *gItems;
extern Move *gPartyMoves;
extern void WindowDraw(Box *);
extern void BtlDrawNumber(s32, s32, Rect *, Uv *, f32);
extern void BtlSpriteDraw(Scale *, Glyph *, f32, f32, f32);
extern void BtlMenuDrawCursorFrame(f32, f32, f32, f32, f32, f32);
extern f32 fabsf(f32);

#define DrawRect (*(void (**)(Rect *, f32))njDrawQuadTextureSlot)
#define DrawLine (*(void (**)(Line *))njDrawQuadTextureExSlot)
#define SetTint (*(void (**)(Tint *))njSetConstantMaterialSlot)

void BtlUnitInfoDraw(void) {
    Window *w;
    Cursor *sel;
    Rect rect;
    Line line;
    Scale scale;
    Rect number;
    u32 color;
    s32 i;
    s32 i_n6;
    s32 i_n4;
    s32 i_n3;
    s32 i_n2;
    s32 first;
    s32 end;
    s32 shown;
    s32 entry;
    s32 type;
    s32 sum;
    s32 j;
    s32 count;
    s32 angle;
    Set *set;
    f32 x;
    f32 y;
    f32 width;
    f32 height;
    f32 offset;
    f32 size;

    w = btlUnitInfo;
    if (w == 0 || w->state < 0x10 || w->state >= 0x20) {
        return;
    }
    sel = &btlSelectMenuMemory;
    if (w->entries[sel->pick[sel->who]] > 0) {
        WindowDraw(&w->name);
    }
    WindowDraw(&btlUnitInfo->list);
    w = btlUnitInfo;
    color = ((s32)(w->name.alpha * 255.0f) << 24) | 0xFFFFFF;
    njQuadTextureStart(1);
    rect.uv.u1 = 0.93359375f;
    rect.uv.v1 = 0.75f;
    rect.uv.u0 = 0.0f;
    rect.uv.v0 = 0.0f;
    w = btlUnitInfo;
    if (w->entries[sel->pick[sel->who]] > 0) {
        njSetTexture(w->tex40);
        njSetQuadTexture(w->column * 2, color);
        rect.x0 = w->name.x + 8.0f;
        rect.x1 = rect.x0 + 240.0f;
        rect.y0 = w->name.y + 32.0f;
        rect.y1 = rect.y0 + 24.0f;
        if (btlCmdListTextLong != 0) {
            rect.y1 += 50.0f;
            rect.y0 += 50.0f;
        }
        DrawRect(&rect, 0.50505048f);
        njSetQuadTexture(w->column * 2 | 1, color);
        rect.y0 += 24.0f;
        rect.y1 += 24.0f;
        DrawRect(&rect, 0.50505048f);
    }
    njSetTexture(w->tex38);
    if (sel->mode == 0 && sel->who != 4) {
        njSetQuadTexture(0, color);
        rect.uv.u0 = 0.71875f;
        rect.uv.u1 = 0.99609375f;
        rect.x0 = w->name.x + 72.0f;
        rect.x1 = rect.x0 + 72.0f;
        rect.y0 = w->name.y + 4.0f;
        rect.y1 = rect.y0 + 24.0f;
        DrawRect(&rect, 0.50505048f);
    }
    x = w->trail * 0.666666687f + 484.0f - (256 - w->value) * 1.33333337f;
    njSetQuadTexture(w->gaugeColor, color);
    rect.x0 = x;
    rect.x1 = rect.x0 + (256 - w->value) * 1.33333337f;
    rect.y1 = 116.0f;
    rect.y0 = 80.0f;
    rect.uv.u0 = 0.0f;
    rect.uv.u1 = (256 - w->value) * 0.00390625f;
    rect.uv.v1 = 0.84375f;
    DrawRect(&rect, 0.50505048f);
    njSetTexture(w->tex48);

    line.uv.u0 = 0.0f;
    line.uv.v0 = -8.0f;
    line.uv.u1 = 24.0f;
    line.width = 216.0f;
    number.x0 = number.y0 = 0.0f;
    number.x1 = 0.84375f;
    number.y1 = 0.0f;
    number.uv.u0 = 0.0f;
    number.uv.v0 = 0.75f;
    if (w->entries[sel->pick[sel->who]] > 0) {
        njSetQuadTexture(sel->pick[sel->who] - sel->top[sel->who] + w->column * 6, color);
        line.x = w->name.x + 24.0f - w->scroll + 8.0f;
        line.y = 108.0f;
        line.scale = 0.53191489f;
        DrawLine(&line);
    }
    line.uv.v0 = 0.0f;
    line.x = w->list.x + 4.0f + 24.0f;
    first = w->column * 6;
    shown = w->counts[sel->who] - sel->top[sel->who];
    end = first + 6;
    if (shown <= 5) {
        end = first + shown;
    }
    line.y = w->list.y + 8.0f;
    line.scale = 0.571428597f;
    for (i = first; i < end; i++) {
        if (w->flags[sel->top[sel->who] + i - first] & 0x100) {
            njSetQuadTexture(i, (color & 0xFF000000) | 0x7F7F7F);
        } else {
            njSetQuadTexture(i, color);
        }
        DrawLine(&line);
        line.y += 28.0f;
    }

    njSetTexture(btlMenuTextures);
    njSetQuadTexture(3, color);
    number.x0 = w->name.x + 96.0f + 40.0f;
    number.y0 = w->name.y + 12.0f - 8.0f;
    if (sel->mode == 0) {
        if (sel->who != 4) {
            BtlDrawNumber(btlOptions.counts[w->entries[sel->pick[sel->who]]], 2, &number, btlListDigitUv, 0.50505048f);
        }
        entry = w->entries[sel->pick[sel->who]];
        if ((u32)(entry - 0x2BD) < 10) {
            set = &btlEggSpells[entry - 0x2BC];
            sum = 0;
            for (j = 0; j < 18; j++) {
                if (set->pairs[j].first > 0) {
                    sum += set->pairs[j].first * set->pairs[j].second;
                }
            }
            number.x0 = w->name.x + 188.0f + 28.0f;
            BtlDrawNumber(sum, 2, &number, btlListDigitUv, 0.50505048f);
        }
    } else {
        if (w->entries[sel->pick[sel->who]] > 0) {
            if (sel->who == 0) {
                BtlDrawNumber((s32)floorf(gPartyMoves[w->entries[sel->pick[0]]].cost * btlUnitSpCostRate[w->actor->kind] + 0.001f), 2, &number, btlListDigitUv, 0.50505048f);
            } else {
                BtlDrawNumber((s32)floorf(gPartyMoves[w->entries[sel->pick[sel->who]]].cost * btlUnitMpCostRate[w->actor->kind] + 0.001f), 2, &number, btlListDigitUv, 0.50505048f);
            }
        }
    }

    first = w->column * 6;
    shown = w->counts[sel->who] - sel->top[sel->who];
    end = first + 6;
    if (shown <= 5) {
        end = first + shown;
    }
    number.y0 = w->list.y + 8.0f;
    if (sel->mode == 0) {
        for (i_n2 = first; i_n2 < end; i_n2++) {
            if (sel->who != 4) {
                entry = w->entries[sel->top[sel->who] + i_n2 - first];
                if (btlOptions.counts[entry] >= 2) {
                    number.uv = btlListDigitUv[25];
                    height = btlListDigitUv[24].v0;
                    width = btlListDigitUv[24].u0;
                    offset = btlListDigitUv[24].v1;
                    number.x0 = w->list.x + 4.0f + 24.0f + 212.0f - width;
                    number.y0 -= offset;
                    number.y1 = number.y0 + height;
                    number.x1 = w->list.x + 4.0f + 24.0f + 212.0f;
                    DrawRect(&number, 0.571428597f);
                    number.y0 += offset;
                    number.x0 = w->list.x + 4.0f + 24.0f + 212.0f;
                    BtlDrawNumber(btlOptions.counts[w->entries[sel->top[sel->who] + i_n2 - first]], 2, &number, btlListDigitUv, 0.571428597f);
                }
            }
            number.y0 += 28.0f;
        }
    } else {
        for (i_n3 = first; i_n3 < end; i_n3++) {
            entry = w->entries[sel->top[sel->who] + i_n3 - first];
            number.x0 = w->list.x + 4.0f + 24.0f + 212.0f + 24.0f;
            if (entry > 0) {
                if (sel->who == 0) {
                    BtlDrawNumber((s32)floorf(gPartyMoves[entry].cost * btlUnitSpCostRate[w->actor->kind] + 0.001f), -2, &number, btlListDigitUv, 0.571428597f);
                } else {
                    BtlDrawNumber((s32)floorf(gPartyMoves[entry].cost * btlUnitMpCostRate[w->actor->kind] + 0.001f), -2, &number, btlListDigitUv, 0.571428597f);
                }
            }
            number.y0 += 28.0f;
        }
    }

    scale.unk8 = 0;
    scale.unkC = 0;
    scale.sx = 1.0f;
    scale.sy = 1.0f;
    if (w->pages >= 2) {
        BtlSpriteDraw(&scale, btlListPageGlyph, 312.0f - fabsf((f32)(btlFrameCount & 0x1F) - 16.0f), 80.0f, 0.571428597f);
        BtlSpriteDraw(&scale, &btlListPageGlyph[1], fabsf((f32)(btlFrameCount & 0x1F) - 16.0f) + 584.0f, 80.0f, 0.571428597f);
    }
    if (sel->top[sel->who] > 0) {
        BtlSpriteDraw(&scale, btlListLessGlyph, w->list.x - 32.0f + 8.0f - (f32)(btlFrameCount & 0xF), w->list.y + 88.0f - 16.0f, 0.578034699f);
    }
    if (sel->top[sel->who] + 6 < w->counts[sel->who]) {
        BtlSpriteDraw(&scale, btlListMoreGlyph, w->list.x + 272.0f - 8.0f + (f32)(btlFrameCount & 0xF), w->list.y + 88.0f - 16.0f, 0.578034699f);
    }

    if (sel->mode == 0) {
        entry = w->entries[sel->pick[sel->who]];
        if (gItems[entry].info != -1) {
            BtlSpriteDraw(&scale, &D_00168EA0[D_00169220[((s8 *)gItems + gItems[entry].info)[1]]], w->name.x + 176.0f, w->name.y + 4.0f, 0.50505048f);
        }
        if ((u32)(w->entries[sel->pick[sel->who]] - 0x2BD) < 10) {
            njSetTexture(btlFxTexList);
            njSetQuadTexture(4, color);
            BtlSpriteDraw(&scale, btlMoveLevelGlyph, w->name.x + 188.0f, w->name.y + 4.0f, 0.526315808f);
            njSetTexture(btlMenuTextures);
        }
    } else {
        if (w->entries[sel->pick[sel->who]] > 0) {
            entry = w->entries[sel->pick[sel->who]];
            BtlSpriteDraw(&scale, &D_00168EA0[D_00169220[gPartyMoves[entry].icon]], w->name.x + 176.0f, w->name.y + 4.0f, 0.50505048f);
            if (sel->mode == 0) {
                BtlSpriteDraw(&scale, D_001680D0, w->name.x + 96.0f, w->name.y + 12.0f, 0.50505048f);
            } else {
                BtlSpriteDraw(&scale, D_001680B0, w->name.x + 96.0f, w->name.y + 12.0f, 0.50505048f);
            }
            njSetTexture(btlFxTexList);
            size = -1.89999998f;
            njSetQuadTexture(4, color);
            x = w->name.x + 8.0f;
            for (i_n4 = 0; i_n4 < (w->flags[sel->pick[sel->who]] & 0xF); i_n4++) {
                angle = (w->spin << 10) - i_n4 * 0x3000;
                if (w->open >= 1.0f && angle > 0) {
                    offset = x + njSin(angle) * 1.5f;
                    BtlSpriteDraw(&scale, btlMoveLevelGlyph, offset, w->name.y + 4.0f + (njCos(angle) - 1.0f) * 4.0f, -1.0f / size);
                } else {
                    BtlSpriteDraw(&scale, btlMoveLevelGlyph, x, w->name.y + 4.0f, -1.0f / size);
                }
                x += njSin((s32)(w->open * 16384.0f)) * 14.0f;
                size -= 0.0199999996f;
            }
            njSetTexture(btlMenuTextures);
        }
    }

    first = w->column * 6;
    shown = w->counts[sel->who] - sel->top[sel->who];
    end = first + 6;
    if (shown <= 5) {
        end = first + shown;
    }
    y = w->list.y + 8.0f;
    if (sel->mode == 0) {
        njSetQuadTexture(4, color);
        for (i = first; i < end; i++) {
            BtlSpriteDraw(&scale, &btlItemIconGlyph[gItems[w->entries[sel->top[sel->who] + i - first]].icon], w->list.x + 4.0f, y, 0.571428597f);
            y += 28.0f;
        }
        scale.sx = scale.sy = (njCos(btlFrameCount << 9) - 1.0f) * -0.150000006f + 1.5f;
        offset = scale.sx - 1.0f;
        BtlSpriteDraw(&scale, &btlItemIconGlyph[gItems[w->entries[sel->pick[sel->who]]].icon], w->name.x + 24.0f - w->scroll - offset * 12.0f - 18.0f, 108.0f - offset * 24.0f, 0.50505048f);
    } else {
        for (i_n6 = first; i_n6 < end; i_n6++) {
            if (w->entries[sel->top[sel->who] + i_n6 - first] > 0) {
                entry = w->entries[sel->top[sel->who] + i_n6 - first];
                type = gPartyMoves[entry].type;
                if (type < 11) {
                    njSetQuadTexture(1, color);
                } else {
                    njSetQuadTexture(4, color);
                }
                BtlSpriteDraw(&scale, &btlMoveTypeGlyph[type], w->list.x + 4.0f, y, 0.571428597f);
            }
            y += 28.0f;
        }
        if (w->entries[sel->pick[sel->who]] > 0) {
            entry = w->entries[sel->pick[sel->who]];
            type = gPartyMoves[entry].type;
            if (type < 11) {
                njSetQuadTexture(1, color);
            } else {
                njSetQuadTexture(4, color);
            }
            scale.sx = scale.sy = (njCos(btlFrameCount << 9) - 1.0f) * -0.150000006f + 1.5f;
            offset = scale.sx - 1.0f;
            BtlSpriteDraw(&scale, &btlMoveTypeGlyph[type], w->name.x + 24.0f - w->scroll - offset * 12.0f - 18.0f, 108.0f - offset * 24.0f, 0.50505048f);
        }
    }

    scale.sy = 1.0f;
    scale.sx = 1.0f;
    njQuadTextureEnd();
    w = btlUnitInfo;
    ((Tint *)&number)->r = w->name.alpha;
    ((Tint *)&number)->g = 1.0f;
    ((Tint *)&number)->b = 1.0f;
    ((Tint *)&number)->a = 1.0f;
    SetTint((Tint *)&number);
    BtlMenuDrawCursorFrame(w->list.x + 136.0f, w->list.y + 8.0f - 4.0f + (sel->pick[sel->who] - sel->top[sel->who]) * 28.0f + 14.0f, 136.0f, 14.0f, w->list.alpha, -1.70999992f);
    ((Tint *)&number.uv)->r = 1.0f;
    ((Tint *)&number.uv)->g = 1.0f;
    ((Tint *)&number.uv)->b = 1.0f;
    ((Tint *)&number.uv)->a = 1.0f;
    SetTint((Tint *)&number.uv);
}
