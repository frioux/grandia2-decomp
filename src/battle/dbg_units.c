#include "common.h"
#include "slots.h"
#include "btl_dbg.h"
#include "btl_camera.h"
#include "btl_actor.h"
#include "btl_unit.h"

#define PRINT ((s32 (*)(s32, const char *, ...))*(s32 *)njPrintSlot)
#define VPRINT njPrint

void DbgBtlCharMenu(void) {
    switch (btlFlags & 0xFFF0) {
        case DBG_CHAR_WORK:
            DbgBtlCharWorkPage();
            return;
        case DBG_CHAR_PARAM:
            DbgBtlCharParamPage();
            return;
        case DBG_CHAR_SKILL:
            DbgBtlParTestPage();
            return;
    }
    DBG_MOVE_CURSOR(3)
    if (btlPads[1].pressed & PAD_A) {
        switch (btlDebugCursor) {
            case 0:
                DBG_OPEN_PAGE(DBG_CHAR_WORK);
                break;
            case 1:
                DBG_OPEN_PAGE(DBG_CHAR_PARAM);
                break;
            case 2:
                DBG_OPEN_PAGE(DBG_CHAR_SKILL);
                break;
        }
    }
    njPrint(AT(1, 7), STR_00166B00);
    DbgBtlPrintCursor(1, btlDebugCursor + 9);
    njPrint(AT(3, 9), STR_00166B10);
    njPrint(AT(3, 10), STR_00166B20);
    njPrint(AT(3, 11), STR_00166B30);
}


#define STICK_ANGLE ((s32)(atan2f(btlPads[1].stickY, btlPads[1].stickX) * 65536.0 / 6.283184))
#define STICK_LENGTH njSqrt(btlPads[1].stickY * btlPads[1].stickY + btlPads[1].stickX * btlPads[1].stickX)

/* The debug menu's page for moving the units about. */
void DbgBtlCharWorkPage(void) {
    Actor *unit;
    f32 step;
    f32 sine;
    f32 cosine;

    unit = &btlUnits[btlDebugUnit];
    if (btlPads[1].held & PAD_Y) {
        sine = njSin(STICK_ANGLE - btlCameraShot.yaw);
        cosine = njCos(STICK_ANGLE - btlCameraShot.yaw);
        unit->position.x -= STICK_LENGTH * cosine * 0.0625f;
        unit->position.z -= STICK_LENGTH * sine * 0.0625f;
    }
    DBG_MOVE_CURSOR(5) else if (btlPads[1].pressed & (PAD_LEFT | PAD_RIGHT)) {
        DBG_STEP(step)
        switch (btlDebugCursor) {
        case 0:
            if (step < 0.0f) {
                if (--btlDebugUnit < 0) {
                    btlDebugUnit = 11;
                }
            } else {
                if (++btlDebugUnit >= 12) {
                    btlDebugUnit = 0;
                }
            }
            unit = &btlUnits[btlDebugUnit];
            break;
        case 1:
            unit->position.x += step * 10.0f;
            break;
        case 2:
            unit->position.y += step * 10.0f;
            break;
        case 3:
            unit->position.z += step * 10.0f;
            break;
        case 4:
            unit->radius += step * 10.0f;
            break;
        }
    }
    njPrint(AT(1, 7), STR_00166B40);
    DbgBtlPrintCursor(1, btlDebugCursor + 9);
    njPrint(AT(3, 9), STR_00166B50, btlDebugUnit);
    njPrint(AT(3, 10), STR_00166B60, unit->position.x);
    njPrint(AT(3, 11), STR_00166B70, unit->position.y);
    njPrint(AT(3, 12), STR_00166B80, unit->position.z);
    njPrint(AT(3, 13), STR_00166B90, unit->radius);
    njPrint(AT(3, 15), STR_00166BA0, unit->life);
    njPrint(AT(3, 16), STR_00166BB0, unit->skill);
    njPrint(AT(3, 17), STR_00166BC0, unit->state, unit->step);
    njPrint(AT(23, 17), STR_00166BD8, unit->flags);
    njPrint(AT(3, 18), STR_00166BE8, unit->turnPhase, unit->charge, unit->delay, unit->halted);
    njPrint(AT(3, 19), STR_00166C10, unit->target);
    njPrint(AT(23, 19), STR_00166C20, btlActingUnit);
}

extern s32 dbgAiActionSet;
extern s32 dbgAiSkill;


/* Up and down move the cursor over LAST + 1 lines. */

/* The debug menu's pages for a unit's numbers. */
void DbgBtlCharParamPage(void) {
    UnitSheet *stats;

    if (btlPads[1].pressed & PAD_TRIGGER_L) {
        if (--btlDebugUnit < 0) {
            btlDebugUnit = 11;
        }
    }
    if (btlPads[1].pressed & PAD_TRIGGER_R) {
        if (++btlDebugUnit >= 12) {
            btlDebugUnit = 0;
        }
    }
    stats = &btlUnits[btlDebugUnit].sheet;
    if (btlDebugCursor == 0) {
        if (btlPads[1].pressed & PAD_LEFT) {
            if (--btlDebugItem < 0) {
                btlDebugItem = 2;
            }
            btlDebugCursor = 0;
        } else if (btlPads[1].pressed & PAD_RIGHT) {
            if (++btlDebugItem >= 3) {
                btlDebugItem = 0;
            }
            btlDebugCursor = 0;
        }
    }
    switch (btlDebugItem) {
    case 0: {
        f32 step;

        DBG_MOVE_CURSOR(19) else if (btlPads[1].pressed & (PAD_LEFT | PAD_RIGHT)) {
            DBG_STEP(step)
            switch (btlDebugCursor) {
            case 1:
                stats->level += (s32)step;
                break;
            case 2:
                stats->maxHp += (s32)step * 10;
                break;
            case 3:
                stats->hp += (s32)step * 10;
                break;
            case 4:
                stats->maxMp += (s32)step * 10;
                break;
            case 5:
                stats->mp += (s32)step * 10;
                break;
            case 6:
                stats->maxSp += (s32)step * 10;
                break;
            case 7:
                stats->sp += (s32)step * 10;
                break;
            case 8:
                stats->magic += (s32)step;
                break;
            case 9:
                stats->magicDefense += (s32)step;
                break;
            case 10:
                stats->attack += (s32)step;
                break;
            case 11:
                stats->defense += (s32)step;
                break;
            case 12:
                stats->agility += (s32)step;
                break;
            case 13:
                stats->moveSpeed += (s32)step;
                break;
            case 14:
                stats->resist[0] += (s32)step;
                break;
            case 15:
                stats->resist[1] += (s32)step;
                break;
            case 16:
                stats->resist[2] += (s32)step;
                break;
            case 17:
                stats->resist[3] += (s32)step;
                break;
            case 18:
                stats->resist[4] += (s32)step;
                break;
            }
        }
        if (btlDebugCursor == 0) {
            DbgBtlPrintCursor(1, 9);
        } else if (btlDebugCursor < 10) {
            DbgBtlPrintCursor(1, btlDebugCursor + 10);
        } else {
            DbgBtlPrintCursor(21, btlDebugCursor + 1);
        }
        njPrint(AT(3, 11), STR_00166C58, stats->level);
        njPrint(AT(3, 12), STR_00166C68, stats->maxHp);
        njPrint(AT(3, 13), STR_00166C78, stats->hp);
        njPrint(AT(3, 14), STR_00166C88, stats->maxMp);
        njPrint(AT(3, 15), STR_00166C98, stats->mp);
        njPrint(AT(3, 16), STR_00166CA8, stats->maxSp);
        njPrint(AT(3, 17), STR_00166CB8, stats->sp);
        njPrint(AT(3, 18), STR_00166CC8, stats->magic);
        njPrint(AT(3, 19), STR_00166CD8, stats->magicDefense);
        njPrint(AT(23, 11), STR_00166CE8, stats->attack);
        njPrint(AT(23, 12), STR_00166CF8, stats->defense);
        njPrint(AT(23, 13), STR_00166D08, stats->agility);
        njPrint(AT(23, 14), STR_00166D18, stats->moveSpeed);
        njPrint(AT(23, 15), STR_00166D28, stats->resist[0]);
        njPrint(AT(23, 16), STR_00166D38, stats->resist[1]);
        njPrint(AT(23, 17), STR_00166D48, stats->resist[2]);
        njPrint(AT(23, 18), STR_00166D58, stats->resist[3]);
        njPrint(AT(23, 19), STR_00166D68, stats->resist[4]);
        break;
    }
    case 1: {
        f32 step;

        DBG_MOVE_CURSOR(12) else if (btlPads[1].pressed & (PAD_LEFT | PAD_RIGHT)) {
            DBG_STEP(step)
            switch (btlDebugCursor) {
            case 1:
                stats->pushScale += step * 0.01f;
                break;
            case 2:
                stats->hitDelay += (s32)step;
                break;
            case 3:
                stats->castHitDelay += (s32)step;
                break;
            case 4:
                stats->ailmentTime += (s32)step;
                break;
            case 5:
                stats->poisonPeriod += (s32)step;
                break;
            case 6:
                stats->hpRegenPeriod += (s32)step;
                break;
            case 7:
                stats->evadeRate += (s32)step;
                break;
            case 8:
                stats->evadeRateMoving += (s32)step;
                break;
            case 9:
                stats->patience += (s32)step;
                break;
            case 10:
            case 11:
                if (0.0f < step) {
                    if (--btlDebugColumn[0] < 0) {
                        btlDebugColumn[0] = 7;
                    }
                } else {
                    if (++btlDebugColumn[0] >= 8) {
                        btlDebugColumn[0] = 0;
                    }
                }
                break;
            }
        }
        if (btlPads[1].pressed & PAD_A) {
            switch (btlDebugCursor) {
            case 10:
                stats->immunity ^= 1 << btlDebugColumn[0];
                break;
            case 11:
                stats->locks ^= 1 << btlDebugColumn[0];
                break;
            }
        }
        if (btlDebugCursor == 0) {
            DbgBtlPrintCursor(1, 9);
        } else if (btlDebugCursor < 10) {
            DbgBtlPrintCursor(1, btlDebugCursor + 10);
        } else if (btlDebugCursor == 10) {
            DbgBtlPrintCursor(21, 11);
            njPrint(AT(37 - btlDebugColumn[0], 12), STR_00166D78);
        } else if (btlDebugCursor == 11) {
            DbgBtlPrintCursor(21, 13);
            njPrint(AT(37 - btlDebugColumn[0], 14), STR_00166D78);
        }
        njPrint(AT(3, 11), STR_00166D80, stats->pushScale);
        njPrint(AT(3, 12), STR_00166D90, stats->hitDelay);
        njPrint(AT(3, 13), STR_00166DA0, stats->castHitDelay);
        njPrint(AT(3, 14), STR_00166DB0, stats->ailmentTime);
        njPrint(AT(3, 15), STR_00166DC0, stats->poisonPeriod);
        njPrint(AT(3, 16), STR_00166DD0, stats->hpRegenPeriod);
        njPrint(AT(3, 17), STR_00166DE0, stats->evadeRate);
        njPrint(AT(3, 18), STR_00166DF0, stats->evadeRateMoving);
        njPrint(AT(3, 19), STR_00166E00, stats->patience);
        njPrint(AT(23, 11), STR_00166E10);
        njPrintB(AT(30, 11), stats->immunity, 8);
        njPrint(AT(23, 13), STR_00166E18);
        njPrintB(AT(30, 13), stats->locks, 8);
        break;
    }
    case 2:
        if (btlDebugUnit < 4) {
            f32 step;

            DBG_MOVE_CURSOR(22) else if (btlPads[1].pressed & (PAD_LEFT | PAD_RIGHT)) {
                DBG_STEP(step)
                switch (btlDebugCursor) {
                case 1:
                    stats->elementLevels[0] += (s32)step;
                    break;
                case 2:
                    stats->elementLevels[1] += (s32)step;
                    break;
                case 3:
                    stats->elementLevels[2] += (s32)step;
                    break;
                case 4:
                    stats->elementLevels[3] += (s32)step;
                    break;
                case 5:
                    stats->elementLevels[4] += (s32)step;
                    break;
                case 6:
                    stats->elementLevels[5] += (s32)step;
                    break;
                case 7:
                    stats->elementLevels[6] += (s32)step;
                    break;
                case 8:
                    stats->elementLevels[7] += (s32)step;
                    break;
                case 9:
                    stats->unkC0 += (s32)step;
                    break;
                case 10:
                    stats->skills[0] += (s32)step;
                    break;
                case 11:
                    stats->skillLevels[0] += (s32)step;
                    break;
                case 12:
                    stats->skills[1] += (s32)step;
                    break;
                case 13:
                    stats->skillLevels[1] += (s32)step;
                    break;
                case 14:
                    stats->skills[2] += (s32)step;
                    break;
                case 15:
                    stats->skillLevels[2] += (s32)step;
                    break;
                case 16:
                    stats->skills[3] += (s32)step;
                    break;
                case 17:
                    stats->skillLevels[3] += (s32)step;
                    break;
                case 18:
                    stats->skills[4] += (s32)step;
                    break;
                case 19:
                    stats->skillLevels[4] += (s32)step;
                    break;
                case 20:
                    stats->skills[5] += (s32)step;
                    break;
                case 21:
                    stats->skillLevels[5] += (s32)step;
                    break;
                }
            }
            if (btlDebugCursor == 0) {
                DbgBtlPrintCursor(1, 9);
            } else if (btlDebugCursor < 10) {
                DbgBtlPrintCursor(1, btlDebugCursor + 10);
            } else {
                DbgBtlPrintCursor(21, btlDebugCursor + 1);
            }
            njPrint(AT(3, 11), STR_00166E20, stats->elementLevels[0]);
            njPrint(AT(3, 12), STR_00166E30, stats->elementLevels[1]);
            njPrint(AT(3, 13), STR_00166E40, stats->elementLevels[2]);
            njPrint(AT(3, 14), STR_00166E50, stats->elementLevels[3]);
            njPrint(AT(3, 15), STR_00166E60, stats->elementLevels[4]);
            njPrint(AT(3, 16), STR_00166E70, stats->elementLevels[5]);
            njPrint(AT(3, 17), STR_00166E80, stats->elementLevels[6]);
            njPrint(AT(3, 18), STR_00166E90, stats->elementLevels[7]);
            njPrint(AT(3, 19), STR_00166EA0, stats->unkC0);
            njPrint(AT(23, 11), STR_00166EB0, stats->skills[0]);
            njPrint(AT(23, 12), STR_00166EC0, stats->skillLevels[0]);
            njPrint(AT(23, 13), STR_00166ED0, stats->skills[1]);
            njPrint(AT(23, 14), STR_00166EC0, stats->skillLevels[1]);
            njPrint(AT(23, 15), STR_00166EE0, stats->skills[2]);
            njPrint(AT(23, 16), STR_00166EC0, stats->skillLevels[2]);
            njPrint(AT(23, 17), STR_00166EF0, stats->skills[3]);
            njPrint(AT(23, 18), STR_00166EC0, stats->skillLevels[3]);
            njPrint(AT(23, 19), STR_00166F00, stats->skills[4]);
            njPrint(AT(23, 20), STR_00166EC0, stats->skillLevels[4]);
            njPrint(AT(23, 21), STR_00166F10, stats->skills[5]);
            njPrint(AT(23, 22), STR_00166EC0, stats->skillLevels[5]);
        } else {
            f32 step;

            DBG_MOVE_CURSOR(4) else if (btlPads[1].pressed & (PAD_LEFT | PAD_RIGHT)) {
                DBG_STEP(step)
                switch (btlDebugCursor) {
                case 1:
                    stats->unk12C += (s32)step;
                    break;
                case 2:
                    if (step < 0.0f) {
                        if (--dbgAiActionSet < 0) {
                            dbgAiActionSet = 4;
                        }
                    } else {
                        if (++dbgAiActionSet >= 5) {
                            dbgAiActionSet = 0;
                        }
                    }
                    break;
                case 3:
                    if (step < 0.0f) {
                        if (--dbgAiSkill < 0) {
                            dbgAiSkill = 5;
                        }
                    } else {
                        if (++dbgAiSkill >= 6) {
                            dbgAiSkill = 0;
                        }
                    }
                    break;
                }
            }
            if (btlDebugCursor == 0) {
                DbgBtlPrintCursor(1, 9);
            } else {
                DbgBtlPrintCursor(1, btlDebugCursor + 10);
            }
            njPrint(AT(3, 11), STR_00166F20, stats->unk12C);
            if (dbgAiActionSet < 4) {
                njPrint(AT(3, 12), STR_00166F30, dbgAiActionSet, btlUnits[btlDebugUnit].level);
            } else {
                njPrint(AT(3, 12), STR_00166F40, btlUnits[btlDebugUnit].level);
            }
            if (dbgAiSkill < 5) {
                njPrint(AT(3, 13), STR_00166F50, dbgAiSkill, btlUnits[btlDebugUnit].skill);
            } else {
                njPrint(AT(3, 13), STR_00166F60, btlUnits[btlDebugUnit].skill);
            }
        }
        break;
    }
    if (btlUnits[btlDebugUnit].life > 0) {
        if (btlDebugUnit < 4) {
            njPrint(AT(1, 8), STR_00166F70, btlDebugUnit, ((MemberData *)btlUnits[btlDebugUnit].data)->character);
        } else {
            njPrint(AT(1, 8), STR_00166F70, btlDebugUnit, ((EnemyData *)btlUnits[btlDebugUnit].data)->kind);
        }
    } else {
        njPrint(AT(1, 8), STR_00166F88, btlDebugUnit);
    }
    njPrint(AT(3, 9), STR_00166FA0, btlDebugItem + 1);
}

/* The debug menu's page for a unit's attacks. */
void DbgBtlParTestPage(void) {
    EnemySkill *attack;
    f32 step;
    Actor *unit;

    if (btlPads[1].pressed & PAD_TRIGGER_L) {
        if (--btlDebugUnit < 0) {
            btlDebugUnit = 7;
        }
    }
    if (btlPads[1].pressed & PAD_TRIGGER_R) {
        if (++btlDebugUnit >= 8) {
            btlDebugUnit = 0;
        }
    }
    if (btlDebugCursor == 0) {
        if (btlPads[1].pressed & PAD_LEFT) {
            if (--btlDebugItem < 0) {
                btlDebugItem = 4;
            }
            btlDebugCursor = 0;
        } else if (btlPads[1].pressed & PAD_RIGHT) {
            if (++btlDebugItem >= 5) {
                btlDebugItem = 0;
            }
            btlDebugCursor = 0;
        }
    }
    attack = &((EnemyData *)btlUnits[btlDebugUnit + 4].data)->skills[btlDebugItem];
    DBG_MOVE_CURSOR(18) else if (btlPads[1].pressed & (PAD_LEFT | PAD_RIGHT)) {
        DBG_STEP(step)
        switch (btlDebugCursor) {
        case 1:
            attack->power += (s32)step;
            break;
        case 2:
            attack->base += (s32)step;
            break;
        case 3:
            attack->rate += (s32)step;
            break;
        case 4:
            attack->reach += (s32)step;
            break;
        case 5:
            attack->radius += (s32)step;
            break;
        case 6:
            attack->range += (s32)step;
            break;
        case 7:
            attack->time += (s32)step;
            break;
        case 8:
            attack->wait += (s32)step;
            break;
        case 9:
            attack->down += (s32)step;
            break;
        case 10:
            attack->ipDamage += (s32)step;
            break;
        case 11:
            attack->ipCancel += (s32)step;
            break;
        case 12:
            attack->knockBack += (s32)step;
            break;
        case 13:
            attack->attackType += (s32)step;
            break;
        case 14:
            attack->attackPower += (s32)step;
            break;
        case 15:
            attack->useEffect += (s32)step;
            break;
        case 16:
            attack->ailmentRate += (s32)step;
            break;
        case 17:
            if (0.0f < step) {
                if (--btlDebugColumn[0] < 0) {
                    btlDebugColumn[0] = 7;
                }
            } else {
                if (++btlDebugColumn[0] >= 8) {
                    btlDebugColumn[0] = 0;
                }
            }
            break;
        }
    }
    if ((btlPads[1].pressed & PAD_A) && btlDebugCursor == 17) {
        attack->ailments ^= 1 << btlDebugColumn[0];
    }
    if (btlDebugCursor == 0) {
        DbgBtlPrintCursor(1, 9);
    } else if (btlDebugCursor < 10) {
        DbgBtlPrintCursor(1, btlDebugCursor + 10);
    } else if (btlDebugCursor == 17) {
        DbgBtlPrintCursor(21, 18);
        njPrint(AT(37 - btlDebugColumn[0], 19), STR_00166D78);
    } else {
        DbgBtlPrintCursor(21, btlDebugCursor + 1);
    }
    njPrint(AT(3, 11), STR_00167088, attack->power);
    njPrint(AT(3, 12), STR_00167098, attack->base);
    njPrint(AT(3, 13), STR_001670A8, attack->rate);
    njPrint(AT(3, 14), STR_001670B8, attack->reach);
    njPrint(AT(3, 15), STR_001670C8, attack->radius);
    njPrint(AT(3, 16), STR_001670D8, attack->range);
    njPrint(AT(3, 17), STR_001670E8, attack->time);
    njPrint(AT(3, 18), STR_001670F8, attack->wait);
    njPrint(AT(3, 19), STR_00167108, attack->down);
    njPrint(AT(23, 11), STR_00167118, attack->ipDamage);
    njPrint(AT(23, 12), STR_00167128, attack->ipCancel);
    njPrint(AT(23, 13), STR_00167138, attack->knockBack);
    njPrint(AT(23, 14), STR_00167148, attack->attackType);
    njPrint(AT(23, 15), STR_00167158, attack->attackPower);
    njPrint(AT(23, 16), STR_00167168, attack->useEffect);
    njPrint(AT(23, 17), STR_00167178, attack->ailmentRate);
    njPrint(AT(23, 18), STR_00167188);
    njPrintB(AT(30, 18), attack->ailments, 8);
    if (btlUnits[btlDebugUnit + 4].life > 0) {
        njPrint(AT(1, 8), STR_00167190, btlDebugUnit + 4, ((EnemyData *)btlUnits[btlDebugUnit + 4].data)->kind);
    } else {
        njPrint(AT(1, 8), STR_001671A8, btlDebugUnit + 4);
    }
    njPrint(AT(3, 9), STR_001671C0, btlDebugItem + 1);
}

void DebugEtcMenu(void) {
    switch (btlFlags & 0xFFF0) {
        case DBG_ITEM_DATA:
            DebugItemDataPage();
            break;
        case DBG_MAGIC_DATA:
            DebugMagicDataPage();
            break;
        default:
            DBG_MOVE_CURSOR(2)
            if (btlPads[1].pressed & PAD_A) {
            switch (btlDebugCursor) {
                case 0:
                    DBG_OPEN_PAGE(DBG_ITEM_DATA);
                    break;
                case 1:
                    DBG_OPEN_PAGE(DBG_MAGIC_DATA);
                    break;
            }
        }
            njPrint(AT(1, 7), STR_00167218);
            DbgBtlPrintCursor(1, btlDebugCursor + 9);
            njPrint(AT(3, 9), STR_00167228);
            njPrint(AT(3, 10), STR_00167238);
            break;
    }
}

