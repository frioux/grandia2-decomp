/* The choice of a target: loading its marks, opening and closing the menu, the list of targets (include/btl_cmd_menu.h). */
#include "common.h"
#include "btl_options.h"
#include "btl_cmd_menu.h"
#include "slots.h"
#include "btl_actor.h"

/* an enemy that may be escaped from */
typedef struct {
    u8 unk0[0xA9];
    s8 escape;
} EnemyEscape;

extern Actor btlUnits[];
extern u32 btlUnitMask;
extern u8 *PackEntry(s32 *pack, s32 i);
extern void *BtlChunkUnpackAlloc(u8 **stream);
extern void BtlTexListLoadPack(s32 *pack, void *textures);
extern u32 *btlTargetWheelObject;
extern u32 *btlTargetAllyModel;
extern void *btlTargetAllyTextures;
extern u32 *btlTargetEnemyModel;
extern void *btlTargetEnemyTextures;
extern u32 *btlTargetSpotObject;
extern Actor btlEnemyUnits[];
extern s32 btlEnemyRemapped;
extern CmdMenu *BattleAlloc(s32);
extern void BtlCaptionShow(Actor *, s32);
extern void IpGaugeSetActor(s32);
extern void SePlay(s32, f32 *);
extern void BtlCamViewInput(void);
extern s32 AiPickTarget(Actor *actor, s32 kind, s32 flags);
extern u32 btlPadPressed;
extern f32 btlUnitBlend[];
extern void IpGaugeSetTargets(void);
extern void IpPanelSetMode(s32, s32, s32);
extern void BtlUnitInfoOpen(s32, Actor *);
extern void BtlCaptionClose(void);
extern void MenuTacticsOpen(void);
extern void BtlFindOpenSpots(f32 *, s32);
extern void IpGaugeClearActor(void);
extern void BtlSchedActFinish(s32);
extern void CameraStart(s32, s32, Actor *, s32);
extern void BattleFree(void *);

void BtlTargetMenuLoad(s32 *pack) {
    u8 *stream;
    void *textures;

    stream = PackEntry(pack, 0);
    btlTargetWheelObject = BtlChunkUnpackAlloc(&stream);
    stream = PackEntry(pack, 1);
    btlTargetAllyTextures = BtlChunkUnpackAlloc(&stream);
    btlTargetAllyModel = BtlChunkUnpackAlloc(&stream);
    *btlTargetAllyModel &= ~7;
    stream = PackEntry(pack, 2);
    btlTargetEnemyTextures = BtlChunkUnpackAlloc(&stream);
    btlTargetEnemyModel = BtlChunkUnpackAlloc(&stream);
    *btlTargetEnemyModel &= ~7;
    stream = PackEntry(pack, 11);
    btlTargetSpotObject = BtlChunkUnpackAlloc(&stream);
    textures = btlTargetAllyTextures;
    *btlTargetSpotObject &= ~7;
    BtlTexListLoadPack(pack, textures);
    BtlTexListLoadPack(pack, btlTargetEnemyTextures);
}

void BtlTargetMenuInit(void) {
    btlTargetMenu = 0;
}

void BtlTargetMenuRelease(void) {
    njReleaseTexture(btlTargetAllyTextures);
    njReleaseTexture(btlTargetEnemyTextures);
}

void BtlCmdMenuOpen(Actor *actor) {
    CmdMenu *w;
    s32 rank;
    s32 i;
    s32 j;
    Actor *enemy;
    Actor *unit;
    s32 *counter;
    if (btlTargetMenu == 0) {
        w = BattleAlloc(0xF8);
        w->state = 0x10;
        w->scroll = -0.5f;
        w->x = 420.0f;
        w->y = -60.0f;
        w->cost = 8;
        btlTargetMenu = w;
        w->time = 0;
        w->choice = 0;
        w->page = 0;
        w->actor = actor;
        w->pageTurn = 0;
        w->pageAngle = 0;
        w->wheelTurn = 0;
        w->wheelAngle = 0;
        if (btlEnemyRemapped != 0) {
            w->noEscape = 0;
        } else {
            for (j = 0, enemy = btlEnemyUnits; j < 8; j++, enemy++) {
                if ((enemy->life >= 0x40) && (((EnemyEscape *)enemy->data)->escape > 0)) {
                    break;
                }
            }
            if (j >= 8) {
                btlTargetMenu->noEscape = 1;
            } else {
                btlTargetMenu->noEscape = 0;
            }
        }
        unit = btlUnits;
        rank = unit->sheet.level;
        counter = btlTargetMenu->unitChoice;
        for (i = 0; i < 4; i++, unit++) {
            *(counter++) = 0;
        }
        for (i = 0; i < 8; i++, unit++, counter++) {
            *counter = 0;
            if (((unit->life >= 0x40) && (rank < unit->sheet.level)) && (((unit->sheet.level - rank) * 0.02f) >= (((s32 (*)(void)) (*((s32 *) 0x101970)))() * 0.000030517578f))) {
                *counter = 1;
            }
        }
        btlTargetMenu->ring.phase = 0;
        BtlCaptionShow(actor, btlTargetMenu->unitChoice[actor->index]);
        IpGaugeSetActor(actor->index);
        btlTargetMenu->view = 2;
        SePlay(0x10, 0);
        if (btlSaveStatus.tactics & 0xF) {
            btlSaveStatus.tactics &= 0xEF;
        }
        BtlCamViewInput();
    }
}

void BtlTargetMenuSetCost(s32 cost) {
    CmdMenu *menu = *(CmdMenu **)0x1703A0;

    if (menu != 0) {
        menu->cost = cost;
    }
}

void BtlTargetMenuGetPos(f32 *x, f32 *y) {
    if (btlTargetMenu == 0) {
        *x = *y = 1024.0f;
    } else {
        *x = btlTargetMenu->mark.x;
        *y = btlTargetMenu->mark.y;
    }
}

/* Lists the units a command may be aimed at, from the left, and picks the first choice. */
void TargetListBuild(s32 kind, s32 mode) {
    s32 *list;
    s32 first;
    s32 last;
    s32 i;

    switch (kind) {
    case 1:
    case 2:
    case 11:
        first = 0;
        last = 4;
        break;
    case 4:
    case 5:
    case 7:
    case 9:
        first = 4;
        last = 12;
        break;
    case 3: {
        Actor *unit;

        btlTargetMenu->targetCount = 13;
        btlTargetMenu->actor->target = btlTargetMenu->actor->index;
        btlUnitMask = 0;
        for (first = 0, unit = btlUnits; first < 4; first++, unit++) {
            if ((mode == 1 && unit->life >= 2) || (mode != 1 && unit->life >= 0x40)) {
                btlUnitMask |= 1 << first;
            }
        }
        return;
    }
    case 6:
    case 15: {
        Actor *unit;

        btlTargetMenu->targetCount = 14;
        btlTargetMenu->actor->target = AiPickTarget(btlTargetMenu->actor, 0, 0x1004);
        btlUnitMask = 0;
        for (first = kind == 15 ? 0 : 4, unit = &btlUnits[first]; first < 12; first++, unit++) {
            if (unit->life >= 0x40) {
                btlUnitMask |= 1 << first;
            }
        }
        return;
    }
    case 8:
    case 10:
    case 12:
        btlTargetMenu->targetCount = 1;
        btlTargetMenu->targetCursor = 0;
        btlTargetMenu->targets[0] = btlTargetMenu->actor->target = btlTargetMenu->actor->index;
        return;
    }
    {
        Actor *unit;
        s32 *slot = btlTargetMenu->targets;

        btlTargetMenu->targetCount = 0;
        for (unit = &btlUnits[first]; first < last; first++, unit++) {
            if ((mode == 1 && unit->life >= 2) || (mode != 1 && unit->life >= 0x40)) {
                *slot++ = unit->index;
                btlTargetMenu->targetCount++;
            }
        }
    }
    {
        s32 *slot = btlTargetMenu->targets;
        s32 i;
        s32 j;

        for (i = 0; i < btlTargetMenu->targetCount - 1; i++, slot++) {
            s32 *other = slot + 1;

            for (j = i + 1; j < btlTargetMenu->targetCount; j++, other++) {
                s32 a = *slot;
                s32 b = *other;

                if (btlUnits[b].position.x < btlUnits[a].position.x) {
                    *slot = b;
                    *other = a;
                }
            }
        }
    }
    i = btlTargetMenu->targetCount;
    if (mode == 1) {
        for (i = 0, list = btlTargetMenu->targets; i < btlTargetMenu->targetCount; i++, list++) {
            if (*list == btlTargetMenu->actor->target && btlUnits[*list].life == 2) {
                break;
            }
        }
        if (i >= btlTargetMenu->targetCount) {
            for (i = 0, list = btlTargetMenu->targets; i < btlTargetMenu->targetCount; i++, list++) {
                if (btlUnits[*list].life == 2) {
                    break;
                }
            }
        }
    }
    if (i < btlTargetMenu->targetCount) {
        btlTargetMenu->targetCursor = i;
    } else {
        for (i = 0, list = btlTargetMenu->targets; i < btlTargetMenu->targetCount; i++, list++) {
            if (*list == btlTargetMenu->actor->target) {
                break;
            }
        }
        if (i < btlTargetMenu->targetCount) {
            btlTargetMenu->targetCursor = i;
        } else {
            f32 best = 99999.9f;

            for (i = 0, list = btlTargetMenu->targets; i < btlTargetMenu->targetCount; i++, list++) {
                f32 x = btlUnits[*list].position.x - btlTargetMenu->actor->position.x;
                f32 z = btlUnits[*list].position.z - btlTargetMenu->actor->position.z;
                f32 distance = njSqrt(x * x + z * z);

                if (distance < best) {
                    best = distance;
                    btlTargetMenu->targetCursor = i;
                }
            }
        }
    }
    btlTargetMenu->actor->target = btlTargetMenu->targets[btlTargetMenu->targetCursor];
}

void BtlTargetMenuSelectInput(void) {
    f32 alpha;
    Actor *chooser;
    Actor *unit;
    u32 bit;

    if (++btlTargetMenu->time >= 0x20) {
        btlTargetMenu->time = 0;
    }
    if (btlTargetMenu->time < 0x10) {
        alpha = btlTargetMenu->time * 0.03125f;
    } else {
        alpha = (0x20 - btlTargetMenu->time) * 0.03125f;
    }
    if (btlTargetMenu->targetCount >= 0xD) {
        {
            Actor *u = &btlUnits[11];
            u32 flags = btlUnitMask;
            for (bit = 0x800; bit != 0; bit >>= 1, u--) {
                if (flags & bit) {
                    btlUnitBlend[u->index] = alpha;
                }
            }
        }
        return;
    }
    chooser = btlTargetMenu->actor;
    if (btlPadPressed & 0x40) {
        if (--btlTargetMenu->targetCursor < 0) {
            btlTargetMenu->targetCursor = btlTargetMenu->targetCount - 1;
        }
    } else if (btlPadPressed & 0x80) {
        if (++btlTargetMenu->targetCursor >= btlTargetMenu->targetCount) {
            btlTargetMenu->targetCursor = 0;
        }
    }
    unit = &btlUnits[chooser->target];
    if (chooser->target != btlTargetMenu->targets[btlTargetMenu->targetCursor]) {
        SePlay(1, 0);
        alpha = 0.0f;
        {
            s32 next = btlTargetMenu->targets[btlTargetMenu->targetCursor];

            chooser->target = next;
            btlTargetMenu->view = 3;
            unit = &btlUnits[next];
        }
        BtlCaptionShow(unit, btlTargetMenu->unitChoice[unit->index]);
        btlTargetMenu->ring.focus = &unit->position.x;
        btlTargetMenu->time = 0;
    }
    IpGaugeSetTargets();
    btlUnitBlend[unit->index] = alpha;
}

void BtlTargetMenuSetState(u32 state) {
    s32 i;
    s32 j;
    switch (state) {
        case 0x10:
            SePlay(0x10, 0);
            btlTargetMenu->x = 420.0f;
            btlTargetMenu->y = -60.0f;
            BtlCaptionShow(btlTargetMenu->actor, btlTargetMenu->unitChoice[btlTargetMenu->actor->index]);
            IpPanelSetMode(4, 0x10, 1);
            btlTargetMenu->view = 2;
            break;
        case 0x22:
        case 0x23: {
            s32 mode = state != 0x23;
            if (btlTargetMenu->state == 0x10) {
                mode |= 0x10;
            }
            BtlUnitInfoOpen(mode, btlTargetMenu->actor);
            IpPanelSetMode(4, 0x12, 1);
            BtlCaptionShow(btlTargetMenu->actor, btlTargetMenu->unitChoice[btlTargetMenu->actor->index]);
            break;
        }
        case 0x26:
            BtlCaptionClose();
            MenuTacticsOpen();
            break;
        case 0x40:
        case 0x41:
        case 0x42:
        case 0x43: {
            Actor *target = &btlUnits[btlTargetMenu->actor->target];
            if (btlTargetMenu->targetCount < 13) {
                BtlCaptionShow(target, btlTargetMenu->unitChoice[target->index]);
                btlTargetMenu->view = 3;
            } else {
                BtlCaptionClose();
                btlTargetMenu->view = 8;
            }
            IpPanelSetMode(4, 0x10, 1);
            btlTargetMenu->ring.focus = &target->position.x;
            btlTargetMenu->time = 0;
            break;
        }
        case 0x45:
            BtlFindOpenSpots(&btlTargetMenu->spots[0].x, 0);
            btlTargetMenu->spot = 2;
            btlTargetMenu->view = 0;
            for (i = 0; i < 4; i++) {
            for (j = i + 1; j < 5; j++) {
                if (btlTargetMenu->spots[i].x > btlTargetMenu->spots[j].x) {
                    f32 a = btlTargetMenu->spots[i].x;
                    f32 b;
                    btlTargetMenu->spots[i].x = btlTargetMenu->spots[j].x;
                    btlTargetMenu->spots[j].x = a;
                    b = btlTargetMenu->spots[i].z;
                    btlTargetMenu->spots[i].z = btlTargetMenu->spots[j].z;
                    btlTargetMenu->spots[j].z = b;
                }
            }
        }
            break;
        case 0:
            BtlCaptionClose();
            IpGaugeClearActor();
            IpPanelSetMode(4, 0x10, 1);
            BtlSchedActFinish(btlTargetMenu->actor->index);
            CameraStart(1, 0x40, btlTargetMenu->actor, 0);
            BattleFree(btlTargetMenu);
            btlTargetMenu = 0;
            return;
    }
    btlTargetMenu->state = state;
    btlTargetMenu->time = 0;
    if (btlTargetMenu->ring.phase != 0) {
        btlTargetMenu->ring.phase = 4;
    }
}
