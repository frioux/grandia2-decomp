/* The twelve units of a battle each frame: their turns, motion events and drawing, and who acts. */
#include "common.h"
#include "slots.h"
#include "btl_hit.h"
#include "btl_tables.h"

/* a point of a weapon that leaves a trace: in which node, and where in it */
typedef struct {
    NJS_VECTOR offset;
    s32 node;
} TracePoint;

extern s32 btlFormationOverride;
extern s32 btlStartAdvantage;
extern u8 *PackEntry(void *pack, s32 index);
extern void *BtlChunkUnpackAlloc(u8 **stream);
extern void BtlPlaceUnits(void *formation);
extern void BattleFree(void *);
extern s32 btlUnitCryDelay[];
extern void FxTraceStopAll(s32);
extern void BtlHudReleaseHeld(void);
extern void MessageClose(void);
extern void PtclBtlDustSpawn(s32, s32, f32, f32);
extern void FxTraceStart(Actor *, s32, TracePoint *, s32, s32);
extern void FxTraceSetColorKind(s32, s32, s32);
extern void FxTraceSetPoint(s32, TracePoint *);
extern f32 btlStunStageRates[];
extern f32 btlSpeedStageRates[];
extern void (*btlUnitCallbacks[])(Actor *);
extern void BtlHudStatChangeShow(Actor *unit);
extern void BtlHudDamageNumSpawn(s32, void *, s32);
extern void FxAfterimageUpdate(Actor *);
extern void FxUnitUpdate(Actor *);
extern void FxUnitDraw(Actor *);
extern s32 EnvLightPickNearest(NJS_VECTOR *, Actor *);
extern void FxAfterimageDraw(Actor *);
extern void DrawViewSet(s32);
extern void BtlStartUpdate(void);
extern void BtlStartDraw(void);
extern void BtlResultDraw(void);
extern void EnvShadowDraw(void);
extern void BtlResultUpdate(void);

/* Puts the units on the marks of a formation from the pack: the one asked for,
 * one of a pair by who has the advantage, or the special battle's own. */
void BtlFormationLoad(void *pack) {
    u8 *entry;
    s32 id;
    void *data;

    if (btlFormationOverride > 0) {
        id = btlFormationOverride;
    } else if (gSpecialBattle == 0) {
        switch (btlStartAdvantage) {
        case 1:
            id = 0x2D;
            break;
        case 2:
            id = 0x2F;
            break;
        default:
            id = 0x2B;
            break;
        }
        if (RANDOM() < 0.5f) {
            id++;
        }
    } else {
        switch (gSpecialBattle) {
        case 12:
            id = 0x31;
            break;
        case 13:
            id = 0x32;
            break;
        case 1:
            id = 0x33;
            break;
        case 2:
        case 8:
            id = 0x34;
            break;
        case 3:
        case 6:
            id = 0x35;
            break;
        case 5:
            id = 0x36;
            break;
        case 7:
            id = 0x37;
            break;
        case 4:
        case 9:
            id = 0x38;
            break;
        default:
            id = 0x2B;
            break;
        }
    }
    entry = PackEntry(pack, id);
    data = BtlChunkUnpackAlloc(&entry);
    BtlPlaceUnits(data);
    BattleFree(data);
}

/* Sets how fast every unit's turn comes round. */
void BtlUnitsInit(void) {
    Actor *unit;
    Actor *other;
    s32 i;
    s32 n;
    s32 k;
    s32 j;

    btlAverageSpeed = 0.0f;
    n = 0;
    for (j = 0, other = btlUnits; j < 4; j++, other++) {
        if (other->life != UNIT_NONE) {
            n++;
            btlAverageSpeed += other->sheet.agility;
        }
    }
    btlAverageSpeed /= n;
    btlActingUnit = NO_UNIT;
    UnitHiddenNodesInit();
    for (i = 0, unit = btlUnits; i < 4; i++, unit++) {
        if (unit->life != UNIT_NONE) {
            if (MEMBER(unit)->start != NULL) {
                MEMBER(unit)->start(unit);
            }
            if (btlAbortStatus < 0) {
                return;
            }
            unit->rate = unit->sheet.agility / btlAverageSpeed;
            unit->rate /= btlPartyLeft * 60.0f + 240.0f;
        }
        btlUnitCryDelay[i] = 0;
    }
    for (; i < 12; i++, unit++) {
        if (unit->life != UNIT_NONE) {
            if (ENEMY(unit)->start != NULL) {
                ENEMY(unit)->start(unit);
            }
            if (btlAbortStatus < 0) {
                return;
            }
            unit->rate = unit->sheet.agility / btlAverageSpeed;
            unit->rate /= btlPartyLeft * 60.0f + 240.0f;
        }
    }
    btlPendingFocusUnit = -1;
    for (k = 11; k >= 0; k--) {
        btlHitStoredDamage[k] = 0;
    }
}

/* Puts a unit in a state (UNIT_...), from its beginning. */
void BtlUnitSetState(Actor *unit, s32 state) {
    unit->life = state;
    unit->step = 0;
    unit->state = 0;
    unit->drawState = 0;
    unit->draw = 0;
    if (unit->index < 4) {
        MEMBER(unit)->setState(unit, state);
    } else {
        ENEMY(unit)->setState(unit, state);
    }
    if (state != UNIT_IN_FIGHT) {
        BtlUnitPartDispClear(unit->index);
    }
    unit->flags &= ~2;
    FxTraceStopAll(unit->index);
}

/* The unit acts: the others stand still, but for those that fall. */
void BtlSchedActStart(Actor *unit) {
    s32 i;
    Actor *other;

    if (btlActingUnit == NO_UNIT) {
        unit->flags |= UNIT_ACTIVE;
        btlActingUnit = unit->index;
        BtlHudReleaseHeld();
        other = btlUnits;
        for (i = 11; i >= 0; i--) {
            if (other->sheet.hp <= 0 && other->life >= UNIT_DOWN) {
                other->flags |= UNIT_ACTIVE;
            }
            other++;
        }
    } else {
        unit->flags |= UNIT_ACTIVE;
    }
}

/* The unit has acted, and the next one in line may. */
void BtlSchedActFinish(s32 unit) {
    s32 i;

    if (btlActingUnit != unit) {
        return;
    }
    if (btlRageTimer == 1 && unit < 4 && ((MemberData *)btlUnits[unit].data)->character == 3 && btlUnits[unit].life == UNIT_WAIT) {
        BtlUnitSetState(&btlUnits[unit], UNIT_RAGE_ENDS);
        return;
    }
    btlActingUnit = NO_UNIT;
    for (i = 0; i < 12; i++) {
        btlUnits[i].flags &= ~UNIT_ACTIVE;
    }
    if (btlFlags & BTL_FREE_MOVES) {
        btlUnits[unit].sheet.mp = btlUnits[unit].sheet.maxMp;
        btlUnits[unit].sheet.sp = btlUnits[unit].sheet.maxSp;
    }
    MessageClose();
    if (btlPendingFocusUnit >= 0) {
        BtlSchedActStart(&btlUnits[btlPendingFocusUnit]);
        btlPendingFocusUnit = -1;
    }
}

/* Runs the events of a unit's motion up to its frame; the ones for the caller
   are listed at btlMotionEvents. Returns their number. */
s32 UnitMotionEventsRun(Actor *unit, s32 n) {
    TracePoint point[2];
    s16 *cmd = unit->events;
    s16 *start = cmd;
    s32 code;

    while (n < 4) {
        if (unit->events != NULL && *cmd < 0) {
            unit->events = NULL;
        }
        if (unit->events == NULL) {
            break;
        }
        if (*cmd <= unit->frame) {
            cmd++;
            code = *cmd;
            if (code >= 0x400) {
                switch (code) {
                case 0x400:
                    BtlUnitPartDispSet(unit, cmd[3], cmd[2]);
                    break;
                case 0x401:
                    if (cmd[2] == 0) {
                        unit->last = cmd[-1];
                        unit->nextEvents = start;
                    } else {
                        unit->end = cmd[-1];
                    }
                    break;
                case 0x402:
                    PtclBtlDustSpawn(0x80, 0, unit->position.x, unit->position.z);
                    break;
                case 0x403:
                    if (cmd[2] == 1) {
                        unit->flags |= 2;
                    } else {
                        unit->flags &= ~2u;
                    }
                    break;
                case 0x404:
                    switch (cmd[2]) {
                    case 0:
                        FxTraceStopAll(unit->index);
                        break;
                    case 1:
                        point[0].node = cmd[4];
                        point[1].node = cmd[5];
                        if (btlActingUnit != NO_UNIT || btlPhase != PHASE_FIGHT || gSpecialBattle >= 0x65) {
                            point[0].offset.x = point[0].offset.y = point[0].offset.z = point[1].offset.x = point[1].offset.y = point[1].offset.z = 0.0f;
                            FxTraceStart(unit, cmd[3], point, 8, 8);
                        } else {
                            FxTraceStart(unit, cmd[3], point, 8, 1);
                        }
                        if (unit->index < 4) {
                            if ((u32)(unit->life - UNIT_COMBO) < 2) {
                                if (unit->sheet.equip[0] > 0) {
                                    ItemEquipData *weapon = ITEM_EQUIP(unit->sheet.equip[0]);

                                    if (weapon->resistFire) {
                                        FxTraceSetColorKind(unit->index, cmd[3], 1);
                                    } else if (weapon->resistWind) {
                                        FxTraceSetColorKind(unit->index, cmd[3], 2);
                                    } else if (weapon->resistEarth) {
                                        FxTraceSetColorKind(unit->index, cmd[3], 3);
                                    } else if (weapon->resistThunder) {
                                        FxTraceSetColorKind(unit->index, cmd[3], 4);
                                    } else if (weapon->resistIce) {
                                        FxTraceSetColorKind(unit->index, cmd[3], 5);
                                    }
                                }
                            } else if (unit->life == UNIT_MOVE) {
                                PartyMove *move = &gPartyMoves[unit->command];

                                if (move->attackPower > 0) {
                                    FxTraceSetColorKind(unit->index, cmd[3], move->attackType + 1);
                                }
                            }
                        } else if (unit->life == UNIT_SKILL) {
                            if (unit->skill < 5) {
                                EnemySkill *skill = &ENEMY(unit)->skills[unit->skill];

                                if (skill->attackPower > 0) {
                                    FxTraceSetColorKind(unit->index, cmd[3], skill->attackType + 1);
                                }
                            }
                        }
                        break;
                    }
                    break;
                case 0x405:
                    point[0].node = cmd[2];
                    point[0].offset.x = cmd[3] * 0.1f;
                    point[0].offset.y = cmd[5] * 0.1f;
                    point[0].offset.z = cmd[4] * -0.1f;
                    FxTraceSetPoint(unit->index, point);
                    break;
                case 0x406:
                    FxTraceSetColorKind(unit->index, cmd[2], cmd[3]);
                    break;
                case 0x7FFF:
                    SePlay(cmd[2], &unit->position);
                    break;
                }
                cmd++;
            } else {
                cmd++;
                btlMotionEvents.values[n] = (s32)cmd;
                btlMotionEvents.keys[n] = code;
                n++;
            }
            cmd += *cmd + 1;
            unit->events = cmd;
        } else {
            break;
        }
    }
    btlMotionEvents.keys[n] = 0;
    return n;
}

/* a boost down by one */
static inline void BoostLose(UnitSheet *sheet, s32 which) {
    sheet->boosts[which]--;
    if (sheet->boosts[which] < -5) {
        sheet->boosts[which] = -5;
    } else if (sheet->boosts[which] > 5) {
        sheet->boosts[which] = 5;
    }
}

/* One frame of a unit: its way along the turn gauge, its ailments, its motion and
 * what its state does. */
void UnitTurnTick(Actor *unit) {
    UnitSheet *sheet;
    f32 goal;
    f32 place;
    f32 scale;
    f32 roll;
    s32 bits;
    s32 n;

    if (btlPhase == PHASE_FIGHT && btlActingUnit == NO_UNIT) {
        if (btlHitStoredDamage[unit->index] > 0) {
            btlHitStoredDamage[unit->index]--;
        } else if (unit->halted > 0) {
            unit->halted--;
        } else if (unit->delay > 0.0f) {
            unit->delay -= TURN_RATE(unit);
            if (unit->delay < 0.0f) {
                unit->delay = 0.0f;
            }
        } else {
            if (unit->turnPhase == TURN_PREPARING) {
                unit->charge -= unit->rate;
            } else {
                scale = 1.0f;
                if (btlRageTimer > 0 && MEMBER(unit)->character == 3) {
                    scale = 2.0f;
                }
                if (unit->sheet.status & AIL_PLAGUE) {
                    scale *= 0.5f;
                } else if (unit->sheet.status & (AIL_POISON | AIL_CONFUSION)) {
                    scale *= 0.75f;
                }
                unit->charge -= unit->rate * btlStunStageRates[unit->sheet.boosts[2] + 5] * scale;
            }
            if (unit->charge <= 0.0f) {
                unit->charge = 0.0f;
                unit->delayScale = 1.0f;
            }
        }
        sheet = &unit->sheet;
        if ((sheet->status & (AIL_POISON | AIL_PLAGUE)) && (unit->life >= UNIT_WAIT || (sheet->status & (AIL_SLEEP | AIL_PARALYSIS)))) {
            if (--sheet->poisonTimer <= 0) {
                sheet->poisonTimer = sheet->poisonPeriod;
                if (sheet->status & AIL_PLAGUE) {
                    roll = RANDOM();
                    if (!(sheet->status & (AIL_SLEEP | AIL_PARALYSIS))) {
                        UnitHitReaction(unit, unit->angle, 0.0f, 0);
                    }
                    if (roll < 0.2f) {
                        if (roll < 0.05f) {
                            bits = 1;
                        } else if (roll < 0.1f) {
                            bits = 2;
                        } else if (roll < 0.15f) {
                            bits = 4;
                        } else {
                            bits = 8;
                        }
                        switch (bits & ~sheet->locks) {
                        case 1:
                            BoostLose(sheet, 0);
                            BtlHudStatChangeShow(unit);
                            break;
                        case 2:
                            BoostLose(sheet, 1);
                            BtlHudStatChangeShow(unit);
                            break;
                        case 4:
                            BoostLose(sheet, 2);
                            BtlHudStatChangeShow(unit);
                            break;
                        case 8:
                            BoostLose(sheet, 3);
                            sheet->paceScale = btlSpeedStageRates[sheet->boosts[3] + 5];
                            BtlHudStatChangeShow(unit);
                            break;
                        default:
                            BtlUnitChangeHp(unit, (s32)((f32)sheet->maxHp * 0.05f), HP_SHOW_NUMBER);
                            break;
                        }
                    } else {
                        bits = 0;
                        if (roll < 0.25f) {
                            bits = AIL_SLEEP;
                        } else if (roll < 0.3f) {
                            bits = AIL_PARALYSIS;
                        } else if (roll < 0.35f) {
                            bits = AIL_CONFUSION;
                        } else if (roll < 0.4f) {
                            bits = AIL_MAGIC_BLOCK;
                        } else if (roll < 0.45f) {
                            bits = AIL_SKILL_BLOCK;
                        }
                        bits &= ~sheet->immunity;
                        if (bits == 0) {
                            BtlUnitChangeHp(unit, (s32)((f32)sheet->maxHp * 0.05f), HP_SHOW_NUMBER);
                        } else {
                            UnitStatusApply(unit, bits);
                        }
                    }
                } else {
                    BtlUnitChangeHp(unit, (s32)((f32)sheet->maxHp * 0.01f), HP_SHOW_NUMBER);
                }
            }
        }
        if (sheet->status & AIL_CONFUSION) {
            if (--sheet->confusionTimer <= 0) {
                sheet->status &= ~AIL_CONFUSION;
            }
        }
        if (btlUnitHpRegen[unit->index] > 0.0f) {
            if (--sheet->hpRegenTimer <= 0) {
                sheet->hpRegenTimer = sheet->hpRegenPeriod;
                BtlUnitChangeHp(unit, (s32)((f32)-sheet->maxHp * btlUnitHpRegen[unit->index]), HP_SHOW_NUMBER);
            }
        }
        if (btlUnitMpRegen[unit->index] > 0.0f) {
            if (--sheet->mpRegenTimer <= 0) {
                sheet->mpRegenTimer = sheet->mpRegenPeriod;
                sheet->mp += (s32)((f32)sheet->maxMp * btlUnitMpRegen[unit->index]);
                if (sheet->mp < 0) {
                    sheet->mp = 0;
                } else if (sheet->maxMp < sheet->mp) {
                    sheet->mp = sheet->maxMp;
                }
                BtlHudDamageNumSpawn((s32)((f32)sheet->maxMp * btlUnitMpRegen[unit->index]), &UnitPartPosition(unit->index, 1)->p, 2);
                SePlay(10, &unit->position);
            }
        }
    }
    if (unit->turnPhase == TURN_PUSHED) {
        place = unit->gaugePlace;
        if (place < 0.0f) {
            unit->gaugePlace = place + 4.0f;
            if (0.0f <= place + 4.0f) {
                unit->turnPhase = TURN_WAITING;
            }
        } else {
            place += 4.0f;
            unit->gaugePlace = place;
            if (364.0f <= place) {
                unit->gaugePlace = place - 428.0f;
            }
        }
    } else {
        switch (unit->turnPhase) {
        case TURN_WAITING:
            goal = 200.0f - (unit->charge + unit->delay) * 200.0f;
            break;
        case TURN_PREPARING:
            goal = 300.0f - unit->charge * 100.0f - unit->delay * 200.0f;
            break;
        }
        if (goal - unit->gaugePlace > 4.0f) {
            unit->gaugePlace += 4.0f;
        } else if (goal - unit->gaugePlace < -4.0f) {
            unit->gaugePlace -= 4.0f;
        } else {
            unit->gaugePlace = goal;
        }
    }
    if (btlActingUnit == NO_UNIT || (unit->flags & UNIT_ACTIVE)) {
        if (unit->beforeUpdate != NULL) {
            unit->beforeUpdate(unit);
        }
        n = 0;
        unit->frame += unit->speed;
        if (unit->end < unit->frame) {
            n = UnitMotionEventsRun(unit, 0);
            unit->frame = unit->last;
            unit->events = unit->nextEvents;
        }
        UnitMotionEventsRun(unit, n);
        unit->update(unit);
        unit->time++;
        if (unit->visible & UNIT_AFTERIMAGE) {
            FxAfterimageUpdate(unit);
        }
        if (unit->afterUpdate != NULL) {
            unit->afterUpdate(unit);
        }
    }
    if (btlUnitCallbacks[unit->index] != NULL) {
        btlUnitCallbacks[unit->index](unit);
    }
    FxUnitUpdate(unit);
}

/* Draws a unit: its model at its place, posed by its motions, lit by the lights
 * near it. A part of a larger enemy is drawn with that. */
void UnitDraw(Actor *unit) {
    f32 colour[4];
    NJS_OBJECT *model;
    if (unit->beforeDraw != NULL) {
        unit->beforeDraw(unit);
    }
    if (unit->drawState != NULL) {
        unit->drawState(unit);
    }
    if ((unit->visible & UNIT_SHOWN) && (unit->fade > 0.0f)) {
        FxUnitDraw(unit);
        if (unit->owner != 0) {
            return;
        }
        if (unit->fade < 1.0f) {
            njControl3D(0x920);
            njSetConstantAttr(0xFFFFFFFF, 0x800);
            colour[1] = colour[2] = colour[3] = 0.0f;
            colour[0] = unit->fade - 1.0f;
            njSetConstantMaterial(colour);
        }
        BtlUnitPartDispToggle(unit->index);
        njSetTexture(unit->texture);
        model = unit->model;
        model->pos.x = unit->position.x + unit->shake.x;
        model->ang[0] = unit->angleX;
        model->pos.y = unit->position.y + unit->shake.y;
        model->ang[1] = unit->angle;
        model->pos.z = unit->position.z + unit->shake.z;
        model->ang[2] = unit->angleZ;
        model->scl.x = unit->scale[0];
        model->scl.y = unit->scale[1];
        model->scl.z = unit->scale[2];
        if (modelNodeHook.top >= 0) {
            ((void (*)(s32, f32))*(s32 *)njSetCnkMotionSlot)(unit->motion, unit->frame);
            if (!EnvLightPickNearest(&unit->position, unit)) {
                ModelDrawHooked(unit->model);
                if ((btlUnitBlend[unit->index] > 0.0f) || (unit->visible & UNIT_STAYS_LIT)) {
                    DrawViewSet(0);
                }
            } else {
                ModelMultiDrawHooked(unit->model);
            }
            modelNodeHook.top = -1;
        } else {
            if (!EnvLightPickNearest(&unit->position, unit)) {
                if (unit->shape == NULL) {
                    njCnkEasyDrawMotion(unit->model, unit->motion, unit->frame);
                } else {
                    ((void (*)(NJS_OBJECT *, s32, s32, f32))*(s32 *)njCnkEasyDrawShapeMotionSlot)(unit->model, unit->motion, unit->shape, unit->frame);
                }
                if ((btlUnitBlend[unit->index] > 0.0f) || (unit->visible & UNIT_STAYS_LIT)) {
                    DrawViewSet(0);
                }
            } else {
                if (unit->shape == NULL) {
                    njCnkEasyMultiDrawMotion(unit->model, unit->motion, unit->frame);
                } else {
                    ((void (*)(NJS_OBJECT *, s32, s32, f32))*(s32 *)njCnkEasyMultiDrawShapeMotionSlot)(unit->model, unit->motion, unit->shape, unit->frame);
                }
            }
        }
        if (unit->visible & UNIT_AFTERIMAGE) {
            FxAfterimageDraw(unit);
        }
        colour[0] = colour[1] = colour[2] = colour[3] = 1.0f;
        njSetConstantMaterial(colour);
        njControl3D(0x100);
        BtlUnitPartDispToggle(unit->index);
    }
    if (unit->afterDraw != NULL) {
        unit->afterDraw(unit);
    }
    if (unit->draw != NULL) {
        unit->draw(unit);
    }
}

/* A frame of the battle: the opening or the result, and the units. */
void BtlUpdate(void) {
    s32 i;
    s32 j;
    f32 *blend;
    Actor *unit;

    switch (btlPhase) {
    case PHASE_START:
        BtlStartUpdate();
        break;
    case PHASE_RESULT:
        BtlResultUpdate();
        break;
    }
    blend = btlUnitBlend;
    for (j = 11; j >= 0; j--) {
        *blend++ = 0.0f;
    }
    unit = btlUnits;
    for (i = 11; i >= 0; i--) {
        unit->light[0] = unit->light[1] = unit->light[2] = unit->light[3] = 0.0f;
        unit++;
    }
    unit = btlUnits;
    for (i = 0; i < 12; i++) {
        if (unit->life >= UNIT_DOWN) {
            UnitTurnTick(unit);
        }
        unit++;
    }
    if (btlChar3Gauge.cooldown >= 2 && btlPhase == PHASE_FIGHT && btlActingUnit == i) {
        btlChar3Gauge.cooldown--;
    }
}

/* Draws the opening or the result, the shadows and the units. */
void BtlDraw(void) {
    s32 i;
    Actor *unit;

    switch (btlPhase) {
    case 0:
        return;
    case PHASE_START:
        BtlStartDraw();
        break;
    case PHASE_RESULT:
        BtlResultDraw();
        break;
    }
    njControl3D(0x2500);
    EnvShadowDraw();
    for (i = 11, unit = btlUnits; i >= 0; i--, unit++) {
        if (unit->life >= UNIT_DOWN) {
            UnitDraw(unit);
        }
    }
    njControl3D(0x100);
}
