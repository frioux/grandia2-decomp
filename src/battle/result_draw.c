/* Counting out the spoils of a won battle and drawing the result screen. */
#include "common.h"
#include "btl_result.h"
#include "btl_actor.h"
#include "btl_options.h"
#include "slots.h"
#include "btl_list.h"
#include "btl_hit.h"
#include "btl_pad.h"
#include "btl_unit.h"
#include "btl_sound.h"
#include "btl_draw.h"
#include "btl_ip.h"
#include "btl_drop.h"


#define ADD_CLAMP(total, amount, max) \
    total += amount; \
    if (total < 0) { \
        total = 0; \
    } else if (total > max) { \
        total = max; \
    }
#define SCALE 0.641025603f
#define SetQuad(n, color) njSetQuadTexture(n, color)

typedef struct {
    s32 experience;
    u8 unk4[0x14];
} Level;

typedef struct {
    u8 unk0[0x20];
} Glyph;

typedef struct {
    f32 sx;
    f32 sy;
    s32 unkC;
    s32 unk8;
    u8 unk10[0x10];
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

extern Level *gLevelTables;
extern void *btlVictoryPropTexList;
extern u8 btlResultPortraitTexList[];
extern char btlResultMoveDropText[];
extern char btlResultBookDropText[];
extern char btlResultEndText[];
extern void BtlFadeStart(s32, s32, u32, s32);
extern void MessageShow(char *, s32, s32);
extern void MessageClose(void);
extern u8 btlFxTexList[];
extern void *btlMenuTexList;
extern void *btlMenuTextures;
extern const Uv btlResultDigitUv[];
extern const Glyph btlHudDamageDigitSprites[];
extern const Glyph btlResultRewardGlyphs[];
extern const Glyph btlResultHeadingGlyphs[];
extern const Glyph btlResultTotalGlyph[];
extern const Glyph btlResultTitleGlyph[];
extern const Glyph btlResultLevelGlyphs[];
extern const Glyph btlResultIconGlyphs[];
extern const Glyph btlCaptionPortraitSprites[];
extern const Glyph btlItemIconGlyph[];
extern void WindowDraw(Panel *);
extern void BtlDrawNumber(s32, s32, Rect *, const Uv *, f32);
extern s32 UtilSplitDigits(s32, s32 *);

extern void ResultListsDraw(void);
extern void ResultClearPending(void);
extern void BtlResultExit(void);

/* How much of what is `left` to count out goes in this frame, of a total. */
s32 BtlResultCountStep(s32 *left, s32 rate) {
    s32 n = *left;
    s32 step;

    if (n <= 0) {
        return 0;
    }
    step = rate / 100;
    if (step >= 10) {
        step = step / 10 * 10;
        step++;
    } else if (step <= 0) {
        step = 1;
    }
    if (step > n) {
        step = n;
    }
    *left = n - step;
    return step;
}

void BtlResultExpStep(s32 amount) {
    ResultScreen *screen = btlResult;
    Actor *unit;
    s32 i;

    for (i = 0, unit = btlUnits; i < 4; i++, unit++) {
        Level *next;

        if (unit->life > 0 && unit->sheet.hp > 0) {
            s32 level = unit->sheet.level;

            next = &gLevelTables[level + (*(s32 *)btlUnits[i].data - 1) * 0x63];
            unit->sheet.experience += amount;
            if (unit->sheet.experience < 0) {
                unit->sheet.experience = 0;
            } else if (unit->sheet.experience > 9999999) {
                unit->sheet.experience = 9999999;
            }
            if (level < 0x63) {
                screen->left[i] -= amount;
                while (unit->sheet.level < 0x63 && unit->sheet.experience >= next->experience) {
                    next++;
                    unit->sheet.level++;
                }
                if (screen->left[i] <= 0) {
                    SePlay(0xD, 0);
                    screen->flash[i] = 0x40;
                    if (unit->sheet.level < 0x63) {
                        screen->left[i] = next->experience - unit->sheet.experience;
                    } else {
                        screen->left[i] = 0;
                    }
                }
            }
        }
    }
}

void BtlResultUpdate(void) {
    ResultScreen *win = btlResult;
    s32 i;
    s32 item;
    s32 book;

    if (win == 0) {
        return;
    }
    switch (win->state) {
        case 0:
            ResultListsDraw();
            win->pending = 1;
            win->timer = 0x40;
            win->state++;
        case 1:
            ResultClearPending();
            if (--win->timer <= 0 && win->pending == 0) {
                BtlHudSetVisible(0);
                win->timer = 0x40;
                win->state++;
            }
            break;
        case 2:
            if (win->timer >= 0) {
                if (win->timer >= 0x20) {
                    f32 t = 1.0f - njCos((win->timer - 0x20) << 9);

                    win->boxes[0].y = t * 640.0f + 52.0f;
                    win->boxes[1].y = t * 1280.0f + 192.0f;
                }
                {
                    f32 t = 1.0f - njCos(win->timer << 8);

                    win->nameX = t * 1280.0f + 48.0f;
                    win->totalX = t * 2048.0f + 48.0f;
                    win->rowY = t * 1920.0f + 388.0f;
                }
                if (--win->timer < 0 && btlReward.drops[0].count > 0) {
                    SePlay(9, 0);
                }
            } else if (btlPadPressed & 4) {
                SePlay(2, 0);
                win->timer = 0x20;
                win->state++;
            }
            break;
        case 3:
            if (win->timer >= 0) {
                {
                    f32 t = 1.0f - njSin(win->timer << 9);

                    win->boxes[1].x = win->totalX = 48.0f - t * 1024.0f;
                }
                {
                    f32 t = 1.0f - njCos(win->timer << 9);

                    win->timer--;
                    win->boxes[2].x = win->titleX = t * 2048.0f + 48.0f;
                }
            } else {
                ADD_CLAMP(btlSaveStatus.gold, BtlResultCountStep(&win->money, btlReward.money), 9999999);
                ADD_CLAMP(btlSaveStatus.skillPoints, BtlResultCountStep(&win->skill, btlReward.skill), 99999);
                ADD_CLAMP(btlSaveStatus.magicPoints, BtlResultCountStep(&win->magic, btlReward.magic), 99999);
                BtlResultExpStep(BtlResultCountStep(&win->experience, btlReward.experience));
                if (!(btlFrameCount & 3) && (win->money > 0 || win->skill > 0 || win->magic > 0 || win->experience > 0)) {
                    SePlay(0xC, 0);
                }
                if (btlPadPressed & 4) {
                    ADD_CLAMP(btlSaveStatus.gold, win->money, 9999999);
                    win->money = 0;
                    ADD_CLAMP(btlSaveStatus.skillPoints, win->skill, 99999);
                    win->skill = 0;
                    ADD_CLAMP(btlSaveStatus.magicPoints, win->magic, 99999);
                    win->magic = 0;
                    BtlResultExpStep(win->experience);
                    win->experience = 0;
                    SePlay(2, 0);
                    BtlFadeStart(1, 0, 0xFF000000, 0x40);
                    SoundSetVolume(0x7E, 0, 0xDC);
                    win->timer = 0x48;
                    win->state++;
                }
            }
            break;
        case 4:
            if (--win->timer <= 0) {
                if (btlVictoryPropTexList != 0) {
                    btlUnits[win->victor].draw = 0;
                }
                for (i = 0; i < 8; i++) {
                    if (btlReward.drops[i].count > 0
                        && ((u32)(btlReward.drops[i].item - 0x33) < 9 || (u32)(btlReward.drops[i].item - 0x2BD) < 10)) {
                        break;
                    }
                }
                if (i < 8) {
                    win->state = 0x10;
                } else {
                    win->state = 0x20;
                }
            }
            break;
        case 0x10:
            MusicPlayStream(0x299);
            for (item = 0; item < 8; item++) {
                if (btlReward.drops[item].count > 0 && (u32)(btlReward.drops[item].item - 0x2BD) < 8) {
                    break;
                }
            }
            if (item >= 8) {
                win->state += 2;
                return;
            }
            MessageShow(btlResultMoveDropText, 0x28, 0);
            win->timer = 8;
            win->state++;
        case 0x11:
            if (win->timer <= 0) {
                if (btlPadPressed & 4) {
                    SePlay(2, 0);
                    win->state++;
                }
            } else if (--win->timer == 0) {
                SePlay(0x1E, 0);
            }
            break;
        case 0x12:
            for (book = 0; book < 8; book++) {
                if (btlReward.drops[book].count > 0 && (u32)(btlReward.drops[book].item - 0x33) < 7) {
                    break;
                }
            }
            if (book >= 8) {
                win->state += 2;
                return;
            }
            MessageShow(btlResultBookDropText, 0x28, 0);
            win->timer = 8;
            win->state++;
        case 0x13:
            if (win->timer <= 0) {
                if (btlPadPressed & 4) {
                    SePlay(2, 0);
                    win->state++;
                }
            } else if (--win->timer == 0) {
                SePlay(0x1E, 0);
            }
            break;
        case 0x14:
            MessageShow(btlResultEndText, 0x28, 0);
            win->timer = 8;
            win->state++;
        case 0x15:
            if (win->timer <= 0) {
                if (btlPadPressed & 4) {
                    SePlay(2, 0);
                    MessageClose();
                    SoundSetVolume(0x7E, 0, 0xC8);
                    win->timer = 0x10;
                    win->state++;
                }
            } else {
                win->timer--;
            }
            break;
        case 0x16:
            if (--win->timer <= 0) {
                win->state = 0x20;
            }
            break;
        case 0x20:
            win->timer = 5;
            win->state++;
        case 0x21:
            if (--win->timer <= 0) {
                sdStop(0x7E);
                BtlResultExit();
                btlAbortStatus = 1;
                return;
            }
            break;
    }
    {
        s32 *delay;
        s32 n;
        for (n = 0, delay = win->flash; n < 4; n++, delay++) {
            if (*delay > 0) {
                (*delay)--;
            }
        }
    }
}

void BtlResultDraw(void) {
    ResultScreen *w = btlResult;
    Rect rect;
    Rect small;
    Scale scale;

    if (w == 0 || w->state < 2 || w->state >= 0x10) {
        return;
    }
    WindowDraw(&w->boxes[0]);
    WindowDraw(&w->boxes[1]);
    WindowDraw(&w->boxes[2]);
    njQuadTextureStart(1);
    njSetTexture(&w->texture);
    rect.uv.v1 = 0.84375f;
    rect.uv.u1 = 0.75f;
    rect.uv.u0 = 0.0f;
    rect.uv.v0 = 0.0f;
    {
        f32 x;
        f32 y;

        x = w->boxes[0].x;
        y = w->boxes[0].y;
        SetQuad(8, 0xFFFFFFFF);
        rect.x0 = x + 136.0f;
        rect.y0 = y + 0.0f;
        rect.x1 = rect.x0 + 216.0f;
        rect.y1 = rect.y0 + 24.0f;
        njDrawQuadTexture(&rect, SCALE);
        SetQuad(9, 0xFFFFFFFF);
        rect.x0 = x + 112.0f;
        rect.y0 = y + 32.0f;
        rect.x1 = rect.x0 + 216.0f;
        rect.y1 = rect.y0 + 24.0f;
        njDrawQuadTexture(&rect, SCALE);
        SetQuad(10, 0xFFFFFFFF);
        rect.x0 = x + 112.0f;
        rect.y0 = y + 32.0f + 24.0f;
        rect.x1 = rect.x0 + 216.0f;
        rect.y1 = rect.y0 + 24.0f;
        njDrawQuadTexture(&rect, SCALE);
        SetQuad(11, 0xFFFFFFFF);
        rect.x0 = x + 136.0f;
        rect.y0 = y + 80.0f;
        rect.x1 = rect.x0 + 216.0f;
        rect.y1 = rect.y0 + 24.0f;
        njDrawQuadTexture(&rect, SCALE);
    }
    {
        f32 x;
        s32 i;

        x = w->boxes[1].x;
        rect.y0 = w->boxes[1].y + 48.0f;
        rect.y1 = rect.y0 + 24.0f;
        for (i = 0; i < 4 && btlReward.drops[i * 2].count != 0; i++) {
            rect.x0 = x + 32.0f;
            rect.x1 = rect.x0 + 216.0f;
            SetQuad(i * 2, 0xFFFFFFFF);
            njDrawQuadTexture(&rect, SCALE);
            if (btlReward.drops[i * 2 + 1].count == 0) {
                break;
            }
            rect.x0 = x + 32.0f + 272.0f;
            rect.x1 = rect.x0 + 216.0f;
            SetQuad(i * 2 + 1, 0xFFFFFFFF);
            njDrawQuadTexture(&rect, SCALE);
            rect.y0 += 32.0f;
            rect.y1 += 32.0f;
        }
    }
    {
        f32 x;
        f32 y;

        x = w->boxes[2].x;
        y = w->boxes[2].y;
        SetQuad(12, 0xFFFFFFFF);
        rect.x0 = x + 4.0f;
        rect.y0 = y + 152.0f;
        rect.x1 = rect.x0 + 216.0f;
        rect.y1 = rect.y0 + 24.0f;
        njDrawQuadTexture(&rect, SCALE);
        SetQuad(8, 0xFFFFFFFF);
        rect.x0 = x + 4.0f;
        rect.y0 = y + 124.0f;
        rect.x1 = rect.x0 + 216.0f;
        rect.y1 = rect.y0 + 24.0f;
        njDrawQuadTexture(&rect, SCALE);
    }
    SetQuad(9, 0xFFFFFFFF);
    rect.x0 = 56.0f;
    rect.y0 = w->rowY;
    rect.x1 = rect.x0 + 216.0f;
    rect.y1 = rect.y0 + 24.0f;
    njDrawQuadTexture(&rect, SCALE);
    SetQuad(10, 0xFFFFFFFF);
    rect.x0 = 56.0f;
    rect.y0 = w->rowY + 28.0f;
    rect.x1 = rect.x0 + 216.0f;
    rect.y1 = rect.y0 + 24.0f;
    njDrawQuadTexture(&rect, SCALE);
    SetQuad(11, 0xFFFFFFFF);
    rect.x0 = 352.0f;
    rect.y0 = w->rowY;
    rect.x1 = rect.x0 + 216.0f;
    rect.y1 = rect.y0 + 24.0f;
    njDrawQuadTexture(&rect, SCALE);

    njSetTexture(btlFxTexList);
    SetQuad(4, 0xFFFFFFFF);
    {
        f32 x;
        f32 y;

        x = w->boxes[0].x;
        y = w->boxes[0].y;
        small.x0 = x + 136.0f + 212.0f;
        small.y0 = y + 0.0f;
        BtlDrawNumber(w->experience, -7, &small, btlResultDigitUv, SCALE);
        small.x0 = x + 112.0f + 236.0f;
        small.y0 = y + 32.0f;
        BtlDrawNumber(w->skill, -5, &small, btlResultDigitUv, SCALE);
        small.x0 = x + 112.0f + 236.0f;
        small.y0 = y + 32.0f + 24.0f;
        BtlDrawNumber(w->magic, -5, &small, btlResultDigitUv, SCALE);
        small.x0 = x + 136.0f + 212.0f;
        small.y0 = y + 80.0f;
        BtlDrawNumber(w->money, -7, &small, btlResultDigitUv, SCALE);
    }
    {
        f32 x;
        s32 i;

        x = w->boxes[1].x;
        small.y0 = w->boxes[1].y + 48.0f;
        for (i = 0; i < 4; i++) {
            if (btlReward.drops[i * 2].count == 0) {
                break;
            }
            if (btlReward.drops[i * 2].count >= 2) {
                f32 at;
                const Uv *uv = &btlResultDigitUv[25];

                small.uv = *uv;
                at = x + 32.0f + 196.0f;
                small.x0 = at;
                small.x1 = at + btlResultDigitUv[24].u0;
                small.y1 = small.y0 + btlResultDigitUv[24].v0;
                njDrawQuadTexture(&small, SCALE);
                at += btlResultDigitUv[24].v1;
                small.x0 = at;
                BtlDrawNumber(btlReward.drops[i * 2].count, 2, &small, btlResultDigitUv, SCALE);
            }
            if (btlReward.drops[i * 2 + 1].count == 0) {
                break;
            }
            if (btlReward.drops[i * 2 + 1].count >= 2) {
                f32 at;
                const Uv *uv = &btlResultDigitUv[25];

                small.uv = *uv;
                at = x + 32.0f + 196.0f + 272.0f;
                small.x0 = at;
                small.x1 = at + btlResultDigitUv[24].u0;
                small.y1 = small.y0 + btlResultDigitUv[24].v0;
                njDrawQuadTexture(&small, SCALE);
                at += 12.0f;
                small.x0 = at;
                BtlDrawNumber(btlReward.drops[i * 2 + 1].count, 2, &small, btlResultDigitUv, SCALE);
                small.y0 += 32.0f;
            }
        }
    }
    {
        f32 x;
        f32 y;
        s32 i;

        x = w->boxes[2].x;
        y = w->boxes[2].y;
        small.x0 = x + 104.0f + 92.0f;
        for (i = 0; i < 4; i++) {
            if (btlUnits[i].life > 0) {
                small.y0 = y + 124.0f;
                BtlDrawNumber(btlUnits[i].sheet.experience, -7, &small, btlResultDigitUv, SCALE);
                small.y0 = y + 152.0f;
                BtlDrawNumber(w->left[i], -7, &small, btlResultDigitUv, SCALE);
                small.x0 += 112.0f;
            }
        }
    }
    small.x0 = 276.0f;
    small.y0 = w->rowY;
    BtlDrawNumber(btlSaveStatus.skillPoints, -5, &small, btlResultDigitUv, SCALE);
    small.x0 = 276.0f;
    small.y0 = w->rowY + 28.0f;
    BtlDrawNumber(btlSaveStatus.magicPoints, -5, &small, btlResultDigitUv, SCALE);
    small.x0 = 548.0f;
    small.y0 = w->rowY;
    BtlDrawNumber(btlSaveStatus.gold, -7, &small, btlResultDigitUv, SCALE);

    njSetTexture(btlResultPortraitTexList);
    scale.unkC = 0;
    scale.unk8 = 0;
    scale.sx = scale.sy = 1.0f;
    SetQuad(4, 0xFFFFFFFF);
    {
        f32 x;
        f32 y;
        s32 i;

        x = w->boxes[2].x;
        y = w->boxes[2].y;
        BtlSpriteDraw(&scale, btlResultTitleGlyph, w->titleX, 192.0f, SCALE);
        for (i = 0; i < 4; i++) {
            s32 digits[8];
            s32 count;
            f32 at;

            if (btlUnits[i].life <= 0) {
                continue;
            }
            njSetTexture(btlMenuTextures);
            SetQuad(2, 0xFFFFFFFF);
            BtlSpriteDraw(
                &scale, &btlResultIconGlyphs[*(s32 *)btlUnits[i].data + 4], x + 104.0f + i * 112.0f, y + 24.0f - 24.0f, SCALE);
            if (btlUnits[i].sheet.hp <= 0) {
                njSetTexture(btlMenuTexList);
                SetQuad(i, 0xFF808080);
            } else {
                if (w->flash[i] > 0) {
                    njSetTexture(btlResultPortraitTexList);
                } else {
                    njSetTexture(btlMenuTexList);
                }
                SetQuad(i, 0xFFFFFFFF);
            }
            BtlSpriteDraw(&scale, btlCaptionPortraitSprites, x + 104.0f + i * 112.0f, y + 24.0f, SCALE);
            njSetTexture(btlResultPortraitTexList);
            SetQuad(4, 0xFFFFFFFF);
            BtlSpriteDraw(&scale, btlResultLevelGlyphs, x + 104.0f + 4.0f + i * 112.0f, y + 24.0f + 80.0f, 0.64935064f);
            if (w->flash[i] > 0) {
                if (w->flash[i] < 32) {
                    njSetQuadTextureColor(((s32)(w->flash[i] * 0.03125f * 255.0f) << 24) | 0xFFFFFF);
                }
                if (w->flash[i] < 48) {
                    BtlSpriteDraw(&scale, &btlResultLevelGlyphs[1], x + 104.0f + 48.0f + i * 112.0f,
                        y + 152.0f + 24.0f - 48.0f + w->flash[i], 0.66666663f);
                } else {
                    scale.sx = njSin((64 - w->flash[i]) << 10);
                    if (w->flash[i] >= 56) {
                        scale.sy = 0.3f;
                    } else {
                        scale.sy = (1.0f - njSin((w->flash[i] - 48) << 11)) * 0.7f + 0.3f;
                    }
                    BtlSpriteDraw(&scale, btlResultIconGlyphs, x + 104.0f + 48.0f + i * 112.0f, y + 152.0f + 24.0f, 0.66666663f);
                }
            }
            njSetTexture(btlFxTexList);
            SetQuad(0, 0xFFF0D020);
            count = UtilSplitDigits(btlUnits[i].sheet.level, digits);
            if (w->flash[i] > 48) {
                scale.sx = scale.sy = 2.0f;
            } else if (w->flash[i] > 16) {
                scale.sx = scale.sy = njSin((w->flash[i] - 16) << 9) + 1.0f;
            } else {
                scale.sx = scale.sy = 1.0f;
            }
            at = x + 104.0f + i * 112.0f + 92.0f - (8 - count) * 14.0f * scale.sx;
            for (; count < 8; count++) {
                BtlSpriteDraw(
                    &scale, &btlHudDamageDigitSprites[digits[count]], at, y + 24.0f + 72.0f + 24.0f - scale.sy * 12.0f, 0.657894731f);
                at += scale.sx * 14.0f;
            }
            scale.sx = scale.sy = 1.0f;
        }
    }
    {
        f32 x;
        f32 y;
        s32 i;

        x = w->boxes[0].x;
        y = w->boxes[0].y;
        njSetTexture(btlResultPortraitTexList);
        SetQuad(4, 0xFFFFFFFF);
        BtlSpriteDraw(&scale, btlResultHeadingGlyphs, x + 136.0f + 212.0f + 4.0f, y + 0.0f, SCALE);
        BtlSpriteDraw(&scale, &btlResultHeadingGlyphs[1], w->nameX, 52.0f, SCALE);
        njSetTexture(btlFxTexList);
        SetQuad(1, 0xFFFFFFFF);
        for (i = 0; i < btlDropPurseCount; i++) {
            if (i < 6) {
                BtlSpriteDraw(&scale, &btlResultIconGlyphs[btlDropPurses[i]], x + 136.0f + 212.0f + 4.0f + 36.0f + i * 24.0f,
                    y + 80.0f, SCALE);
            } else {
                BtlSpriteDraw(&scale, &btlResultIconGlyphs[btlDropPurses[i]], x + 136.0f + 212.0f + 4.0f + 36.0f + (i - 6) * 24.0f,
                    y + 80.0f - 24.0f, SCALE);
            }
        }
        njSetTexture(btlMenuTextures);
        SetQuad(3, 0xFFFFFFFF);
        BtlSpriteDraw(&scale, btlResultRewardGlyphs, x + 112.0f + 236.0f + 4.0f, y + 32.0f, SCALE);
        BtlSpriteDraw(&scale, &btlResultRewardGlyphs[1], x + 112.0f + 236.0f + 4.0f, y + 32.0f + 24.0f, SCALE);
        BtlSpriteDraw(&scale, &btlResultRewardGlyphs[2], x + 136.0f + 212.0f + 4.0f, y + 80.0f, SCALE);
    }
    BtlSpriteDraw(&scale, btlResultRewardGlyphs, 280.0f, w->rowY, SCALE);
    BtlSpriteDraw(&scale, &btlResultRewardGlyphs[1], 280.0f, w->rowY + 28.0f, SCALE);
    BtlSpriteDraw(&scale, &btlResultRewardGlyphs[2], 552.0f, w->rowY, SCALE);
    {
        f32 x;
        f32 y;
        s32 i;

        x = w->boxes[1].x;
        y = w->boxes[1].y;
        SetQuad(4, 0xFFFFFFFF);
        for (i = 0; i < 4 && btlReward.drops[i * 2].count != 0; i++) {
            BtlSpriteDraw(&scale, &btlItemIconGlyph[gItems[btlReward.drops[i * 2].item].kind], x + 32.0f - 24.0f,
                y + 48.0f + i * 32.0f, SCALE);
            if (btlReward.drops[i * 2 + 1].count == 0) {
                break;
            }
            BtlSpriteDraw(&scale, &btlItemIconGlyph[gItems[btlReward.drops[i * 2 + 1].item].kind], x + 32.0f - 24.0f + 272.0f,
                y + 48.0f + i * 32.0f, SCALE);
        }
    }
    njSetTexture(btlResultPortraitTexList);
    SetQuad(4, 0xFFFFFFFF);
    BtlSpriteDraw(&scale, btlResultTotalGlyph, w->totalX, 192.0f, SCALE);
    njQuadTextureEnd();
}
