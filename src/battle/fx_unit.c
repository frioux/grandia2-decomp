/* What is shown at each unit during the fight: the rings and motes of one that
 * prepares its action, the icons of its ailments, the label of a move that came
 * to nothing, and the mark of damage still to come. */
#include "common.h"
#include "slots.h"
#include "btl_draw.h"
#include "btl_files.h"
#include "btl_fx.h"
#include "btl_sound.h"
#include "btl_tables.h"
#include "btl_unit.h"

/* CastAura.kind */
#define AURA_RING 1         /* what everyone has */
#define AURA_MOTES 3        /* an enemy about to use a skill that takes magic */

#define AURA_ENDS 0x100     /* CastAura.step: stop at the end of this round */
#define CAST_MOTES 32
#define FAIL_LABEL_END 113
#define STATUS_ICONS 8      /* 0 is not used */

typedef struct {
    f32 size;               /* 0: none */
    NJS_VECTOR p;
    f32 rise;               /* +0x10 */
} CastMote;

typedef struct {
    s32 kind;               /* AURA_..., 0 none */
    s32 step;               /* motes: the next one, or CAST_MOTES when it ends */
    f32 time;
    CastMote *motes;        /* +0xC */
} CastAura;

typedef struct {
    s32 state;              /* 1 shown, -1 on its way out, 0 none */
    f32 alpha;
    f32 height;             /* +0x8: over the unit's head */
    f32 scale;
} StatusIcon;

typedef struct {
    s32 time;               /* -1: none */
    s32 picture;            /* 3 for nothing */
} FailLabel;

typedef struct {
    f32 fade;               /* 0: none */
    f32 flash;              /* 2.5 to 0: grows, stays, bursts */
    f32 life[2];            /* +0x8: of the two pictures that take turns */
    s32 picture[2];         /* +0x10 */
    s32 angle[2];           /* +0x18 */
} DamageMark;

extern CastAura fxCastAuras[BATTLE_UNITS];
extern StatusIcon fxCastAuraRows[BATTLE_UNITS][STATUS_ICONS];
extern f32 fxStatusIconAlpha[BATTLE_UNITS];
extern FailLabel fxFailLabels[BATTLE_UNITS];
extern DamageMark fxStoredDamageMarks[BATTLE_UNITS];

extern void *btlMenuTextures;
extern SpriteFrame fxCastAuraFrame; /* a streak of the ring */
extern SpriteFrame fxCastMoteSprite[];
extern SpriteFrame btlStatusIconSprites[];
extern SpriteFrame fxFailLabelSprites[];
extern SpriteFrame fxStoredDamageMarkSprite[];

extern f32 BtlUnitTop(s32 unit);

#define USES_MAGIC(unit) ((unit)->index >= PARTY_UNITS && (ENEMY(unit)->skills + (unit)->skill)->cost > 0)

void FxUnitInit(void) {
    StatusIcon *icon;
    FailLabel *label;
    DamageMark *mark;
    s32 i;
    s32 j;

    for (i = 0; i < BATTLE_UNITS; i++) {
        fxCastAuras[i].kind = 0;
        fxCastAuras[i].motes = NULL;
    }
    for (j = 0, icon = fxCastAuraRows[0]; j < BATTLE_UNITS; j++) {
        (icon++)->state = 0;
        (icon++)->state = 0;
        (icon++)->state = 0;
        (icon++)->state = 0;
        (icon++)->state = 0;
        (icon++)->state = 0;
        (icon++)->state = 0;
        (icon++)->state = 0;
    }
    for (i = 0; i < BATTLE_UNITS; i++) {
        fxStatusIconAlpha[i] = 1.0f;
    }
    for (i = 0, label = fxFailLabels; i < BATTLE_UNITS; i++, label++) {
        label->time = -1;
    }
    for (i = 0, mark = fxStoredDamageMarks; i < BATTLE_UNITS; i++, mark++) {
        mark->fade = 0.0f;
    }
}

void FxCastAuraStart(Actor *unit) {
    CastAura *aura = &fxCastAuras[unit->index];
    CastMote *mote;
    s32 i;

    if (aura->kind != 0) {
        if (aura->kind == (USES_MAGIC(unit) ? AURA_MOTES : AURA_RING)) {
            return;
        }
    }
    aura->step = 0;
    if (aura->motes != NULL) {
        BattleFree(aura->motes);
        aura->motes = NULL;
    }
    if (USES_MAGIC(unit)) {
        aura->kind = AURA_MOTES;
        aura->motes = BattleAlloc(CAST_MOTES * sizeof(CastMote));
        for (i = 0, mote = aura->motes; i < CAST_MOTES; i++, mote++) {
            mote->size = 0.0f;
        }
        aura->time = 0.0f;
    } else {
        aura->kind = AURA_RING;
    }
}

void FxCastRingUpdate(Actor *unit) {
    CastAura *aura = &fxCastAuras[unit->index];

    switch (aura->step & 0xFF) {
    case 0:
        aura->time = 0.0f;
        aura->step++;
    case 1:
        if (unit->charge > 0.5f) {
            aura->time += 1.0f / 64.0f;
        } else {
            aura->time += 1.0f / 40.0f;
        }
        if (aura->time > 1.0f) {
            if (aura->step >= AURA_ENDS) {
                aura->kind = 0;
            } else {
                aura->time -= 1.0f;
            }
        }
        break;
    }
    if (unit->turnPhase >= TURN_PREPARING && unit->charge != 0.0f && btlPhase == PHASE_FIGHT) {
        return;
    }
    aura->step |= AURA_ENDS;
}

/* Draws two rings of seven streaks that shrink towards the unit. */
void FxCastAuraDraw(Actor *unit) {
    CastAura *aura = &fxCastAuras[unit->index];
    SpriteStyle style;
    PartSphere *center;
    f32 inner;
    f32 part;
    f32 time;
    s32 i;

    if (unit->fade <= 0.0f) {
        return;
    }
    if (aura->time < 0.2f) {
        return;
    }
    njFogDisable();
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 10);
    njSetTexture(&btlFxTexList);
    njQuadTextureStart(1);
    time = aura->time;
    if (time < 0.4f) {
        njSetQuadTexture(0x11, ALPHA((time - 0.2f) * 5.0f * (unit->fade * 4278190080.0f)) | 0xFFFFFF);
    } else if (time > 0.8f) {
        njSetQuadTexture(0x11, ALPHA(unit->fade * 4278190080.0f * ((1.0f - time) * 5.0f)) | 0xFFFFFF);
    } else {
        njSetQuadTexture(0x11, ALPHA(unit->fade * 4278190080.0f) | 0xFFFFFF);
    }
    center = UnitPartPosition(unit->index, 1);
    style.flags = 0;
    style.scaleX = style.scaleY = 1.0f;
    if (unit->index < PARTY_UNITS) {
        fxCastAuraFrame.u0 = 0.0f;
        fxCastAuraFrame.u1 = 127.0f / 256.0f;
    } else {
        fxCastAuraFrame.u0 = 0.5f;
        fxCastAuraFrame.u1 = 255.0f / 256.0f;
    }
    time = aura->time;
    if (time < 0.9f) {
        part = time * (1.0f / 0.9f);
        inner = (unit->radius * 0.5f + 150.0f) * (1.0f - part * part * part) + 20.0f;
    } else {
        inner = (1.0f - njSin((s32)((time - 0.9f) * 10.0f * 16384.0f))) * 20.0f;
    }
    if (aura->time < 0.85f) {
        fxCastAuraFrame.height = unit->radius * 0.5f + 150.0f + 20.0f - inner;
    } else {
        fxCastAuraFrame.height =
            (unit->radius * 0.5f + 150.0f + 20.0f - inner) * njCos((s32)((aura->time - 0.85f) * 2.0f * 16384.0f));
    }
    style.angle = 0;
    fxCastAuraFrame.originY = fxCastAuraFrame.height + inner + unit->radius * 0.2f;
    for (i = 0; i < 7; i++) {
        BtlSpriteDraw3d(&style, &fxCastAuraFrame, center->p.x, center->p.y, center->p.z, 0.0f);
        style.angle += 0x10000 / 7;
    }
    style.angle = 0x10000 / 14;
    fxCastAuraFrame.height *= 0.7f;
    fxCastAuraFrame.originY = fxCastAuraFrame.height + inner + unit->radius * 0.2f;
    for (i = 0; i < 7; i++) {
        BtlSpriteDraw3d(&style, &fxCastAuraFrame, center->p.x, center->p.y, center->p.z, 0.0f);
        style.angle += 0x10000 / 7;
    }
    njQuadTextureEnd();
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 6);
    njFogEnable();
}

/* Lets motes rise around the unit, more often the longer it has to wait. */
void FxCastMotesUpdate(Actor *unit) {
    CastAura *aura = &fxCastAuras[unit->index];
    CastMote *mote;
    CastMote *other;
    f32 reach;
    s32 angle;
    s32 i;

    if (aura->step < CAST_MOTES) {
        if (unit->charge * 12.0f + 4.0f <= aura->time) {
            mote = &aura->motes[aura->step];
            reach = unit->radius * RANDOM();
            angle = RANDOM() * 65536.0f;
            mote->size = RANDOM() * 0.5f + 0.5f;
            mote->p.x = unit->position.x + njSin(angle) * reach;
            mote->p.y = unit->position.y;
            mote->p.z = unit->position.z + njCos(angle) * reach;
            mote->rise = 0.0f;
            if (++aura->step >= CAST_MOTES) {
                aura->step = 0;
            }
            aura->time = 0.0f;
        }
        if (unit->turnPhase < TURN_PREPARING || unit->charge == 0.0f || btlPhase != PHASE_FIGHT) {
            aura->time = 0.0f;
            aura->step = CAST_MOTES;
        }
    } else if (aura->time > 128.0f) {
        BattleFree(aura->motes);
        aura->motes = NULL;
        aura->kind = 0;
        return;
    }
    for (i = 0, other = aura->motes; i < CAST_MOTES; i++, other++) {
        if (other->size < 0.0f) {
            continue;
        }
        other->rise += 2.5f;
        if (other->rise > 320.0f) {
            other->size = 0.0f;
        }
    }
    aura->time += 1.0f;
}

void FxCastMotesDraw(Actor *unit) {
    CastAura *aura = &fxCastAuras[unit->index];
    SpriteStyle style;
    CastMote *mote;
    s32 i;

    njFogDisable();
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 10);
    njSetTexture(&btlFxTexList);
    njQuadTextureStart(1);
    njSetQuadTexture(7, ALPHA(unit->fade * 4278190080.0f) | 0xFFFFFF);
    style.angle = 0;
    style.flags = 0;
    for (i = 0, mote = aura->motes; i < CAST_MOTES; i++, mote++) {
        if (mote->size <= 0.0f) {
            continue;
        }
        if (mote->rise > 120.0f) {
            style.scaleX = style.scaleY = mote->size * (320.0f - mote->rise) * (1.0f / 200.0f);
        } else {
            style.scaleX = style.scaleY = mote->size;
        }
        BtlSpriteDraw3d(&style, fxCastMoteSprite, mote->p.x, mote->p.y + mote->rise, mote->p.z, 0.0f);
    }
    njQuadTextureEnd();
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 6);
    njFogEnable();
}

void FxStatusIconSetActive(StatusIcon *icon, s32 on) {
    if (on != 0) {
        if (icon->state <= 0) {
            icon->state = 1;
            icon->alpha = 0.0f;
            icon->height = -192.0f;
            icon->scale = 1.0f;
        }
    } else if (icon->state > 0) {
        icon->state = -1;
    }
}

/* Moves an icon towards its place in the stack, or grows and fades one that goes. */
void FxStatusIconMove(StatusIcon *icon, f32 target) {
    f32 way;

    if (icon->state > 0) {
        if (icon->alpha < 1.0f) {
            icon->alpha += 1.0f / 64.0f;
            if (icon->alpha > 1.0f) {
                icon->alpha = 1.0f;
            }
        }
        way = icon->height - target;
        if (fabsf(way) < 0.5f) {
            icon->height = target;
            return;
        }
        way *= 0.125f;
        if (fabsf(way) < 0.5f) {
            way = way > 0.0f ? 0.5f : -0.5f;
        }
        icon->height -= way;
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

/* Shows the icons of what ails a unit and stacks them: poison and plague share
 * a place, and so do sleep and paralysis. */
void FxStatusIconsUpdate(Actor *unit) {
    s32 status = unit->sheet.status;
    f32 height = 0.0f;

    FxStatusIconSetActive(&fxCastAuraRows[unit->index][1], status & AIL_POISON);
    FxStatusIconSetActive(&fxCastAuraRows[unit->index][2], status & AIL_PLAGUE);
    FxStatusIconSetActive(&fxCastAuraRows[unit->index][3], status & AIL_SLEEP);
    FxStatusIconSetActive(&fxCastAuraRows[unit->index][4], status & AIL_PARALYSIS);
    FxStatusIconSetActive(&fxCastAuraRows[unit->index][5], status & AIL_CONFUSION);
    FxStatusIconSetActive(&fxCastAuraRows[unit->index][6], status & AIL_MAGIC_BLOCK);
    FxStatusIconSetActive(&fxCastAuraRows[unit->index][7], status & AIL_SKILL_BLOCK);
    FxStatusIconMove(&fxCastAuraRows[unit->index][1], height);
    FxStatusIconMove(&fxCastAuraRows[unit->index][2], height);
    if (fxCastAuraRows[unit->index][1].state > 0 || fxCastAuraRows[unit->index][2].state > 0) {
        height = 40.0f;
    }
    FxStatusIconMove(&fxCastAuraRows[unit->index][3], height);
    FxStatusIconMove(&fxCastAuraRows[unit->index][4], height);
    if (fxCastAuraRows[unit->index][3].state > 0 || fxCastAuraRows[unit->index][4].state > 0) {
        height += 40.0f;
    }
    FxStatusIconMove(&fxCastAuraRows[unit->index][5], height);
    if (fxCastAuraRows[unit->index][5].state > 0) {
        height += 40.0f;
    }
    FxStatusIconMove(&fxCastAuraRows[unit->index][6], height);
    if (fxCastAuraRows[unit->index][6].state > 0) {
        height += 40.0f;
    }
    FxStatusIconMove(&fxCastAuraRows[unit->index][7], height);
    if (fxCastAuraRows[unit->index][7].state > 0) {
        height += 40.0f;
    }
}

void FxStatusIconsDraw(Actor *unit) {
    SpriteStyle style;
    StatusIcon *icon;
    s32 i;
    f32 top;

    if (unit->fade <= 0.0f) {
        return;
    }
    if (fxStatusIconAlpha[unit->index] <= 0.0f) {
        return;
    }
    njQuadTextureStart(1);
    njSetTexture(btlMenuTextures);
    njSetQuadTexture(1, 0xFFFFFFFF);
    style.angle = 0;
    style.flags = 0;
    icon = &fxCastAuraRows[unit->index][1];
    top = BtlUnitTop(unit->index);
    for (i = 1; i < STATUS_ICONS; i++, icon++) {
        if (icon->state != 0) {
            style.scaleX = style.scaleY = icon->scale + icon->scale;
            njSetQuadTexture(1, ALPHA(icon->alpha * 4278190080.0f * unit->fade * fxStatusIconAlpha[unit->index]) | 0xFFFFFF);
            BtlSpriteDraw3d(&style, &btlStatusIconSprites[i], unit->position.x,
                            top + icon->height + njSin((btlFrameCount << 10) - i * 0x3000) * 8.0f, unit->position.z, 0.0f);
        }
    }
    njQuadTextureEnd();
}

/* The unit's move came to nothing: the label over it, and it waits again for
 * the given part of the gauge. */
void FxFailLabelShow(Actor *unit, f32 charge) {
    fxFailLabels[unit->index].time = 0;
    SePlay(0x12, &unit->position);
    unit->charge = charge;
    unit->turnPhase = TURN_PUSHED;
    unit->goal = unit->position;
    BtlUnitSetState(unit, UNIT_WAIT);
}

/* The label blinks three times: three pictures, then nothing. */
void FxFailLabelUpdate(Actor *unit) {
    FailLabel *label = &fxFailLabels[unit->index];
    s32 time = label->time;

    if (time < 0) {
        return;
    }
    if (time == 0 || time == 44 || time == 88) {
        label->picture = 0;
    } else if (time == 8 || time == 52 || time == 96) {
        label->picture = 1;
    } else if (time == 16 || time == 60 || time == 104) {
        label->picture = 2;
    } else if (time == 24 || time == 68) {
        label->picture = 3;
    }
    if (++label->time >= FAIL_LABEL_END) {
        label->time = -1;
    }
}

void FxFailLabelDraw(Actor *unit) {
    SpriteStyle style;
    FailLabel *label = &fxFailLabels[unit->index];
    f32 height;
    SpriteFrame *frame;

    if (label->time < 0 || label->picture >= 3) {
        return;
    }
    njSetTexture(&btlFxTexList);
    njQuadTextureStart(1);
    style.flags = SPRITE_DEPTH;
    style.angle = 0;
    style.scaleX = style.scaleY = 1.0f;
    njSetQuadTexture(4, ALPHA(unit->fade * 4278190080.0f) | 0xFFFFFF);
    frame = &fxFailLabelSprites[label->picture];
    height = BtlUnitTop(unit->index);
    height += UnitPartPosition(unit->index, 1)->p.y;
    BtlSpriteDraw3d(&style, frame, unit->position.x, height * 0.5f, unit->position.z, 0.29411763f);
    njQuadTextureEnd();
}

/* The damage that was put off is dealt. */
void FxStoredDamageMarkBurst(Actor *unit) {
    DamageMark *mark = &fxStoredDamageMarks[unit->index];

    mark->flash = 1.5f;
}

/* Shows the mark as long as there is damage put off (btlHitStoredDamage). */
void FxStoredDamageMarkUpdate(Actor *unit) {
    DamageMark *mark = &fxStoredDamageMarks[unit->index];
    s32 i;

    if (mark->fade <= 0.0f) {
        if (btlHitStoredDamage[unit->index] <= 0) {
            return;
        }
        mark->fade = 1.0f;
        mark->flash = 2.5f;
        mark->life[0] = mark->life[1] = 0.0f;
    }
    if (btlHitStoredDamage[unit->index] <= 0) {
        mark->fade -= 1.0f / 32.0f;
    }
    if (mark->flash > 0.0f) {
        mark->flash -= 1.0f / 32.0f;
    }
    if (mark->flash <= 1.5f) {
        for (i = 0; i < 2; i++) {
            if (mark->life[i] <= 0.0f) {
                if (RANDOM() <= 1.5f - 2.0f * mark->life[i == 0]) {
                    mark->picture[i] = i;
                    mark->life[i] = 4.0f / 3.0f;
                    mark->angle[i] = RANDOM() * 65536.0f;
                }
            } else {
                mark->life[i] -= 1.0f / 24.0f;
            }
        }
    }
}

void FxStoredDamageMarkDraw(Actor *unit) {
    DamageMark *mark = &fxStoredDamageMarks[unit->index];
    SpriteStyle style;
    SpriteStyle flash;
    PartSphere *center;
    PartSphere *at;
    s32 i;

    if (mark->fade <= 0.0f) {
        return;
    }
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 10);
    njFogDisable();
    njSetTexture(&btlFxTexList);
    njQuadTextureStart(1);
    njSetQuadTexture(0, 0);
    center = UnitPartPosition(unit->index, 1);
    style.flags = SPRITE_DEPTH;
    style.scaleX = style.scaleY = unit->radius * 0.01f;
    for (i = 0; i < 2; i++) {
        if (mark->life[i] > 0.0f) {
            style.angle = mark->angle[i];
            if (mark->life[i] >= 1.0f) {
                njSetQuadTexture(mark->picture[i] + 0xF, ALPHA(unit->fade * 4278190080.0f * mark->fade) | 0xFFFFFF);
            } else {
                njSetQuadTexture(mark->picture[i] + 0xF, ALPHA(unit->fade * 4278190080.0f * mark->fade * mark->life[i]) | 0xFFFFFF);
            }
            BtlSpriteDraw3d(&style, fxStoredDamageMarkSprite, center->p.x, center->p.y, center->p.z, 0.29585797f);
        }
    }
    njQuadTextureEnd();
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 6);
    njFogEnable();
    if (mark->flash > 0.0f) {
        at = UnitPartPosition(unit->index, 1);
        njQuadTextureStart(1);
        flash.flags = SPRITE_DEPTH;
        flash.angle = 0;
        if (mark->flash > 1.5f) {
            flash.scaleX = flash.scaleY = unit->radius * 0.01f + njSin((s32)((mark->flash - 1.5f) * 16384.0f));
            njSetQuadTexture(0xE, ALPHA(unit->fade * 4278190080.0f * mark->fade * (2.5f - mark->flash)) | 0xFFFFFF);
        } else if (mark->flash >= 1.0f) {
            flash.scaleX = flash.scaleY = unit->radius * 0.01f;
            njSetQuadTexture(0xE, ALPHA(unit->fade * 4278190080.0f * mark->fade) | 0xFFFFFF);
        } else {
            flash.scaleX = flash.scaleY = unit->radius * 0.01f + (1.0f - mark->flash) * 0.5f;
            njSetQuadTexture(0xE, ALPHA(unit->fade * 4278190080.0f * mark->fade * mark->flash) | 0xFFFFFF);
        }
        BtlSpriteDraw3d(&flash, fxStoredDamageMarkSprite, at->p.x, at->p.y, at->p.z, 0.29411763f);
        njQuadTextureEnd();
    }
}

void FxUnitUpdate(Actor *unit) {
    if (fxCastAuras[unit->index].kind > 0) {
        switch (fxCastAuras[unit->index].kind) {
        case AURA_RING:
            FxCastRingUpdate(unit);
            break;
        case AURA_MOTES:
            FxCastMotesUpdate(unit);
            break;
        }
    }
    FxStatusIconsUpdate(unit);
    FxFailLabelUpdate(unit);
    FxStoredDamageMarkUpdate(unit);
}

void FxUnitDraw(Actor *unit) {
    if (btlPhase != PHASE_FIGHT) {
        return;
    }
    if (fxCastAuras[unit->index].kind > 0) {
        switch (fxCastAuras[unit->index].kind) {
        case AURA_RING:
            FxCastAuraDraw(unit);
            break;
        case AURA_MOTES:
            FxCastMotesDraw(unit);
            break;
        }
    }
    FxStatusIconsDraw(unit);
    FxFailLabelDraw(unit);
    FxStoredDamageMarkDraw(unit);
}
