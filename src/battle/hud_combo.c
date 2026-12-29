/* The list of finished combos at the sides of the screen (include/btl_hud.h). */
#include "common.h"
#include "btl_hud.h"
#include "slots.h"
#include "btl_actor.h"

/* the sheet of an enemy, as far as this file reads it */
typedef struct {
    u8 unk0[0x78];
    s8 nameSprite;
} EnemyNameData;

extern u8 btlFxTexList[];
extern u8 *btlMenuTextures;
extern HudSprite btlHudHitDigitSprites[];
extern HudSprite btlHudHitsSprite;
extern HudSprite btlHudDamageDigitSprites[];
extern HudSprite btlHudDamageLabelSprite;
extern HudSprite D_001695D8[];
extern HudSprite btlEnemyNameSprites[];
extern s32 UtilSplitDigits(s32, s32 *);
extern void BtlSpriteDraw(HudStyle *, HudSprite *, f32, f32, f32);
extern Actor btlUnits[];
extern s32 gSpecialBattle;
extern f32 *UnitPartPosition(s32, s32);
extern void UtilWorldToScreen(s32, f32 *, f32 *);

/* clears every mark and number */
void BtlHudDmgInit(void) {
    HudNumber *number;
    HudGauge *gauge;
    HudCombo *combo;
    HudIcons **icons;
    HudMark **mark;
    s32 i;

    for (i = 0, number = btlHudDamageNums; i < 32; i++, number++) {
        number->kind = 0;
    }
    for (i = 0, gauge = btlHudUnitGauges; i < 12; i++, gauge++) {
        gauge->hits = -1;
    }
    for (i = 0, combo = btlHudEnemyComboPopups; i < 8; i++, combo++) {
        combo->order = 0;
    }
    for (i = 0, combo = btlHudPartyComboPopups; i < 8; i++, combo++) {
        combo->order = 0;
    }
    for (i = 0, icons = btlHudStatusIcons; i < 12; i++, icons++) {
        *icons = 0;
    }
    for (i = 0, icons = btlHudStatChanges; i < 12; i++, icons++) {
        *icons = 0;
    }
    for (i = 0, mark = btlHudLabelMarks; i < 12; i++, mark++) {
        *mark = 0;
    }
    for (i = 0, mark = btlHudMissMarkers; i < 12; i++, mark++) {
        *mark = 0;
    }
}

/* Ages the eight combo lines and slides each toward the width of its place. */
void BtlHudComboPopupsUpdate(HudCombo *bar) {
    s32 i;
    s32 j;

    for (i = 0; i < 8; i++, bar++) {
        f32 target;

        if (bar->order == 0) {
            continue;
        }
        if (++bar->time >= 0x81) {
            HudCombo *order = (bar->unit >= 4) ? btlHudEnemyComboPopups : btlHudPartyComboPopups;

            for (j = 0; j < 8; j++, order++) {
                if (bar->order < order->order) {
                    order->order--;
                }
            }
            bar->order = 0;
        }
        target = bar->order * 24.0f + 96.0f;
        if (target < bar->y) {
            bar->y -= 6.0f;
            if (bar->y < target) {
                bar->y = target;
            }
        } else if (bar->y < target) {
            bar->y += 6.0f;
            if (target < bar->y) {
                bar->y = target;
            }
        }
    }
}

void BtlHudComboPopupsDraw(HudCombo *popups) {
    HudStyle sprite;
    s32 digits[8];
    s32 others[8];
    s32 i;
    s32 j;
    s32 k;
    f32 x;

    sprite.angle = 0;
    sprite.flags = 0;
    sprite.scaleX = sprite.scaleY = 1.0f;
    for (i = 0; i < 8; i++, popups++) {
        if (popups->order <= 0) {
            continue;
        }
        if (popups->unit >= 4) {
            (*(void (**)(s32, u32))njSetQuadTextureSlot)(1, 0xFFFFFFFF);
            x = 20.0f;
            if (popups->time < 0x10) {
                x = (1.0f - njSin(popups->time << 10)) * popups->slide + 20.0f;
            }
            BtlSpriteDraw(&sprite, &btlEnemyNameSprites[popups->name], x, popups->y - 12.0f, 0.41666666f);
        } else {
            x = 620.0f;
            njSetTexture(btlMenuTextures);
            (*(void (**)(s32, u32))njSetQuadTextureSlot)(3, 0xFFFFFFFF);
            if (popups->time < 0x10) {
                x = (1.0f - njSin(popups->time << 10)) * popups->slide + 620.0f;
            }
            BtlSpriteDraw(&sprite, &D_001695D8[popups->name], x - 24.0f, popups->y - 12.0f, 0.41666666f);
            njSetTexture(btlFxTexList);
        }
        (*(void (**)(s32, u32))njSetQuadTextureSlot)(0, 0xFFFFFFFF);
        x += popups->width;
        if (popups->hits >= 2) {
            for (k = UtilSplitDigits(popups->hits, digits); k < 8; k++) {
                BtlSpriteDraw(&sprite, &btlHudHitDigitSprites[digits[k]], x, popups->y, 0.42016804f);
                x += 16.0f;
            }
            x += 8.0f;
            BtlSpriteDraw(&sprite, &btlHudHitsSprite, x, popups->y, 0.42016804f);
            x += 32.0f;
        }
        for (j = UtilSplitDigits(popups->damage, others); j < 8; j++) {
            BtlSpriteDraw(&sprite, &btlHudDamageDigitSprites[others[j]], x, popups->y, 0.42016804f);
            x += 15.0f;
        }
        BtlSpriteDraw(&sprite, &btlHudDamageLabelSprite, x + 4.0f, popups->y, 0.42016804f);
    }
}

void BtlHudComboPopupAdd(s32 index) {
    HudGauge *hits = &btlHudUnitGauges[index];
    f32 screen[2];
    s32 digits[8];
    HudCombo *slot;
    HudCombo *p;
    s32 i;
    s32 last;
    f32 width;

    if (hits->hits >= 2 || (index >= 4 && hits->hits > 0 && gSpecialBattle > 0 && gSpecialBattle < 10)) {
        slot = index >= 4 ? btlHudEnemyComboPopups : btlHudPartyComboPopups;
        for (i = 0; i < 8; i++, slot++) {
            if (slot->order == 0) {
                break;
            }
        }
        if (i >= 8) {
            if (hits->hold <= 0) {
                hits->hits = -1;
            } else {
                hits->hits = 0;
            }
            return;
        }
        last = 0;
        p = index >= 4 ? btlHudEnemyComboPopups : btlHudPartyComboPopups;
        for (i = 0; i < 8; i++, p++) {
            if (last < p->order) {
                last = p->order;
            }
        }
        slot->order = last + 1;
        slot->time = 0;
        slot->hits = hits->hits;
        slot->damage = hits->damage;
        slot->unit = index;
        slot->name = index < 4 ? ((MemberData *)btlUnits[index].data)->character - 1
                               : ((EnemyNameData *)btlUnits[index].data)->nameSprite;
        UtilWorldToScreen(0, UnitPartPosition(index, 1), screen);
        screen[0] -= 41.0f;
        screen[1] += 48.0f;
        slot->y = 0.0f;
        if (screen[0] < -256.0f || screen[0] > 896.0 || screen[1] < -64.0f || screen[1] > 544.0) {
            slot->slide = index >= 4 ? -256.0f : 256.0f;
            slot->y = slot->order * 24.0f + 96.0f;
        }
        width = (8 - UtilSplitDigits(hits->hits, digits)) * 16.0f;
        if (index >= 4) {
            if (slot->y == 0.0f) {
                slot->slide = screen[0] - width * 0.5f - 20.0f;
            }
            slot->width = 24.0f;
        } else {
            if (slot->y == 0.0f) {
                slot->slide = screen[0] - width * 0.5f - 620.0f;
            }
            width += (8 - UtilSplitDigits(hits->damage, digits)) * 15.0f;
            slot->width = -(width + 24.0f + 8.0f + 32.0f + 4.0f + 48.0f);
        }
        if (slot->y == 0.0f) {
            slot->slide -= slot->width;
            slot->y = screen[1] - 12.0f;
        }
    }
    if (hits->hold <= 0) {
        hits->hits = -1;
    } else {
        hits->hits = 0;
    }
}
