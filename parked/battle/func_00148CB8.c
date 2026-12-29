/* Parked, score 17815 (5104 bytes, disc 5256). The result screen drawing as real C. Float and saved register
 * allocation and the order of the rectangle stores differ. */
#include "common.h"
#include "slots.h"

typedef struct {
    u8 unk0[0x20];
} Glyph;

typedef struct {
    f32 sx;
    f32 sy;
    s32 unkC;
    s32 unk8;
    u8 pad[0x10];
} Scale;

typedef struct {
    f32 u0;
    f32 v0;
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
    u8 unk0[8];
    f32 x;
    f32 y;
    u8 unk10[0x1C];
} Box;

typedef struct {
    s32 state;
    u8 unk4[0xC];
    f32 nameX;
    f32 totalX;
    f32 titleX;
    f32 rowY;
    s32 value20;
    s32 value24;
    s32 value28;
    s32 value2C;
    s32 counters[4];
    s32 levels[4];
    Box party;
    Box spoils;
    Box members;
    u8 unkD4[0x9C];
    u8 texture[8];
} Window;

typedef struct {
    f32 count;
    s32 item;
} Entry;

typedef struct {
    u8 unk0[0x10];
    Entry list[8];
} Spoils;

typedef struct {
    s32 kind;
} Data;

typedef struct {
    u8 unk0[0x48];
    s32 hp;
    u8 unk4C[0xD4];
    Data *data;
    u8 unk124[4];
    s32 unk128;
    s32 unk12C;
    u8 unk130[4];
    s32 bonus;
    u8 unk138[0x11C];
} Unit;

typedef struct {
    u8 unk0[4];
    s32 unk4;
    s32 unk8;
    s32 unkC;
} Totals;

typedef struct {
    u8 unk0[0x3E];
    s8 icon;
    u8 unk3F[0x11];
} Item;

extern Window *btlResult;
extern Spoils btlReward;
extern Unit btlUnits[];
extern Totals btlOptions;
extern u8 btlFxTexList[];
extern void *btlMenuTexList;
extern void *btlMenuTextures;
extern u8 D_00165E40[];
extern s32 D_00165DC8;
extern s32 D_00165DA8[];
extern Uv D_0016AC18[];
extern Glyph D_001684E0[];
extern Glyph D_0016AE18[];
extern Glyph D_0016AE78[];
extern Glyph D_0016AEB8[];
extern Glyph D_0016AED8[];
extern Glyph D_0016AEF8[];
extern Glyph D_0016AF18[];
extern Glyph D_0016AF98[];
extern Glyph D_0016B098[];
extern Item *gItems;
extern void func_0013D898(Box *);
extern void func_0010BD78(s32, s32, Rect *, Uv *, f32);
extern s32 UtilSplitDigits(s32, s32 *);
extern s32 BtlSpriteDraw(Scale *, Glyph *, f32, f32, f32);

#define Alpha (*(void (**)(u32))njSetQuadTextureColorSlot)
#define DrawRect (*(void (**)(Rect *, f32))njDrawQuadTextureSlot)
#define Flush (*(s32 (**)(void))njQuadTextureEndSlot)
#define SCALE 0.641025603f

void BtlResultDraw(void) {
    Window *w;
    Unit *unit;
    Box *box;
    Rect rect;
    Rect small;
    Scale scale;
    s32 digits[8];
    s32 i;
    s32 i_n1;
    s32 j;
    s32 count;
    s32 value;
    s32 level;
    f32 x;
    f32 y;
    f32 step;

    w = btlResult;
    if (w == 0 || w->state < 2 || w->state >= 0x10) {
        return;
    }
    func_0013D898(&w->party);
    func_0013D898(&w->spoils);
    func_0013D898(&w->members);
    njQuadTextureStart(1);
    njSetTexture(w->texture);
    rect.uv.u1 = 0.84375f;
    rect.uv.v1 = 0.75f;
    rect.uv.u0 = 0.0f;
    rect.uv.v0 = 0.0f;
    njSetQuadTexture(8, 0xFFFFFFFF);
    y = w->party.y;
    x = w->party.x;
    rect.x0 = x + 136.0f;
    rect.y0 = y + 0.0f;
    rect.x1 = rect.x0 + 216.0f;
    rect.y1 = rect.y0 + 24.0f;
    DrawRect(&rect, SCALE);
    njSetQuadTexture(9, 0xFFFFFFFF);
    rect.x0 = x + 112.0f;
    rect.y0 = y + 32.0f;
    rect.x1 = rect.x0 + 216.0f;
    rect.y1 = rect.y0 + 24.0f;
    DrawRect(&rect, SCALE);
    njSetQuadTexture(10, 0xFFFFFFFF);
    rect.x0 = x + 112.0f;
    rect.x1 = rect.x0 + 216.0f;
    rect.y0 = rect.y1;
    rect.y1 = rect.y0 + 24.0f;
    DrawRect(&rect, SCALE);
    njSetQuadTexture(11, 0xFFFFFFFF);
    y += 80.0f;
    rect.x0 = x + 136.0f;
    rect.x1 = rect.x0 + 216.0f;
    rect.y0 = y;
    rect.y1 = y + 24.0f;
    DrawRect(&rect, SCALE);

    x = w->spoils.x;
    rect.y0 = w->spoils.y + 48.0f;
    rect.y1 = rect.y0 + 24.0f;
    if (btlReward.list[0].count != 0) {
        for (i = 0; i < 4 && btlReward.list[i * 2].count != 0;) {
            njSetQuadTexture(i * 2, 0xFFFFFFFF);
            rect.x0 = x + 32.0f;
            rect.x1 = rect.x0 + 216.0f;
            DrawRect(&rect, SCALE);
            if (btlReward.list[i * 2 + 1].count == 0) {
                break;
            }
            njSetQuadTexture(i * 2 + 1, 0xFFFFFFFF);
            i++;
            rect.x0 = x + 32.0f + 272.0f;
            rect.x1 = rect.x0 + 216.0f;
            DrawRect(&rect, SCALE);
            rect.y0 += 32.0f;
            rect.y1 += 32.0f;
        }
    }

    y = w->members.y;
    x = w->members.x;
    njSetQuadTexture(12, 0xFFFFFFFF);
    rect.x0 = x + 4.0f;
    rect.y0 = y + 152.0f;
    rect.x1 = rect.x0 + 216.0f;
    rect.y1 = rect.y0 + 24.0f;
    DrawRect(&rect, SCALE);
    njSetQuadTexture(8, 0xFFFFFFFF);
    rect.x0 = x + 4.0f;
    rect.x1 = rect.x0 + 216.0f;
    rect.y0 = y + 124.0f;
    rect.y1 = rect.y0 + 24.0f;
    DrawRect(&rect, SCALE);
    njSetQuadTexture(9, 0xFFFFFFFF);
    rect.x0 = 56.0f;
    rect.y0 = w->rowY;
    rect.x1 = 272.0f;
    rect.y1 = rect.y0 + 24.0f;
    DrawRect(&rect, SCALE);
    njSetQuadTexture(10, 0xFFFFFFFF);
    rect.x0 = 56.0f;
    rect.y0 = w->rowY + 28.0f;
    rect.x1 = 272.0f;
    rect.y1 = rect.y0 + 24.0f;
    DrawRect(&rect, SCALE);
    njSetQuadTexture(11, 0xFFFFFFFF);
    rect.x0 = 352.0f;
    rect.y0 = w->rowY;
    rect.x1 = 568.0f;
    rect.y1 = rect.y0 + 24.0f;
    DrawRect(&rect, SCALE);

    njSetTexture(btlFxTexList);
    njSetQuadTexture(4, 0xFFFFFFFF);
    x = w->party.x;
    y = w->party.y;
    small.x0 = x + 136.0f + 212.0f;
    small.y0 = y + 0.0f;
    func_0010BD78(w->value20, -7, &small, D_0016AC18, SCALE);
    small.y0 = y + 32.0f;
    small.x0 = x + 112.0f + 236.0f;
    func_0010BD78(w->value28, -5, &small, D_0016AC18, SCALE);
    small.x0 = x + 112.0f + 236.0f;
    small.y0 = y + 32.0f + 24.0f;
    func_0010BD78(w->value2C, -5, &small, D_0016AC18, SCALE);
    small.x0 = x + 136.0f + 212.0f;
    small.y0 = y + 80.0f;
    func_0010BD78(w->value24, -7, &small, D_0016AC18, SCALE);

    x = w->spoils.x;
    small.y0 = w->spoils.y + 48.0f;
    if (btlReward.list[0].count != 0) {
        for (i_n1 = 0; i_n1 < 4 && btlReward.list[i_n1 * 2].count != 0;) {
            if (btlReward.list[i_n1 * 2].count >= 2) {
                small.uv = D_0016AC18[25];
                small.x0 = x + 32.0f + 196.0f;
                small.x1 = small.x0 + D_0016AC18[24].u0;
                small.y1 = small.y0 + D_0016AC18[24].v0;
                DrawRect(&small, SCALE);
                small.x0 += D_0016AC18[24].u1;
                func_0010BD78(btlReward.list[i_n1 * 2].count, 2, &small, D_0016AC18, SCALE);
            }
            if (btlReward.list[i_n1 * 2 + 1].count == 0) {
                break;
            }
            if (btlReward.list[i_n1 * 2 + 1].count >= 2) {
                small.uv = D_0016AC18[25];
                small.x0 = x + 32.0f + 196.0f + 272.0f;
                small.x1 = small.x0 + D_0016AC18[24].u0;
                small.y1 = small.y0 + D_0016AC18[24].v0;
                DrawRect(&small, SCALE);
                small.x0 += 12.0f;
                func_0010BD78(btlReward.list[i_n1 * 2 + 1].count, 2, &small, D_0016AC18, SCALE);
                small.y0 += 32.0f;
            }
            i_n1++;
        }
    }

    small.x0 = w->members.x + 104.0f + 92.0f;
    for (i = 0; i < 4; i++) {
        if (btlUnits[i].hp > 0) {
            small.y0 = w->members.y + 124.0f;
            func_0010BD78(btlUnits[i].unk12C, -7, &small, D_0016AC18, SCALE);
            small.y0 = w->members.y + 152.0f;
            func_0010BD78(w->counters[i], -7, &small, D_0016AC18, SCALE);
            small.x0 += 112.0f;
        }
    }
    small.x0 = 276.0f;
    small.y0 = w->rowY;
    func_0010BD78(btlOptions.unk8, -5, &small, D_0016AC18, SCALE);
    small.x0 = 276.0f;
    small.y0 = w->rowY + 28.0f;
    func_0010BD78(btlOptions.unkC, -5, &small, D_0016AC18, SCALE);
    small.x0 = 548.0f;
    small.y0 = w->rowY;
    func_0010BD78(btlOptions.unk4, -7, &small, D_0016AC18, SCALE);

    njSetTexture(D_00165E40);
    scale.unk8 = 0;
    scale.sy = 1.0f;
    scale.unkC = 0;
    scale.sx = 1.0f;
    njSetQuadTexture(4, 0xFFFFFFFF);
    BtlSpriteDraw(&scale, D_0016AED8, w->titleX, 192.0f, SCALE);
    x = w->members.x;
    y = w->members.y;
    for (i = 0; i < 4; i++) {
        unit = &btlUnits[i];
        if (unit->hp > 0) {
            step = i;
            njSetTexture(btlMenuTextures);
            njSetQuadTexture(2, 0xFFFFFFFF);
            BtlSpriteDraw(&scale, &D_0016AF98[btlUnits[i].data->kind], x + 104.0f + step * 112.0f, y + 24.0f - 24.0f + 24.0f, SCALE);
            if (btlUnits[i].bonus <= 0) {
                njSetTexture(btlMenuTexList);
                njSetQuadTexture(i, 0xFF808080);
            } else {
                if (w->levels[i] > 0) {
                    njSetTexture(D_00165E40);
                } else {
                    njSetTexture(btlMenuTexList);
                }
                njSetQuadTexture(i, 0xFFFFFFFF);
            }
            BtlSpriteDraw(&scale, D_0016AF98, x + 104.0f + step * 112.0f, y + 24.0f, SCALE);
            njSetTexture(D_00165E40);
            njSetQuadTexture(4, 0xFFFFFFFF);
            BtlSpriteDraw(&scale, D_0016AEF8, x + 104.0f + 4.0f + step * 112.0f, y + 24.0f + 80.0f, 0.64935064f);
            value = w->levels[i];
            if (value > 0) {
                if (value < 32) {
                    Alpha(((s32)(value * 0.03125f * 255.0f) << 24) | 0xFFFFFF);
                    value = w->levels[i];
                }
                if (value < 48) {
                    BtlSpriteDraw(&scale, &D_0016AEF8[1], x + 104.0f + 48.0f + step * 112.0f, y + 152.0f + 24.0f - 48.0f + value, 0.66666663f);
                } else {
                    scale.sx = njSin((64 - value) << 10);
                    if (w->levels[i] < 56) {
                        scale.sy = (1.0f - njSin((w->levels[i] - 48) << 11)) * 0.7f + 0.3f;
                    } else {
                        scale.sy = 0.3f;
                    }
                    BtlSpriteDraw(&scale, D_0016AF18, x + 104.0f + 48.0f + step * 112.0f, y + 152.0f + 24.0f, 0.66666663f);
                }
            }
            njSetTexture(btlFxTexList);
            njSetQuadTexture(0, 0xFFF0D020);
            count = UtilSplitDigits(btlUnits[i].unk128, digits);
            level = w->levels[i];
            if (level > 48) {
                scale.sy = scale.sx = 2.0f;
            } else if (level > 16) {
                scale.sy = scale.sx = njSin((level - 16) << 9) + 1.0f;
            } else {
                scale.sy = 1.0f;
                scale.sx = 1.0f;
            }
            {
                f32 at = x + 104.0f + step * 112.0f + 92.0f - (f32)(8 - count) * 14.0f * scale.sx;

                for (j = count; j < 8; j++) {
                    BtlSpriteDraw(&scale, &D_001684E0[digits[j]], at, y + 24.0f + 72.0f + 24.0f - scale.sy * 12.0f, 0.657894731f);
                    at += scale.sx * 14.0f;
                }
            }
            scale.sy = 1.0f;
            scale.sx = 1.0f;
        }
    }

    njSetTexture(D_00165E40);
    x = w->party.x;
    y = w->party.y;
    njSetQuadTexture(4, 0xFFFFFFFF);
    BtlSpriteDraw(&scale, D_0016AE78, x + 136.0f + 212.0f + 4.0f, y + 0.0f, SCALE);
    BtlSpriteDraw(&scale, &D_0016AE78[1], w->nameX, 52.0f, SCALE);
    njSetTexture(btlFxTexList);
    njSetQuadTexture(1, 0xFFFFFFFF);
    for (i = 0; i < D_00165DC8; i++) {
        if (i < 6) {
            BtlSpriteDraw(&scale, &D_0016AF18[D_00165DA8[i]], x + 136.0f + 212.0f + 4.0f + 36.0f + i * 24.0f, y + 80.0f, SCALE);
        } else {
            BtlSpriteDraw(&scale, &D_0016AF18[D_00165DA8[i]], x + 136.0f + 212.0f + 4.0f + 36.0f + (i - 6) * 24.0f, y + 80.0f - 24.0f, SCALE);
        }
    }
    njSetTexture(btlMenuTextures);
    njSetQuadTexture(3, 0xFFFFFFFF);
    BtlSpriteDraw(&scale, D_0016AE18, x + 112.0f + 236.0f + 4.0f, y + 32.0f, SCALE);
    BtlSpriteDraw(&scale, &D_0016AE18[1], x + 112.0f + 236.0f + 4.0f, y + 32.0f + 24.0f, SCALE);
    BtlSpriteDraw(&scale, &D_0016AE18[2], x + 136.0f + 212.0f + 4.0f, y + 80.0f, SCALE);
    BtlSpriteDraw(&scale, D_0016AE18, 280.0f, w->rowY, SCALE);
    BtlSpriteDraw(&scale, &D_0016AE18[1], 280.0f, w->rowY + 28.0f, SCALE);
    BtlSpriteDraw(&scale, &D_0016AE18[2], 552.0f, w->rowY, SCALE);
    njSetQuadTexture(4, 0xFFFFFFFF);
    x = w->spoils.x;
    y = w->spoils.y;
    if (btlReward.list[0].count != 0) {
        for (i = 0; i < 4 && btlReward.list[i * 2].count != 0;) {
            BtlSpriteDraw(&scale, &D_0016B098[gItems[btlReward.list[i * 2].item].icon], x + 32.0f - 24.0f, y + 48.0f + i * 32.0f, SCALE);
            if (btlReward.list[i * 2 + 1].count == 0) {
                break;
            }
            BtlSpriteDraw(&scale, &D_0016B098[gItems[btlReward.list[i * 2 + 1].item].icon], x + 32.0f - 24.0f + 272.0f, y + 48.0f + i * 32.0f, SCALE);
            i++;
        }
    }
    njSetTexture(D_00165E40);
    njSetQuadTexture(4, 0xFFFFFFFF);
    BtlSpriteDraw(&scale, D_0016AEB8, w->totalX, 192.0f, SCALE);
    Flush();
}
