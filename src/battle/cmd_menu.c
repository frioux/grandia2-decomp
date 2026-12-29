/* The command menu's input and per-frame update, and the camera that shows a move's goal. */
#include "common.h"
#include "ninja.h"
#include "btl_cmd_menu.h"
#include "slots.h"

typedef struct {
    u8 unk0[0x16];
    s8 target;
    s8 range;
    u8 unk18[0x4];
    s16 cost;
    u8 unk1E[0x12];
    u8 flags;
    u8 unk31[0x3B];
} Move;

typedef struct {
    u8 unk0[0x48];
    s32 data;
    u8 unk4C[0x4];
} Item;

typedef struct {
    u8 unk0[0x22];
    s16 speed;
    u8 unk24[0x2C];
} Stat;

typedef struct {
    u8 unk0[0x8];
    s32 pressed;
    u8 unkC[0x4];
    s32 held;
    s32 released;
} Pad;

typedef struct {
    u8 unk0[0x23];
    s8 options;
} Flags;

extern Pad btlPads;
extern u32 btlPadPressed;
extern Stat *btlChrParams;
/* the position of the first unit, in the array of units */
extern u8 btlUnitPositions[][0x254];
extern u8 btlOptionFlags;
extern u8 btlDebugFlags;
extern f32 btlChar3Gauge[];
extern Move *gPartyMoves;
extern Item *gItems;
extern s32 gSpecialBattle;
extern s32 SePlay(s32, f32 *);
extern void TargetListBuild(s32, s32);
extern void BtlTargetMenuSelectInput(void);
extern void BtlTargetMenuSetState(u32);
extern void BtlUnitSetState(Actor *, s32);
extern s32 ListWindowUpdate(void);
extern s32 MenuTacticsUpdate(void);
extern s32 TutorialAllowChoice(s32);
extern void AiPartyChooseCommand(Actor *);
extern s32 btlPhase;
extern s32 btlActingUnit;
extern Actor btlUnits[];
extern NJS_OBJECT *btlTargetAllyModel;
extern NJS_OBJECT *btlTargetEnemyModel;
extern Flags btlOptions;
extern void BtlCamViewInput(void);
extern void BtlCmdMenuPointCamCb(void);
extern void CameraStart(s32, s32, s32, void (*)(void));

void BtlCmdMenuInput(void) {
    Move *move;
    s32 range;
    s32 result;

    switch (btlTargetMenu->state) {
    case 0x10:
        if (btlPads.held & 0xC0) {
            SePlay(1, 0);
            if (btlPads.held & 0x40) {
                if (btlTargetMenu->choice < 4) {
                    {
                        s32 next = btlTargetMenu->choice + 1;

                        if (btlTargetMenu->page <= 1) {
                            next = btlTargetMenu->choice - 1;
                        }
                        btlTargetMenu->choice = next & 3;
                    }
                } else {
                    {
                        s32 next = btlTargetMenu->choice + 1;

                        if (btlTargetMenu->page <= 1) {
                            next = btlTargetMenu->choice - 1;
                        }
                        btlTargetMenu->choice = next | 4;
                    }
                }
                {
                    s32 next = btlTargetMenu->wheelTurn + 0x4000;

                    if (btlTargetMenu->page <= 1) {
                        next = btlTargetMenu->wheelTurn - 0x4000;
                    }
                    btlTargetMenu->wheelTurn = next;
                }
            } else {
                if (btlTargetMenu->choice < 4) {
                    {
                        s32 next = btlTargetMenu->choice - 1;

                        if (btlTargetMenu->page <= 1) {
                            next = btlTargetMenu->choice + 1;
                        }
                        btlTargetMenu->choice = next & 3;
                    }
                } else {
                    {
                        s32 next = btlTargetMenu->choice - 1;

                        if (btlTargetMenu->page <= 1) {
                            next = btlTargetMenu->choice + 1;
                        }
                        btlTargetMenu->choice = next | 4;
                    }
                }
                {
                    s32 next = btlTargetMenu->wheelTurn - 0x4000;

                    if (btlTargetMenu->page <= 1) {
                        next = btlTargetMenu->wheelTurn + 0x4000;
                    }
                    btlTargetMenu->wheelTurn = next;
                }
            }
            if (btlTargetMenu->wheelTurn < -0x10000) {
                btlTargetMenu->wheelTurn += 0x10000;
            } else if (btlTargetMenu->wheelTurn > 0x10000) {
                btlTargetMenu->wheelTurn -= 0x10000;
            }
        } else if (btlPads.held & 0x30) {
            SePlay(1, 0);
            if (!(btlTargetMenu->page & 1)) {
                if (btlPads.held & 0x20) {
                    {
                        s32 next = btlTargetMenu->choice - 4;

                        if (btlTargetMenu->page == 0) {
                            next = btlTargetMenu->choice + 4;
                        }
                        btlTargetMenu->choice = next;
                    }
                    btlTargetMenu->page++;
                    btlTargetMenu->pageTurn += 8224.0f;
                } else {
                    if (btlTargetMenu->choice < 4) {
                        {
                            s32 next = btlTargetMenu->choice - 2;

                            if (btlTargetMenu->page == 0) {
                                next = btlTargetMenu->choice + 2;
                            }
                            btlTargetMenu->choice = next & 3;
                        }
                    } else {
                        {
                            s32 next = btlTargetMenu->choice - 2;

                            if (btlTargetMenu->page == 0) {
                                next = btlTargetMenu->choice + 2;
                            }
                            btlTargetMenu->choice = next | 4;
                        }
                    }
                    btlTargetMenu->page--;
                    btlTargetMenu->pageTurn += -24544.0f;
                }
            } else {
                if (btlPads.held & 0x20) {
                    if (btlTargetMenu->choice < 4) {
                        {
                            s32 next = btlTargetMenu->choice - 2;

                            if (btlTargetMenu->page == 1) {
                                next = btlTargetMenu->choice + 2;
                            }
                            btlTargetMenu->choice = next & 3;
                        }
                    } else {
                        {
                            s32 next = btlTargetMenu->choice - 2;

                            if (btlTargetMenu->page == 1) {
                                next = btlTargetMenu->choice + 2;
                            }
                            btlTargetMenu->choice = next | 4;
                        }
                    }
                    btlTargetMenu->page++;
                    btlTargetMenu->pageTurn += 24544.0f;
                } else {
                    {
                        s32 next = btlTargetMenu->choice + 4;

                        if (btlTargetMenu->page == 1) {
                            next = btlTargetMenu->choice - 4;
                        }
                        btlTargetMenu->choice = next;
                    }
                    btlTargetMenu->page--;
                    btlTargetMenu->pageTurn += -8224.0f;
                }
            }
            btlTargetMenu->page &= 3;
            if (btlTargetMenu->pageTurn > 0x10000) {
                btlTargetMenu->pageTurn -= 0x10000;
            } else if (btlTargetMenu->pageTurn < -0x10000) {
                btlTargetMenu->pageTurn += 0x10000;
            }
        }
        btlTargetMenu->choice &= 7;
        if (btlPads.held & 4) {
            if (gSpecialBattle < 101 || TutorialAllowChoice(btlTargetMenu->choice) != 0) {
                if (btlTargetMenu->choice == 7 && btlTargetMenu->noEscape == 0) {
                    SePlay(8, 0);
                } else {
                    SePlay(2, 0);
                }
                switch (btlTargetMenu->page) {
                case 0:
                    btlTargetMenu->pageAngle = 0;
                    break;
                case 1:
                    btlTargetMenu->pageAngle = 0x2020;
                    break;
                case 2:
                    btlTargetMenu->pageAngle = 0x8000;
                    break;
                case 3:
                    btlTargetMenu->pageAngle = -0x5FE0;
                    break;
                }
                if (btlTargetMenu->page < 2) {
                    btlTargetMenu->wheelAngle = btlTargetMenu->choice << 14;
                } else {
                    btlTargetMenu->wheelAngle = ((btlTargetMenu->choice - 2) & 3) << 14;
                }
                btlTargetMenu->wheelTurn = 0;
                btlTargetMenu->pageTurn = 0;
                switch (btlTargetMenu->choice) {
                case 0:
                    TargetListBuild(4, 0);
                    BtlTargetMenuSetState(0x40);
                    break;
                case 1:
                    TargetListBuild(4, 0);
                    BtlTargetMenuSetState(0x41);
                    break;
                case 2:
                    BtlTargetMenuSetState(0x22);
                    break;
                case 3:
                    BtlTargetMenuSetState(0x23);
                    break;
                case 4:
                    BtlUnitSetState(btlTargetMenu->actor, 0x84);
                    if (((MemberData *)btlTargetMenu->actor->data)->character == 3) {
                        btlChar3Gauge[0] += (f32)syRand() * (1.0f / 32768.0f) * 3.0f + 2.0f;
                    }
                    BtlTargetMenuSetState(0);
                    break;
                case 5:
                    BtlTargetMenuSetState(0x45);
                    break;
                case 6:
                    BtlTargetMenuSetState(0x26);
                    break;
                case 7:
                    if (btlTargetMenu->noEscape != 0) {
                        BtlUnitSetState(btlTargetMenu->actor, 0x88);
                        BtlTargetMenuSetState(0);
                    }
                    break;
                }
            }
        }
        if ((btlPads.held & 0x20000) && (btlDebugFlags & 0x80)) {
            Actor *actor;

            actor = btlTargetMenu->actor;
            actor->unkC0 = 1;
            actor->charge = 1.0f;
            BtlUnitSetState(actor, 0x80);
            BtlTargetMenuSetState(0);
        }
        break;
    case 0x22:
    case 0x23:
        result = ListWindowUpdate();
        switch (result) {
        case -1:
            BtlTargetMenuSetState(0x10);
            break;
        case 3:
            BtlUnitSetState(btlTargetMenu->actor, 0x87);
            BtlTargetMenuSetState(0);
            break;
        case 1:
        case 2:
            if (result == 1) {
                range = gPartyMoves[btlTargetMenu->actor->command].range;
                btlTargetMenu->ring.radius = gPartyMoves[btlTargetMenu->actor->command].cost;
                move = &gPartyMoves[btlTargetMenu->actor->command];
                if ((move->flags & 0x80) && (move->target < 5 || move->target == 8)) {
                    TargetListBuild(range, 1);
                } else {
                    TargetListBuild(range, 0);
                }
                BtlTargetMenuSetState(0x43);
            } else {
                range = *(s8 *)(((u8 *)gItems + gItems[btlTargetMenu->actor->command].data) + 1);
                btlTargetMenu->ring.radius = *(s16 *)(((u8 *)gItems + gItems[btlTargetMenu->actor->command].data) + 4);
                if ((*(s8 *)(((u8 *)gItems + gItems[btlTargetMenu->actor->command].data) + 0x16) & 0x80) &&
                    (*(s8 *)((u8 *)gItems + gItems[btlTargetMenu->actor->command].data) < 5 ||
                        *(s8 *)((u8 *)gItems + gItems[btlTargetMenu->actor->command].data) == 8)) {
                    TargetListBuild(range, 1);
                } else {
                    TargetListBuild(range, 0);
                }
                BtlTargetMenuSetState(0x42);
            }
            switch (range) {
            case 2:
            case 5:
            case 7:
            case 10:
            case 12:
            case 13:
                btlTargetMenu->ring.phase = 1;
                btlTargetMenu->ring.zoom = 0;
                btlTargetMenu->ring.alpha = 0;
                btlTargetMenu->ring.focus = (f32 *)&btlUnitPositions[btlTargetMenu->actor->target];
                if (range == 7) {
                    btlTargetMenu->areaKind = 1;
                } else {
                    btlTargetMenu->areaKind = 0;
                }
                break;
            }
            break;
        }
        break;
    case 0x26:
        switch (MenuTacticsUpdate()) {
        case -1:
            BtlTargetMenuSetState(0x10);
            break;
        case 1:
            if ((btlOptionFlags & 0xF) || btlTargetMenu->actor->aiOnly != 0) {
                AiPartyChooseCommand(btlTargetMenu->actor);
                BtlTargetMenuSetState(0);
            } else {
                BtlTargetMenuSetState(0x10);
            }
            break;
        }
        break;
    case 0x40:
    case 0x41:
        BtlTargetMenuSelectInput();
        if (btlPadPressed & 2) {
            SePlay(3, 0);
            BtlTargetMenuSetState(0x10);
        } else if (btlPadPressed & 4) {
            SePlay(2, 0);
            if (btlTargetMenu->state == 0x40) {
                BtlUnitSetState(btlTargetMenu->actor, 0x85);
            } else {
                BtlUnitSetState(btlTargetMenu->actor, 0x86);
            }
            if (((MemberData *)btlTargetMenu->actor->data)->character == 3) {
                btlChar3Gauge[0] += (f32)syRand() * (1.0f / 32768.0f) * 2.0f + 1.0f;
            }
            BtlTargetMenuSetState(0);
        }
        break;
    case 0x43:
        BtlTargetMenuSelectInput();
        if (btlPadPressed & 2) {
            SePlay(3, 0);
            btlTargetMenu->view = 2;
            BtlTargetMenuSetState(0x23);
        } else if (btlPadPressed & 4) {
            SePlay(2, 0);
            if (btlTargetMenu->actor->command >= 0x3D) {
                BtlUnitSetState(btlTargetMenu->actor, 0xA1);
            } else {
                BtlUnitSetState(btlTargetMenu->actor, 0xA0);
            }
            BtlTargetMenuSetState(0);
        }
        break;
    case 0x42:
        BtlTargetMenuSelectInput();
        if (btlPadPressed & 2) {
            SePlay(3, 0);
            btlTargetMenu->view = 2;
            BtlTargetMenuSetState(0x22);
        } else if (btlPadPressed & 4) {
            SePlay(2, 0);
            BtlUnitSetState(btlTargetMenu->actor, 0xA3);
            BtlTargetMenuSetState(0);
        }
        break;
    case 0x45:
        if (++btlTargetMenu->time >= 0x30) {
            btlTargetMenu->time = 0;
        }
        if (btlPads.held & 0x40) {
            SePlay(1, 0);
            if (--btlTargetMenu->spot < 0) {
                btlTargetMenu->spot = 4;
            }
            btlTargetMenu->view = 0;
        } else if (btlPads.held & 0x80) {
            SePlay(1, 0);
            if (++btlTargetMenu->spot >= 5) {
                btlTargetMenu->spot = 0;
            }
            btlTargetMenu->view = 0;
        }
        if (btlPads.held & 2) {
            SePlay(3, 0);
            BtlTargetMenuSetState(0x10);
        } else if (btlPads.held & 4) {
            Actor *actor;

            SePlay(2, 0);
            actor = btlTargetMenu->actor;
            actor->goal.x = btlTargetMenu->spots[btlTargetMenu->spot].x;
            actor->goal.z = btlTargetMenu->spots[btlTargetMenu->spot].z;
            actor->unkC0 = 1;
            actor->charge = btlChrParams[((MemberData *)actor->data)->character - 1].speed * 0.0001f;
            actor->flags |= 0x10;
            BtlUnitSetState(actor, 0x80);
            BtlTargetMenuSetState(0);
        }
        break;
    }
}

static inline void Turn(s32 *remaining, s32 *angle) {
    s32 value = *remaining;

    if (value > 0) {
        if (value > 0x1800) {
            *remaining = value - 0x800;
            *angle += 0x800;
        } else if (value > 0x1000) {
            *remaining = value - 0x600;
            *angle += 0x600;
        } else if (value > 0x600) {
            *remaining = value - 0x400;
            *angle += 0x400;
        } else {
            *remaining = value - 0x200;
            *angle += 0x200;
        }
    } else {
        if (value < -0x1800) {
            *remaining = value + 0x800;
            *angle -= 0x800;
        } else if (value < -0x1000) {
            *remaining = value + 0x600;
            *angle -= 0x600;
        } else if (value < -0x600) {
            *remaining = value + 0x400;
            *angle -= 0x400;
        } else {
            *remaining = value + 0x200;
            *angle -= 0x200;
        }
    }
}

void BtlCmdMenuUpdate(void) {
    s32 i;

    if (btlTargetMenu == 0) {
        if (btlPhase != 0x80) {
            return;
        }
        if (gSpecialBattle >= 0x65) {
            return;
        }
        if (btlActingUnit < 4 && btlUnits[btlActingUnit].life == 0x81) {
            return;
        }
        if (btlPads.held & 0x200) {
            if (btlOptions.options == 0x11) {
                btlOptions.options &= 0xEF;
                BtlCamViewInput();
            } else {
                btlOptions.options = 0x11;
            }
        }
        if (btlOptions.options & 0x10) {
            Actor *actor = btlUnits;

            if (btlPads.held & 2) {
                btlOptions.options &= 0xEF;
            }
            for (i = 0; i < 4; i++, actor++) {
                if (actor->life >= 0x40 && actor->aiOnly == 0) {
                    break;
                }
            }
            if (i < 4 && !(btlOptions.options & 0xF)) {
                return;
            }
            BtlCamViewInput();
            return;
        }
    } else {
        BtlCmdMenuInput();
        if (btlTargetMenu == 0) {
            return;
        }
        if (btlPads.pressed & 0x400) {
            if (btlTargetMenu->view <= 0x1FFFF) {
                CameraStart(6, 0x40, 0, 0);
                btlTargetMenu->view += 0x20000;
            }
        } else if (btlPads.released & 0x400) {
            btlTargetMenu->view &= 0xFFF;
        }
        if (btlTargetMenu->view <= 0xFFFF) {
            switch (btlTargetMenu->view) {
                case 2:
                    CameraStart(2, 0x40, (s32)btlTargetMenu->actor, 0);
                    break;
                case 3:
                    CameraStart(3, 0x40, (s32)btlTargetMenu->actor, 0);
                    break;
                case 8:
                    CameraStart(8, 0x40, (s32)btlTargetMenu->actor, 0);
                    break;
                case 0:
                    CameraStart(0, 0x40, (s32)btlTargetMenu->actor, BtlCmdMenuPointCamCb);
                    break;
            }
            btlTargetMenu->view += 0x10000;
        }
        if (btlTargetMenu->state == 0x10) {
            if (btlTargetMenu->time < 0x10) {
                f32 t = 1.0f - njSin(btlTargetMenu->time << 10);

                btlTargetMenu->time++;
                btlTargetMenu->y = t * -240.0f + 180.0f;
            } else {
                btlTargetMenu->y = 180.0f;
                btlTargetMenu->scroll += 0.25f;
                if (btlTargetMenu->scroll > 16.0f) {
                    btlTargetMenu->scroll = 0;
                }
            }
            if (btlTargetMenu->wheelTurn != 0) {
                if ((u32)(btlTargetMenu->wheelTurn + 0x200) < 0x401) {
                    if (btlTargetMenu->page < 2) {
                        btlTargetMenu->wheelAngle = btlTargetMenu->choice << 14;
                    } else {
                        btlTargetMenu->wheelAngle = ((btlTargetMenu->choice - 2) & 3) << 14;
                    }
                    btlTargetMenu->wheelTurn = 0;
                    if (btlTargetMenu->pageTurn == 0) {
                        btlTargetMenu->scroll = -1.0f;
                    }
                } else {
                    Turn(&btlTargetMenu->wheelTurn, &btlTargetMenu->wheelAngle);
                }
            }
            if (btlTargetMenu->pageTurn != 0) {
                if ((u32)(btlTargetMenu->pageTurn + 0x200) < 0x401) {
                    switch (btlTargetMenu->page) {
                        case 0:
                            btlTargetMenu->pageAngle = 0;
                            break;
                        case 1:
                            btlTargetMenu->pageAngle = 0x2020;
                            break;
                        case 2:
                            btlTargetMenu->pageAngle = 0x8000;
                            break;
                        case 3:
                            btlTargetMenu->pageAngle = -0x5FE0;
                            break;
                    }
                    btlTargetMenu->pageTurn = 0;
                    if (btlTargetMenu->wheelTurn == 0) {
                        btlTargetMenu->scroll = -1.0f;
                    }
                } else {
                    Turn(&btlTargetMenu->pageTurn, &btlTargetMenu->pageAngle);
                }
            }
        }
        if (btlTargetMenu->state & 0x40) {
            if (btlUnits[btlTargetMenu->actor->target].index < 4) {
                btlTargetAllyModel->ang[1] += 0x200;
            } else {
                btlTargetEnemyModel->ang[1] -= 0x200;
            }
        }
        switch (btlTargetMenu->ring.phase) {
            case 1:
                btlTargetMenu->ring.zoom += (1.3f - btlTargetMenu->ring.zoom) * 0.1f;
                if (btlTargetMenu->ring.zoom > 1.2f) {
                    btlTargetMenu->ring.phase = 2;
                }
                btlTargetMenu->ring.alpha += 0.0625f;
                if (btlTargetMenu->ring.alpha > 1.0f) {
                    btlTargetMenu->ring.alpha = 1.0f;
                }
                break;
            case 2:
                btlTargetMenu->ring.zoom -= (1.3f - btlTargetMenu->ring.zoom) * 0.1f;
                if (btlTargetMenu->ring.zoom < 1.0f) {
                    btlTargetMenu->ring.zoom = 1.0f;
                    btlTargetMenu->ring.phase = 3;
                }
                break;
            case 4:
                btlTargetMenu->ring.alpha -= 0.125f;
                btlTargetMenu->ring.zoom += 0.1f;
                if (btlTargetMenu->ring.alpha < 0.0f) {
                    btlTargetMenu->ring.alpha = 0.0f;
                    btlTargetMenu->ring.phase = 0;
                }
                break;
        }
    }
}
