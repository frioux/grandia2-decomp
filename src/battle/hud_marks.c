/* Marks over units: status icons, stat changes, evade and miss. */
#include "common.h"
#include "btl_hud.h"
#include "slots.h"
#include "btl_actor.h"

extern s32 btlActingUnit;
extern void BattleFree(void *block);
extern HudSprite btlHudStatusIconSprites[];
extern HudVec *UnitPartPosition(s32, s32);
extern void UtilWorldToScreen(s32, HudVec *, HudPoint *);
extern void BtlSpriteDraw(HudStyle *, HudSprite *, f32, f32, f32);
extern void *BattleAlloc(s32 size);
extern Actor btlUnits[];
extern HudSprite btlHudStatChangeSprites[];
extern HudSprite btlHudStatDownSprite;
extern HudSprite btlHudStatAmountSprites[];
extern HudSprite btlHudEvadeSprite;
extern HudSprite btlHudMissSprite;

void BtlHudStatusIconsUpdate(void) {
    s32 i;
    HudIcons *p;

    for (i = 0; i < 12; i++) {
        p = btlHudStatusIcons[i];
        if (p != 0) {
            if (p->time < 0) {
                if (btlActingUnit != 12) {
                    continue;
                }
                p->time = 0;
            }
            if (p->state < 8) {
                if (++p->time >= 0x20) {
                    p->time = 0;
                    p->state++;
                }
                if (p->state < 8 && !((p->mask >> p->state) & 1)) {
                    do {
                        p->state++;
                        p->time = 0;
                    } while (p->state < 8 && !((p->mask >> p->state) & 1));
                }
            } else {
                BattleFree(btlHudStatusIcons[i]);
                btlHudStatusIcons[i] = 0;
            }
        }
    }
}

void BtlHudStatusIconsDraw(void) {
    HudStyle style;
    HudPoint screen;
    s32 i;

    style.angle = 0;
    style.flags = 0;
    ((void (*)(s32, u32)) *(s32 *)njSetQuadTextureSlot)(1, 0x80FFFFFF);
    for (i = 0; i < 12; i++) {
        HudIcons *status = btlHudStatusIcons[i];

        if (status != 0 && status->time >= 0 && status->state < 8) {
            f32 alpha;

            UtilWorldToScreen(0, UnitPartPosition(i, 1), &screen);
            screen.y -= 64.0f;
            alpha = 1.0f - status->time / 160.0f;
            style.scaleX = style.scaleY = alpha;
            BtlSpriteDraw(&style, &btlHudStatusIconSprites[status->state], screen.x, screen.y, 0.4273504f);
        }
    }
}

void BtlHudStatusIconShow(s32 *unit, s32 mask) {
    HudIcons *p = btlHudStatusIcons[*unit];

    if (mask != 0) {
        if (p == 0) {
            p = btlHudStatusIcons[*unit] = BattleAlloc(sizeof(HudIcons));
        }
        p->mask = mask;
        p->time = 0;
        p->state = 0;
    }
}

void BtlHudStatChangesUpdate(void) {
    s32 i;
    HudIcons *p;

    for (i = 0; i < 12; i++) {
        p = btlHudStatChanges[i];
        if (p != 0) {
            if (p->time < 0) {
                if (btlActingUnit != 12) {
                    continue;
                }
                p->time = 0;
            }
            if (p->state < 4) {
                if (++p->time >= 0x20) {
                    p->time = 0;
                    p->state++;
                }
                if (p->state < 4 && !((p->mask >> p->state) & 1)) {
                    do {
                        p->state++;
                        p->time = 0;
                    } while (p->state < 4 && !((p->mask >> p->state) & 1));
                }
            } else {
                BattleFree(btlHudStatChanges[i]);
                btlHudStatChanges[i] = 0;
            }
        }
    }
}

void BtlHudStatChangesDraw(void) {
    HudStyle style;
    HudPoint screen;
    s32 i;
    s32 value;

    style.angle = 0;
    style.flags = 0;
    style.scaleY = 1.0f;
    style.scaleX = 1.0f;
    for (i = 0; i < 12; i++) {
        HudIcons *popup = btlHudStatChanges[i];

        if (popup != 0 && btlUnits[i].life >= 0x40 && popup->time >= 0 && popup->state < 4) {
            UtilWorldToScreen(0, UnitPartPosition(i, 1), &screen);
            screen.x += 32.0f;
            screen.y += 16.0f;
            (*(void (**)(s32, u32))njSetQuadTextureSlot)(0, 0xFFFFFFFF);
            BtlSpriteDraw(&style, &btlHudStatChangeSprites[popup->state], screen.x, screen.y, 0.41666666f);
            switch (popup->state) {
            case 0:
                value = btlUnits[i].boosts[0];
                break;
            case 1:
                value = btlUnits[i].boosts[1];
                break;
            case 2:
                value = btlUnits[i].boosts[2];
                break;
            case 3:
                value = btlUnits[i].boosts[3];
                break;
            }
            if (value < 0) {
                (*(void (**)(s32, u32))njSetQuadTextureSlot)(0, 0xFFC00020);
                value = -value;
                BtlSpriteDraw(&style, &btlHudStatDownSprite, screen.x, screen.y + 8.0f, 0.4237288f);
            }
            BtlSpriteDraw(&style, &btlHudStatAmountSprites[value], screen.x, screen.y + 8.0f, 0.42016804f);
        }
    }
}

void BtlHudStatChangeShow(s32 *unit, s32 mask) {
    HudIcons *p = btlHudStatChanges[*unit];

    if (mask != 0) {
        if (p == 0) {
            p = btlHudStatChanges[*unit] = BattleAlloc(sizeof(HudIcons));
        }
        p->mask = mask;
        p->time = 0;
        p->state = 0;
    }
}

void BtlHudLabelMarksUpdate(void) {
    s32 i;
    HudMark *p;

    for (i = 0; i < 12; i++) {
        p = btlHudLabelMarks[i];
        if (p != 0) {
            switch (p->type) {
            case 0:
                if (p->time >= 0x10) {
                    p->time = 0;
                    p->type = 1;
                }
                break;
            case 1:
                if (p->time >= 0x40) {
                    BattleFree(p);
                    btlHudLabelMarks[i] = 0;
                    continue;
                }
                break;
            }
            p->time++;
        }
    }
}

void BtlHudLabelMarksDraw(void) {
    HudStyle style;
    HudPoint screen;
    HudVec world;
    s32 i;

    style.angle = 0;
    style.flags = 0;
    style.scaleY = 1.25f;
    style.scaleX = 1.25f;
    for (i = 0; i < 12; i++) {
        HudMark *popup = btlHudLabelMarks[i];

        if (popup != 0) {
            world.x = popup->x;
            world.z = popup->z;
            world.y = 100.0f;
            UtilWorldToScreen(0, &world, &screen);
            switch (popup->type) {
            case 0: {
                f32 t = popup->time * 0.0625f;

                (*(void (**)(s32, u32))njSetQuadTextureSlot)(5, ((s32)(t * 128.0f) << 24) | 0xFFFFFF);
                t = 1.0f - t;
                t = t * t * 200.0f;
                BtlSpriteDraw(&style, &btlHudEvadeSprite, screen.x - t, screen.y, 0.43103445f);
                BtlSpriteDraw(&style, &btlHudEvadeSprite, screen.x + t, screen.y, 0.43103445f);
                break;
            }
            case 1:
                if (popup->time < 0x20) {
                    (*(void (**)(s32, u32))njSetQuadTextureSlot)(5, 0xFFFFFFFF);
                } else {
                    (*(void (**)(s32, u32))njSetQuadTextureSlot)(5, ((s32)((0x40 - popup->time) * 0xFF * 0.03125f) << 24) | 0xFFFFFF);
                }
                BtlSpriteDraw(&style, &btlHudEvadeSprite, screen.x, screen.y, 0.43103445f);
                break;
            }
        }
    }
}

/* marks the place a unit evaded from */
void BtlHudLabelMarkShow(Actor *unit) {
    HudMark *mark = btlHudLabelMarks[unit->index];

    if (mark == 0) {
        mark = btlHudLabelMarks[unit->index] = BattleAlloc(sizeof(HudMark));
    }
    mark->x = unit->position.x;
    mark->type = 0;
    mark->time = 0;
    mark->z = unit->position.z;
}

void BtlHudMissMarkersUpdate(void) {
    s32 i;
    HudMark *p;

    for (i = 0; i < 12; i++) {
        p = btlHudMissMarkers[i];
        if (p != 0) {
            switch (p->type) {
            case 0:
                if (p->time == 2) {
                    if (btlUnits[i].flags & 1) {
                        BattleFree(p);
                        btlHudMissMarkers[i] = 0;
                        continue;
                    }
                } else if (p->time >= 0x18) {
                    p->type = 1;
                    p->time = 0;
                }
                break;
            case 1:
                if (p->time >= 0x14) {
                    p->type = 2;
                    p->time = 0;
                }
                break;
            case 2:
                if (p->time >= 0x40) {
                    BattleFree(p);
                    btlHudMissMarkers[i] = 0;
                    continue;
                }
                break;
            }
            p->time++;
        }
    }
}

void BtlHudMissMarkersDraw(void) {
    HudStyle style;
    HudPoint screen;
    HudVec world;
    s32 i;

    style.angle = 0;
    style.flags = 0;
    style.scaleY = 1.25f;
    style.scaleX = 1.25f;
    for (i = 0; i < 12; i++) {
        HudMark *popup = btlHudMissMarkers[i];

        if (popup != 0 && popup->type > 0) {
            world.x = popup->x;
            world.z = popup->z;
            world.y = 20.0f;
            UtilWorldToScreen(0, &world, &screen);
            switch (popup->type) {
            case 1: {
                f32 t = popup->time * 0.05f;

                (*(void (**)(s32, u32))njSetQuadTextureSlot)(5, ((s32)(t * 255.0f) << 24) | 0xFFFFFF);
                t = 1.0f - t;
                t = t * t * 70.0f;
                BtlSpriteDraw(&style, &btlHudMissSprite, screen.x, screen.y - t, 0.43103445f);
                break;
            }
            case 2:
                if (popup->time < 0x20) {
                    (*(void (**)(s32, u32))njSetQuadTextureSlot)(5, 0xFFFFFFFF);
                } else {
                    (*(void (**)(s32, u32))njSetQuadTextureSlot)(5, ((s32)((0x40 - popup->time) * 0xFF * 0.03125f) << 24) | 0xFFFFFF);
                }
                BtlSpriteDraw(&style, &btlHudMissSprite, screen.x, screen.y, 0.43103445f);
                break;
            }
        }
    }
}

/* puts up or takes down the miss mark over a unit */
void BtlHudMissMarkerSet(Actor *unit, s32 on) {
    HudMark *mark = btlHudMissMarkers[unit->index];

    if (on == 0) {
        if (mark != 0) {
            BattleFree(mark);
            btlHudMissMarkers[unit->index] = 0;
        }
    } else {
        if (mark == 0) {
            mark = btlHudMissMarkers[unit->index] = BattleAlloc(sizeof(HudMark));
        }
        mark->type = 0;
        mark->x = unit->position.x;
        mark->time = 0;
        mark->z = unit->position.z;
    }
}
