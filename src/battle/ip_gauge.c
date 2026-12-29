/* The turn gauge along the bottom of the screen, the members' panels along the
 * top with the light around the one who can go wild, and the radar. */
#pragma oldas
#include "common.h"
#include "slots.h"
#include "btl_draw.h"
#include "btl_hud.h"
#include "btl_ip.h"
#include "btl_options.h"
#include "btl_tables.h"
#include "btl_unit.h"
#include "btl_util.h"

#define PANEL_WIDTH 160.0f
#define PANEL_Y 32.0f
#define PANEL_UP_Y -80.0f
#define PANEL_X(member) ((member) * PANEL_WIDTH + 8.0f)

#define GAUGE_X 312.0f      /* 300 long */
#define GAUGE_Y (btlIpGauge.y + 408.0f)
#define GAUGE_SLIDE 128.0f

/* a strip's added light by colour: blue, green, red */
#define SPECULAR(style) ((u8 *)&style.specular)

extern BtlTexList btlFxTexList;
extern BtlTexList *btlMenuTexList;
extern BtlTexList *btlMenuTextures;
extern SpriteFrame btlIpBarSprites[];
extern SpriteFrame btlIpIconFrameSprite;
extern SpriteFrame btlCharNameSprites[];
extern SpriteFrame btlEnemyNameSprites[];
extern SpriteFrame btlCaptionGaugeLabels[]; /* the last is the frame of a bar */
extern SpriteFrame btlStatusIconSprites[];
extern SpriteFrame menuTacticsSprites[];
extern u8 ipPanelHpDigits[];     /* the digits of a panel's numbers */
extern const f32 ipAuraEdgeKeys[4][9]; /* the rim: x and y of its inner edge, then of its outer */

extern void BtlHudDmgInit(void);
extern s32 BtlAreaTargetMask(Actor *unit);
extern void DbgBtlDrawUnitMap(f32 x, f32 y, f32 scale);
extern void BtlDrawNumber(s32 value, s32 digits, ScreenQuad *quad, void *font, f32 z);

void IpAuraEdge(BtlColorVertex *out, f32 place, IpPanel *panel, f32 stretch);

void IpInit(void) {
    s32 i;
    IpPanel *panel;

    btlHudHideFlags = HUD_OFF | HUD_TURN_BAR | HUD_STATUS_PANELS | HUD_DAMAGE;
    BtlHudDmgInit();
    panel = btlIpPanels;
    for (i = 0; i < PARTY_UNITS; i++) {
        panel->unkC = 0.0f;
        panel->mode = PANEL_UP;
        panel->shown = 1;
        panel->p.x = PANEL_X(i);
        panel->p.y = PANEL_UP_Y;
        panel->shakeX = panel->shakeY = 0.0f;
        panel->sp = 0.0f;
        panel->mp = 0.0f;
        panel->hp = 0.0f;
        panel->icons[7].state = 0;
        panel->icons[6].state = 0;
        panel->icons[5].state = 0;
        panel->icons[4].state = 0;
        panel->icons[3].state = 0;
        panel->icons[2].state = 0;
        panel->icons[1].state = 0;
        panel->icons[0].state = 0;
        btlIpPanelShake[i] = 0;
        panel++;
    }
    btlIpGauge.y = GAUGE_SLIDE;
    btlIpGauge.unit = NO_GAUGE_UNIT;
    btlIpGauge.shown = 0;
    btlIpGauge.flash = 0.0f;
    btlRageGaugeView.scroll = 0.0f;
    btlRageGaugeView.state = RAGE_FILLS;
    btlIpGauge.slide = 0;
    btlIpGauge.targets = 0;
}

void BtlHudSetVisible(s32 on) {
    if (on == 0) {
        btlHudHideFlags |= HUD_OFF;
    } else {
        btlHudHideFlags &= HUD_OFF - 1;
    }
}

/* Draws the units on a map (a debug display). */
void BtlRadarDraw(void) {
    NJS_POINT2COL square;
    s32 i;

    Point2ColAlloc(&square, 4);
    for (i = 0; i < 4; i++) {
        square.col[i].color = 0x40C0C0C0;
    }
    SCREEN_POINT(square.p, 0, 449.5f, 65.5f);
    SCREEN_POINT(square.p, 1, 449.5f, 190.5f);
    SCREEN_POINT(square.p, 2, 574.5f, 65.5f);
    SCREEN_POINT(square.p, 3, 574.5f, 190.5f);
    BtlDrawTriangle2D(&square, 2, -2.8f, 0x62);
    Point2ColFree(&square);
    DbgBtlDrawUnitMap(512.0f, 128.0f, 1.0f / 16.0f);
}

void IpGaugeSetShown(s32 on) {
    if (on == 0) {
        btlIpGauge.shown = 0;
    } else {
        btlIpGauge.shown = 1;
    }
}

/* The player gives a command to this member. */
void IpGaugeSetActor(s32 unit) {
    btlIpGauge.flash = 1.0f;
    btlIpGauge.unit = unit;
}

/* Marks the members that the move of the target, an enemy, would reach. */
void IpGaugeSetTargets(void) {
    s32 target = btlUnits[btlIpGauge.unit].target;

    if (target >= PARTY_UNITS && (&btlUnits[target])->skill < NO_SKILL) {
        btlIpGauge.targets = BtlAreaTargetMask(&btlUnits[target]);
    }
}

void IpGaugeClearActor(void) {
    btlIpGauge.unit = NO_GAUGE_UNIT;
}

/* Slides the gauge in or out. */
void IpGaugeUpdate(void) {
    IpGauge *gauge;
    s32 n;

    btlIpGauge.flash -= 0.025f;
    if (btlIpGauge.flash < 0.0f) {
        btlIpGauge.flash = 0.0f;
    }
    gauge = &btlIpGauge;
    if (gauge->shown == 0) {
        n = gauge->slide;
        if (n <= 0) {
            return;
        }
        n--;
        gauge->slide = n;
        if (n <= 0) {
            gauge->y = GAUGE_SLIDE;
            return;
        }
    } else {
        n = gauge->slide;
        if (n >= 16) {
            return;
        }
        n++;
        gauge->slide = n;
        if (n >= 16) {
            gauge->y = 0.0f;
            return;
        }
    }
    gauge->y = (1.0f - njSin(n << 10)) * GAUGE_SLIDE;
}

/* Draws the gauge with every unit at its place in time: the party above the
 * line, the enemies below; the actor and its target in front. */
void IpTurnBarDraw(void) {
    ScreenQuad quad;
    SpriteStyle style;
    Actor *unit;
    f32 alpha;
    f32 x;
    f32 depth;
    s32 i;

    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 10);
    njSetTexture(&btlFxTexList);
    njQuadTextureStart(1);
    njSetQuadTexture(6, 0xFFFFFFFF);
    quad.u0 = (f32)(-(btlFrameCount * 2) & 0xFF) * (1.0f / 256.0f);
    quad.u1 = quad.u0 + 4.0f;
    quad.v0 = 0.75390625f;
    quad.v1 = 0.9921875f;
    quad.x0 = GAUGE_X;
    quad.x1 = 612.0f;
    quad.y0 = GAUGE_Y - 14.0f;
    quad.y1 = quad.y0 + 7.0f;
    njDrawQuadTexture(&quad, 0.3846154f);
    quad.y0 = GAUGE_Y + 7.0f;
    quad.y1 = quad.y0 + 7.0f;
    njDrawQuadTexture(&quad, 0.3846154f);
    quad.u0 = (f32)(btlFrameCount * -5 & 0xFF) * (1.0f / 256.0f);
    quad.v0 = 0.50390625f;
    quad.u1 = quad.u0 + 2.0f;
    quad.v1 = 0.7421875f;
    quad.x0 = 512.0f;
    quad.y0 = GAUGE_Y - 6.0f;
    quad.x1 = 612.0f;
    quad.y1 = quad.y0 + 12.0f;
    njDrawQuadTexture(&quad, 0.3846154f);
    njQuadTextureEnd();
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 6);
    njQuadTextureStart(1);
    njSetQuadTexture(5, 0xFFFFFFFF);
    style.scaleX = style.scaleY = 1.0f;
    style.angle = 0;
    style.flags = 0;
    style.color = 0xFFFFFFFF;
    BtlSpriteDraw(&style, &btlIpBarSprites[3], GAUGE_X, GAUGE_Y, 0.3861004f);
    BtlSpriteDraw(&style, &btlIpBarSprites[4], GAUGE_X, GAUGE_Y, 0.3861004f);
    BtlSpriteDraw(&style, &btlIpBarSprites[5], GAUGE_X, GAUGE_Y, 0.3861004f);
    BtlSpriteDraw(&style, &btlIpBarSprites[6], GAUGE_X, GAUGE_Y, 0.3861004f);
    BtlSpriteDraw(&style, &btlIpBarSprites[7], GAUGE_X, GAUGE_Y, 0.3861004f);
    BtlSpriteDraw(&style, &btlIpBarSprites[8], GAUGE_X, GAUGE_Y, 0.3861004f);
    BtlSpriteDraw(&style, &btlIpBarSprites[9], GAUGE_X, GAUGE_Y, 0.3861004f);
    BtlSpriteDraw(&style, &btlIpBarSprites[0], 496.0f, GAUGE_Y, 0.3875969f);
    BtlSpriteDraw(&style, &btlIpBarSprites[1], 596.0f, GAUGE_Y, 0.3875969f);
    BtlSpriteDraw(&style, &btlIpBarSprites[2], GAUGE_X, GAUGE_Y, 0.3875969f);
    if (btlIpGauge.flash > 0.0f) {
        njQuadTextureEnd();
        njTextureFilterMode(1);
        njQuadTextureStart(1);
        njSetQuadTexture(5, 0xFFFFFFFF);
        style.scaleX = style.scaleY = btlIpGauge.flash * btlIpGauge.flash * 4.0f + 1.0f;
        njSetQuadTextureColor((u32)(btlIpGauge.flash * 3221225472.0f) | 0xFFFFFF);
        BtlSpriteDraw(&style, &btlIpBarSprites[0], 496.0f, GAUGE_Y, 0.4166667f);
        style.scaleX = style.scaleY = btlIpGauge.flash * btlIpGauge.flash * 6.0f + 1.0f;
        njSetQuadTextureColor((u32)(btlIpGauge.flash * 1610612736.0f) | 0xFFFFFF);
        BtlSpriteDraw(&style, &btlIpBarSprites[0], 496.0f, GAUGE_Y, 0.4201681f);
        njSetQuadTextureColor(0xFFFFFFFF);
        style.scaleX = style.scaleY = 1.0f;
        njQuadTextureEnd();
        njTextureFilterMode(0);
        njQuadTextureStart(1);
    }
    for (unit = btlUnits, i = 0; i < BATTLE_UNITS; i++, unit++) {
        if (unit->life >= UNIT_IN_FIGHT) {
            alpha = 1.0f;
            x = unit->gaugePlace;
            switch (unit->turnPhase) {
            case TURN_WAITING:
                if (x < 0.0f) {
                    x = 0.0f;
                }
                break;
            case TURN_PUSHED:
                if (x < 0.0f) {
                    alpha += x * 0.015625f;
                } else if (300.0f < x) {
                    alpha -= (x - 300.0f) * 0.015625f;
                }
                break;
            case TURN_PREPARING:
                if (x < 200.0f) {
                    x = 200.0f;
                }
                break;
            }
            njSetQuadTexture(5, (u32)(alpha * 4278190080.0f) | 0xFFFFFF);
            x += GAUGE_X;
            if (i < PARTY_UNITS) {
                depth = -2.56f;
                if (i == btlIpGauge.unit) {
                    depth = -2.3999999f;
                } else if (i == btlUnits[btlIpGauge.unit].target) {
                    depth = -2.3799999f;
                } else {
                    Actor *other;
                    s32 j;

                    for (j = 0, other = btlUnits; j < PARTY_UNITS; j++, other++) {
                        if (other->life >= UNIT_IN_FIGHT && unit->gaugePlace > other->gaugePlace) {
                            depth += 0.02f;
                        }
                    }
                }
                BtlSpriteDraw(&style, &btlIpIconFrameSprite, x, GAUGE_Y, -1.0f / (depth - 0.01f));
                njSetTexture(btlMenuTextures);
                njSetQuadTexture(3, (u32)(alpha * 4278190080.0f) | 0xFFFFFF);
                if (i == btlIpGauge.unit) {
                    style.scaleX = style.scaleY = 1.25f - njCos(btlFrameCount << 10) * 0.25f;
                }
                if (btlUnitBlend[i] > 0.0f) {
                    SPECULAR(style)[2] = SPECULAR(style)[1] = SPECULAR(style)[0] = btlUnitBlend[i] * 255.0f;
                    njQuadTextureEnd();
                    BtlSpriteDrawStrip(&style, &btlCharNameSprites[MEMBER(unit)->character], x - 26.0f,
                                       GAUGE_Y + 16.0f, -1.0f / depth);
                    njQuadTextureStart(1);
                } else if (btlIpGauge.unit < NO_GAUGE_UNIT && (btlIpGauge.targets >> i & 1)) {
                    s32 v = fabsf(njSin(btlFrameCount << 10)) * 240.0f;
                    SPECULAR(style)[0] = 0;
                    SPECULAR(style)[1] = 0;
                    SPECULAR(style)[2] = v;
                    njQuadTextureEnd();
                    BtlSpriteDrawStrip(&style, &btlCharNameSprites[MEMBER(unit)->character], x - 26.0f,
                                       GAUGE_Y + 16.0f, -1.0f / depth);
                    njQuadTextureStart(1);
                } else {
                    BtlSpriteDraw(&style, &btlCharNameSprites[MEMBER(unit)->character], x - 26.0f,
                                  GAUGE_Y + 16.0f, -1.0f / depth);
                }
                style.scaleX = style.scaleY = 1.0f;
                njSetTexture(&btlFxTexList);
            } else {
                Actor *other;
                s32 j;

                depth = -2.56f;
                if (i == btlUnits[btlIpGauge.unit].target) {
                    depth = -2.3799999f;
                }
                for (j = PARTY_UNITS, other = &btlUnits[PARTY_UNITS]; j < BATTLE_UNITS; j++, other++) {
                    if (other->life >= UNIT_IN_FIGHT && unit->gaugePlace > other->gaugePlace) {
                        depth += 0.02f;
                    }
                }
                style.flags = SPRITE_FLIP_Y;
                BtlSpriteDraw(&style, &btlIpIconFrameSprite, x, GAUGE_Y - 40.0f, -1.0f / (depth - 0.01f));
                style.flags = 0;
                njSetQuadTexture(1, (u32)(alpha * 4278190080.0f) | 0xFFFFFF);
                if (btlUnitBlend[i] > 0.0f) {
                    SPECULAR(style)[2] = SPECULAR(style)[1] = SPECULAR(style)[0] = btlUnitBlend[i] * 255.0f;
                    njQuadTextureEnd();
                    BtlSpriteDrawStrip(&style, &btlEnemyNameSprites[ENEMY(unit)->template.nameSprite],
                                       x - 26.0f, GAUGE_Y - 40.0f, -1.0f / depth);
                    njQuadTextureStart(1);
                } else {
                    BtlSpriteDraw(&style, &btlEnemyNameSprites[ENEMY(unit)->template.nameSprite], x - 26.0f,
                                  GAUGE_Y - 40.0f, -1.0f / depth);
                }
            }
        }
    }
    btlIpGauge.targets = 0;
    njQuadTextureEnd();
}

/* Moves the panels to another place, or sets the state of the rage light (unit
 * 12, in `shown`); `i` is left unset then. */
void IpPanelSetMode(s32 unit, s32 mode, s32 shown) {
    IpPanel *panel;
    s32 i;

    if (unit == NO_UNIT) {
        btlRageGaugeView.state = shown;
        if (shown == RAGE_BREAKS_OUT) {
            btlRageGaugeView.level = 0.0f;
        } else if (shown > 0) {
            if (shown < 4) {
                btlRageGaugeView.level = 1.0f;
            }
        }
    } else if (unit < PARTY_UNITS) {
        panel = &btlIpPanels[unit];
        i = PARTY_UNITS - 1;
    } else {
        panel = btlIpPanels;
        i = 0;
    }
    for (; i < PARTY_UNITS; i++, panel++) {
        if (panel->mode != mode) {
            panel->mode = mode;
            panel->time = 0;
            panel->from = panel->p;
        }
        panel->shown = shown;
    }
}

void IpPanelStatusIconSetActive(PanelIcon *icon, s32 on) {
    if (on != 0) {
        if (icon->state <= 0) {
            icon->state = 1;
            icon->x = PANEL_WIDTH;
            icon->alpha = 0.0f;
            icon->scale = 1.0f;
        }
    } else if (icon->state > 0) {
        icon->state = -1;
    }
}

/* Moves an icon towards its place in the row, or grows and fades one that goes. */
void IpPanelStatusIconMove(PanelIcon *icon, f32 target) {
    f32 way;

    if (icon->state > 0) {
        if (icon->alpha < 1.0f) {
            icon->alpha += 1.0f / 32.0f;
            if (icon->alpha > 1.0f) {
                icon->alpha = 1.0f;
            }
        }
        way = icon->x - target;
        if (fabsf(way) < 0.5f) {
            icon->x = target;
            return;
        }
        way *= 0.125f;
        if (fabsf(way) < 0.5f) {
            way = way > 0.0f ? 0.5f : -0.5f;
        }
        icon->x -= way;
    } else if (icon->state < 0) {
        if (icon->alpha > 0.0f) {
            icon->alpha -= 1.0f / 32.0f;
            if (icon->alpha <= 0.0f) {
                icon->alpha = 0.0f;
                icon->state = 0;
            }
        }
        icon->scale += 1.0f / 32.0f;
    }
}

/* Lets a bar follow its value. */
#define FOLLOW(bar, value, max)                        \
    if (max > 0) {                                     \
        full = (f32)value / (f32)max;                  \
        way = bar - full;                              \
        if (fabsf(way) < 0.01f) {                      \
            bar = full;                                \
        } else if (way > 0.0f) {                       \
            bar += -0.01f;                             \
        } else {                                       \
            bar += 0.01f;                              \
        }                                              \
    }

/* Moves the panels, their bars and icons, and the rage light. */
void IpPanelFrameUpdate(void) {
    f32 full;
    f32 way;
    IpPanel *panel;
    UnitSheet *sheet;
    s32 i;
    s32 status;
    f32 t;
    f32 tb;
    f32 tx;
    f32 step;
    f32 at;

    for (i = 0, panel = btlIpPanels; i < PARTY_UNITS; i++, panel++) {
        if (btlUnits[i].life >= UNIT_DOWN) {
            switch (panel->mode) {
            case PANEL_AWAY:
                if (panel->time == 0) {
                    panel->unkC = 0.0f;
                    switch (i) {
                    case 0:
                        panel->p.x = -PANEL_WIDTH;
                        panel->p.y = PANEL_Y;
                        break;
                    case 1:
                    case 2:
                        panel->p.x = PANEL_X(i);
                        panel->p.y = PANEL_UP_Y;
                        break;
                    case 3:
                        panel->p.x = 640.0f;
                        panel->p.y = PANEL_Y;
                        break;
                    }
                    panel->time = 1;
                }
                break;
            case PANEL_UP:
                if (panel->time == 0) {
                    panel->time = 1;
                    panel->p.y = PANEL_UP_Y;
                    panel->unkC = 0.0f;
                    panel->p.x = PANEL_X(i);
                }
                break;
            case PANEL_IN_ROW:
                if (panel->time < 16) {
                    tx = PANEL_X(i);
                    if (panel->time == 0) {
                        panel->unkC = 1.0f;
                    }
                    t = ++panel->time * 0.0625f;
                    panel->p.x = panel->from.x + (tx - panel->from.x) * t;
                    panel->p.y = panel->from.y + (PANEL_Y - panel->from.y) * t;
                } else if (panel->time == 16) {
                    panel->time = 17;
                    panel->p.y = PANEL_Y;
                    panel->p.x = PANEL_X(i);
                }
                break;
            case PANEL_GATHERED:
                if (panel->time < 16) {
                    if (panel->time == 0) {
                        panel->unkC = 1.0f;
                    }
                    tx = 136.0f;
                    tb = ++panel->time * 0.0625f;
                    panel->p.x = panel->from.x + (tx - panel->from.x) * tb;
                    panel->p.y = panel->from.y + (PANEL_Y - panel->from.y) * tb;
                } else if (panel->time == 16) {
                    panel->p.x = 136.0f;
                    panel->p.y = PANEL_Y;
                    panel->time = 17;
                }
                break;
            case PANEL_LEAVES:
                switch (i) {
                case 0:
                    panel->p.x -= panel->time;
                    if (panel->p.x < -PANEL_WIDTH) {
                        panel->mode = PANEL_AWAY;
                    }
                    break;
                case 1:
                case 2:
                    panel->p.y -= panel->time;
                    if (panel->p.y < PANEL_UP_Y) {
                        panel->mode = PANEL_AWAY;
                    }
                    break;
                case 3:
                    panel->p.x += panel->time;
                    if (640.0f < panel->p.x) {
                        panel->mode = PANEL_AWAY;
                    }
                    break;
                }
                panel->time++;
                break;
            }
            sheet = &btlUnits[i].sheet;
            FOLLOW(panel->hp, sheet->hp, sheet->maxHp)
            FOLLOW(panel->mp, sheet->mp, sheet->maxMp)
            FOLLOW(panel->sp, sheet->sp, sheet->maxSp)
            status = btlUnits[i].sheet.status;
            IpPanelStatusIconSetActive(&panel->icons[0], status & AIL_DOWN);
            IpPanelStatusIconSetActive(&panel->icons[1], status & AIL_POISON);
            IpPanelStatusIconSetActive(&panel->icons[2], status & AIL_PLAGUE);
            IpPanelStatusIconSetActive(&panel->icons[3], status & AIL_SLEEP);
            IpPanelStatusIconSetActive(&panel->icons[4], status & AIL_PARALYSIS);
            IpPanelStatusIconSetActive(&panel->icons[5], status & AIL_CONFUSION);
            IpPanelStatusIconSetActive(&panel->icons[6], status & AIL_MAGIC_BLOCK);
            IpPanelStatusIconSetActive(&panel->icons[7], status & AIL_SKILL_BLOCK);
            at = 0.0f;
            if (panel->icons[0].state > 0 || panel->icons[1].state > 0 || panel->icons[2].state > 0) {
                at += 1.0f;
            }
            if (panel->icons[3].state > 0 || panel->icons[4].state > 0) {
                at += 1.0f;
            }
            if (panel->icons[5].state > 0) {
                at += 1.0f;
            }
            if (panel->icons[6].state > 0) {
                at += 1.0f;
            }
            if (panel->icons[7].state > 0) {
                at += 1.0f;
            }
            step = 10.0f;
            step *= 1.0f - (5.0f - at) / 5.0f;
            step = 24.0f - step;
            at = 0.0f;
            IpPanelStatusIconMove(&panel->icons[0], at);
            IpPanelStatusIconMove(&panel->icons[1], at);
            IpPanelStatusIconMove(&panel->icons[2], at);
            if (panel->icons[0].state > 0 || panel->icons[1].state > 0 || panel->icons[2].state > 0) {
                at += step;
            }
            IpPanelStatusIconMove(&panel->icons[3], at);
            IpPanelStatusIconMove(&panel->icons[4], at);
            if (panel->icons[3].state > 0 || panel->icons[4].state > 0) {
                at += step;
            }
            IpPanelStatusIconMove(&panel->icons[5], at);
            if (panel->icons[5].state > 0) {
                at += step;
            }
            IpPanelStatusIconMove(&panel->icons[6], at);
            if (panel->icons[6].state > 0) {
                at += step;
            }
            IpPanelStatusIconMove(&panel->icons[7], at);
            if (btlIpPanelShake[i] > 0) {
                if (!(btlIpPanelShake[i] & 1)) {
                    panel->shakeX = (RANDOM() - 0.5f) * (f32)btlIpPanelShake[i] * 0.625f;
                    if (btlIpPanelShake[i] & 2) {
                        panel->shakeY = (f32)-btlIpPanelShake[i] * 0.25f;
                    } else {
                        panel->shakeY = (f32)btlIpPanelShake[i] * 0.25f;
                    }
                }
                if (--btlIpPanelShake[i] <= 0) {
                    panel->shakeX = panel->shakeY = 0.0f;
                }
            }
        }
    }
    if (btlRageDisabled == 0) {
        switch (btlRageGaugeView.state) {
        case RAGE_FILLS:
            btlRageGaugeView.level = btlChar3Gauge.level * 0.01f;
            if (0.9f < btlRageGaugeView.level) {
                btlRageGaugeView.level = 1.0f;
            } else {
                btlRageGaugeView.level *= 1.1111112f;
            }
            btlRageGaugeView.scroll += btlRageGaugeView.level * 0.125f + 0.03125f;
            while (8.0f < btlRageGaugeView.scroll) {
                btlRageGaugeView.scroll -= 8.0f;
            }
            break;
        case RAGE_BREAKS_OUT:
            if (btlRageGaugeView.level < 1.0f) {
                btlRageGaugeView.level += 0.03125f;
                if (1.0f < btlRageGaugeView.level) {
                    btlRageGaugeView.level = 1.0f;
                }
            }
            break;
        case RAGE_RUNS:
            break;
        case RAGE_FADES:
            btlRageGaugeView.level -= 0.015625f;
            if (btlRageGaugeView.level <= 0.0f) {
                btlRageGaugeView.level = 0.0f;
                btlRageGaugeView.state = RAGE_FILLS;
            }
            break;
        }
    }
}

/* the word whose highest byte is btlOptions.ai (matching quirk) */
#define OPTIONS_WORD (*(s32 *)&btlOptions.options)

/* Draws the panels, and the light around character 3's: rays that go round
 * faster the fuller the gauge, or a burning rim. */
void IpStatusPanelsDraw(void) {
    ScreenQuad quad;
    SpriteStyle style;
    BtlColorVertex v[4];
    IpPanel *panel;
    Actor *unit;
    u32 color;
    f32 u;
    f32 at;
    f32 left;
    f32 step;
    f32 alpha;
    f32 stretch;
    s32 j;
    s32 i;
    s32 icon;

    njQuadTextureStart(1);
    for (panel = btlIpPanels, unit = btlUnits, i = 0; i < PARTY_UNITS; i++, panel++, unit++) {
        if (unit->life >= UNIT_DOWN && panel->mode >= PANEL_IN_ROW && panel->shown == 1) {
            njSetTexture(&btlFxTexList);
            if (unit->sheet.hp >= unit->sheet.maxHp) {
                if (!(btlFrameCount & 4)) {
                    njSetQuadTexture(4, 0xFF80FFB0);
                } else {
                    njSetQuadTexture(4, 0xFFA0F0E7);
                }
            } else if (unit->sheet.hp <= 0) {
                njSetQuadTexture(4, 0xFFA00000);
            } else if ((f32)unit->sheet.hp < (f32)unit->sheet.maxHp * 0.1f) {
                if (!(btlFrameCount & 0x10)) {
                    njSetQuadTexture(4, 0xFFF02000);
                } else {
                    njSetQuadTexture(4, 0xFFA00000);
                }
            } else if ((f32)unit->sheet.hp < (f32)unit->sheet.maxHp * 0.25f) {
                njSetQuadTexture(4, 0xFFF07008);
            } else if ((f32)unit->sheet.hp < (f32)unit->sheet.maxHp * 0.5f) {
                njSetQuadTexture(4, 0xFFFFE830);
            } else {
                njSetQuadTexture(4, 0xFFFFFFFF);
            }
            quad.x0 = panel->p.x + panel->shakeX + 140.0f;
            quad.y0 = (f32)(panel->p.y + panel->shakeY) + 0.0;
            BtlDrawNumber(unit->sheet.hp, -4, &quad, ipPanelHpDigits, 0.4f);
            njSetQuadTexture(6, 0xC0FFFFFF);
            u = (f32)((btlFrameCount << 2) & 0x1FF) * (1.0f / 256.0f);

            quad.u0 = u;
            quad.u1 = u - panel->hp;
            quad.v0 = 0.1171875f;
            quad.v1 = 0.03515625f;
            quad.x0 = panel->p.x + panel->shakeX + 52.0f + 88.0f;
            quad.x1 = quad.x0 - panel->hp * 88.0f;
            quad.y0 = panel->p.y + panel->shakeY + 27.5f;
            quad.y1 = quad.y0 - 4.0f;
            njDrawQuadTexture(&quad, 0.390625f);
            quad.u0 = u - 1.0f;
            quad.v0 = 0.4921875f;
            quad.v1 = 0.41015625f;
            quad.x0 = panel->p.x + panel->shakeX + 52.0f;
            njDrawQuadTexture(&quad, 0.390625f);

            quad.u0 = u;
            quad.u1 = u - panel->mp;
            quad.v0 = 0.2421875f;
            quad.v1 = 0.16015625f;
            quad.x0 = panel->p.x + panel->shakeX + 52.0f + 88.0f;
            quad.x1 = quad.x0 - panel->mp * 88.0f;
            quad.y0 = panel->p.y + panel->shakeY + 39.5f;
            quad.y1 = quad.y0 - 4.0f;
            njDrawQuadTexture(&quad, 0.390625f);
            quad.u0 = u - 1.0f;
            quad.v0 = 0.4921875f;
            quad.v1 = 0.41015625f;
            quad.x0 = panel->p.x + panel->shakeX + 52.0f;
            njDrawQuadTexture(&quad, 0.390625f);

            quad.u0 = u;
            quad.u1 = u - panel->sp;
            quad.v0 = 0.3671875f;
            quad.v1 = 0.28515625f;
            quad.x0 = panel->p.x + panel->shakeX + 52.0f + 88.0f;
            quad.x1 = quad.x0 - panel->sp * 88.0f;
            quad.y0 = panel->p.y + panel->shakeY + 51.5f;
            quad.y1 = quad.y0 - 4.0f;
            njDrawQuadTexture(&quad, 0.390625f);
            quad.u0 = u - 1.0f;
            quad.v0 = 0.4921875f;
            quad.v1 = 0.41015625f;
            quad.x0 = panel->p.x + panel->shakeX + 52.0f;
            njDrawQuadTexture(&quad, 0.390625f);

            njSetTexture(btlMenuTexList);
            njSetQuadTexture(i + 4, 0xFFFFFFFF);
            quad.u0 = quad.v0 = 0.0625f;
            quad.u1 = quad.v1 = 0.93359375f;
            quad.x0 = panel->p.x + panel->shakeX + 0.0f - 4.0f;
            quad.y0 = panel->p.y + panel->shakeY + 4.0f - 4.0f;
            quad.x1 = quad.x0 + 48.0f + 8.0f;
            quad.y1 = quad.y0 + 48.0f + 8.0f;
            njDrawQuadTexture(&quad, 0.3875969f);
            njSetTexture(btlMenuTextures);
            style.scaleX = style.scaleY = 1.0f;
            style.angle = 0;
            style.flags = 0;
            if ((OPTIONS_WORD & 0x1F000000) == AI_ON << 24 && unit->sheet.tactics != 0) {
                njSetQuadTexture(2, 0xFFFFFFFF);
                style.scaleX = style.scaleY = 0.5f;
                BtlSpriteDraw(&style, &menuTacticsSprites[unit->sheet.tactics],
                              panel->p.x + panel->shakeX + 80.0f, panel->p.y + panel->shakeY + 52.0f,
                              0.3875969f);
                style.scaleX = style.scaleY = 1.0f;
            }
            njSetQuadTexture(3, 0xFFFFFFFF);
            BtlSpriteDraw(&style, &btlCaptionGaugeLabels[0], panel->p.x + panel->shakeX + 56.0f,
                          panel->p.y + panel->shakeY + 8.0f, 0.3968254f);
            for (icon = 0; icon < 8; icon++) {
                if (panel->icons[icon].state != 0) {
                    style.scaleX = style.scaleY = panel->icons[icon].scale;
                    njSetQuadTexture(1, ALPHA(panel->icons[icon].alpha * 4278190080.0f) | 0xFFFFFF);
                    BtlSpriteDraw(&style, &btlStatusIconSprites[icon],
                                  panel->p.x + panel->shakeX + 12.0f + panel->icons[icon].x,
                                  panel->p.y + panel->shakeY + 72.0f -
                                      (panel->icons[icon].scale - 1.0f) * 8.0f,
                                  -1.0f / ((f32)icon * 0.02f + -2.52f));
                }
            }
            style.scaleX = style.scaleY = 1.0f;
            njSetTexture(&btlFxTexList);
            njSetQuadTexture(4, 0xFFFFFFFF);
            BtlSpriteDraw(&style, &btlCaptionGaugeLabels[3], panel->p.x + panel->shakeX + 52.0f,
                          panel->p.y + panel->shakeY + 27.5f, 0.393700778f);
            BtlSpriteDraw(&style, &btlCaptionGaugeLabels[3], panel->p.x + panel->shakeX + 52.0f,
                          panel->p.y + panel->shakeY + 39.5f, 0.393700778f);
            BtlSpriteDraw(&style, &btlCaptionGaugeLabels[3], panel->p.x + panel->shakeX + 52.0f,
                          panel->p.y + panel->shakeY + 51.5f, 0.393700778f);
        }
    }
    njQuadTextureEnd();
    if (btlRageDisabled != 0) {
        return;
    }
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 10);
    for (i = 0, panel = btlIpPanels, unit = btlUnits; i < PARTY_UNITS; i++, panel++, unit++) {
        if (unit->life >= UNIT_DOWN && panel->mode >= PANEL_IN_ROW && MEMBER(unit)->character == 3) {
            v[0].z = v[1].z = v[2].z = v[3].z = 0.3846154f;
            switch (btlRageGaugeView.state) {
            case RAGE_FILLS:
                for (j = 0; j < 2; j++) {
                    at = btlRageGaugeView.scroll + (f32)j * 4.0f;
                    if (8.0f < at) {
                        at -= 8.0f;
                    }
                    color = UtilHsvToRgb(
                        (s32)((0.9f - btlRageGaugeView.level * 0.8f + njSin(btlFrameCount << 8) * 0.1f) *
                                  45056.0f +
                              1024.0f),
                        1.0f, 0.75f);
                    v[2].color = v[3].color = color;
                    IpAuraEdge(&v[2], at, panel, btlRageGaugeView.level * 0.6f);
                    left = 3.0f;
                    do {
                        v[0] = v[2];
                        v[1] = v[3];
                        step = njFraction(at);
                        if (step == 0.0f) {
                            step = 1.0f;
                        }
                        if (left <= step) {
                            step = left;
                        }
                        at -= step;
                        left -= step;
                        if (at < 0.0f) {
                            at += 8.0f;
                        }
                        alpha = left / 3.0f;
                        v[2].color = (v[2].color & 0xFFFFFF) | ALPHA(alpha * 4278190080.0f);
                        v[3].color =
                            (v[3].color & 0xFFFFFF) | ALPHA(alpha * 4278190080.0f * alpha * alpha * alpha);
                        IpAuraEdge(&v[2], at, panel, btlRageGaugeView.level * 0.6f);
                        njDrawPolygon(v, 4, 1);
                    } while (0.0f < left);
                }
                break;
            case RAGE_BREAKS_OUT:
                stretch = btlRageGaugeView.level * btlRageGaugeView.level * 12.0f;
                v[1].color = v[3].color = 0xFFFFFF;
                v[0].color = v[2].color = 0xC0FFFF00;
                IpAuraEdge(&v[2], 7.0f, panel, stretch);
                for (j = 0; j < 8; j++) {
                    v[0] = v[2];
                    v[1] = v[3];
                    IpAuraEdge(&v[2], (f32)j, panel, stretch);
                    njDrawPolygon(v, 4, 1);
                }
                stretch = btlRageGaugeView.level * btlRageGaugeView.level * btlRageGaugeView.level *
                          btlRageGaugeView.level * 12.0f;
                IpAuraEdge(&v[2], 7.0f, panel, stretch);
                for (j = 0; j < 8; j++) {
                    v[0] = v[2];
                    v[1] = v[3];
                    IpAuraEdge(&v[2], (f32)j, panel, stretch);
                    njDrawPolygon(v, 4, 1);
                }
                break;
            case RAGE_RUNS:
            case RAGE_FADES:
                v[1].color = v[3].color = 0xFF0000;
                if (btlRageGaugeView.state == RAGE_RUNS) {
                    stretch = njSin((btlFrameCount & 0x7F) * 160);
                    stretch = (stretch + stretch) * btlRageGaugeView.level;
                    v[0].color = v[2].color =
                        (((0x80 - (btlFrameCount & 0x7F)) * 0x1FE0000) & 0xFF000000) + 0xFF0000;
                } else {
                    stretch = 1.0f - btlRageGaugeView.level;
                    stretch = stretch * stretch * 10.0f + 2.0f;
                    v[0].color = v[2].color = ALPHA(btlRageGaugeView.level * 4278190080.0f) + 0xFF0000;
                }
                IpAuraEdge(&v[2], 7.0f, panel, stretch);
                for (j = 0; j < 8; j++) {
                    v[0] = v[2];
                    v[1] = v[3];
                    IpAuraEdge(&v[2], (f32)j, panel, stretch);
                    njDrawPolygon(v, 4, 1);
                }
                if (btlRageGaugeView.state == RAGE_RUNS) {
                    stretch = njSin(((btlFrameCount + 0x30) & 0x7F) * 160);
                    stretch = (stretch + stretch) * btlRageGaugeView.level;
                    v[0].color = v[2].color =
                        (((0x80 - ((btlFrameCount + 0x30) & 0x7F)) * 0x1FE0000) & 0xFF000000) + 0xFF0000;
                } else {
                    stretch = 1.0f - btlRageGaugeView.level;
                    stretch = stretch * stretch * stretch * stretch * 8.0f + 1.0f;
                    v[0].color = v[2].color = ALPHA(btlRageGaugeView.level * 4278190080.0f) + 0xFF0000;
                }
                IpAuraEdge(&v[2], 7.0f, panel, stretch);
                for (j = 0; j < 8; j++) {
                    v[0] = v[2];
                    v[1] = v[3];
                    IpAuraEdge(&v[2], (f32)j, panel, stretch);
                    njDrawPolygon(v, 4, 1);
                }
                break;
            }
        }
    }
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 6);
}

/* a coordinate of the rim, between two of its nine corners */
#define RIM(row) ((ipAuraEdgeKeys[row][i] - ipAuraEdgeKeys[row][i - 1]) * place + ipAuraEdgeKeys[row][i - 1])

/* Sets two corners on the rim of a panel: one on it, the other out from there
 * by `stretch`. */
void IpAuraEdge(BtlColorVertex *out, f32 place, IpPanel *panel, f32 stretch) {
    s32 i;
    if (place < 1.0f) {
        i = 1;
    } else if (place < 2.0f) {
        i = 2;
    } else if (place < 3.0f) {
        i = 3;
    } else if (place < 4.0f) {
        i = 4;
    } else if (place < 5.0f) {
        i = 5;
    } else if (place < 6.0f) {
        i = 6;
    } else if (place < 7.0f) {
        i = 7;
    } else {
        i = 8;
    }
    if (place >= 8.0f) {
        place = 1.0f;
    } else {
        place = njFraction(place);
    }
    out[0].x = RIM(0);
    out[0].y = RIM(1);
    out[1].x = RIM(2);
    out[1].y = RIM(3);
    out[1].x = (out[1].x - out[0].x) * stretch + out[0].x;
    out[1].y = (out[1].y - out[0].y) * stretch + out[0].y;
    out[0].x += panel->p.x + panel->shakeX + 0.0f + 24.0f;
    out[0].y += panel->p.y + panel->shakeY + 4.0f + 24.0f;
    out[1].x += panel->p.x + panel->shakeX + 0.0f + 24.0f;
    out[1].y += panel->p.y + panel->shakeY + 4.0f + 24.0f;
}
