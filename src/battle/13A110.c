#include "common.h"
#include "slots.h"

typedef struct {
    u8 unk0[0x10];
    u32 pressed;
} Pad;

typedef struct {
    s32 kind;
} Data;

typedef struct {
    u8 unk0[0x58];
    s32 unit;
    s32 unk5C;
    s32 flags;
    u8 unk64[0x14];
    s32 move;
    u8 unk7C[0x10];
    f32 x;
    u8 unk90[4];
    f32 z;
    u8 unk98[0x28];
    s32 orderType;
    u8 unkC4[4];
    f32 speed;
    u8 unkCC[0x54];
    Data *data;
    u8 unk124[0xC4];
    s32 charged;
} Actor;

typedef struct {
    u8 unk0[0x254];
} Unit;

typedef struct {
    f32 x;
    f32 z;
} Ground;

typedef struct {
    s32 kind;
    s32 timer;
    s32 page;
    s32 choice;
    u8 unk10[8];
    Actor *actor;
    s32 slide;
    s32 slideTo;
    s32 angle;
    s32 turn;
    u8 unk2C[0xC];
    s32 noEscape;
    s32 busy;
    u8 unk40[0x38];
    s32 targeting;
    Unit *target;
    s32 cost;
    Actor *aimed;
    Actor *aimedAlly;
    s32 ally;
    Ground spots[5];
    s32 spot;
} Menu;

typedef struct {
    u8 unk0[0x16];
    s8 target;
    s8 range;
    u8 unk18[4];
    s16 cost;
    u8 unk1E[0x12];
    u8 flags;
    u8 unk31[0x3B];
} Move;

typedef struct {
    u8 unk0[0x48];
    s32 data;
    u8 unk4C[4];
} Item;

typedef struct {
    u8 unk0[0x22];
    s16 speed;
    u8 unk24[0x2C];
} Stat;

extern Menu *btlTargetMenu;
extern Pad btlPads;
extern u32 btlPadPressed;
extern Stat *btlChrParams;
extern Unit btlUnitPositions[];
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

void BtlCmdMenuInput(void) {
    Move *move;
    s32 range;
    s32 result;

    switch (btlTargetMenu->kind) {
    case 0x10:
        if (btlPads.pressed & 0xC0) {
            SePlay(1, 0);
            if (btlPads.pressed & 0x40) {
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
                    s32 next = btlTargetMenu->angle + 0x4000;

                    if (btlTargetMenu->page <= 1) {
                        next = btlTargetMenu->angle - 0x4000;
                    }
                    btlTargetMenu->angle = next;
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
                    s32 next = btlTargetMenu->angle - 0x4000;

                    if (btlTargetMenu->page <= 1) {
                        next = btlTargetMenu->angle + 0x4000;
                    }
                    btlTargetMenu->angle = next;
                }
            }
            if (btlTargetMenu->angle < -0x10000) {
                btlTargetMenu->angle += 0x10000;
            } else if (btlTargetMenu->angle > 0x10000) {
                btlTargetMenu->angle -= 0x10000;
            }
        } else if (btlPads.pressed & 0x30) {
            SePlay(1, 0);
            if (!(btlTargetMenu->page & 1)) {
                if (btlPads.pressed & 0x20) {
                    {
                        s32 next = btlTargetMenu->choice - 4;

                        if (btlTargetMenu->page == 0) {
                            next = btlTargetMenu->choice + 4;
                        }
                        btlTargetMenu->choice = next;
                    }
                    btlTargetMenu->page++;
                    btlTargetMenu->slide += 8224.0f;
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
                    btlTargetMenu->slide += -24544.0f;
                }
            } else {
                if (btlPads.pressed & 0x20) {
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
                    btlTargetMenu->slide += 24544.0f;
                } else {
                    {
                        s32 next = btlTargetMenu->choice + 4;

                        if (btlTargetMenu->page == 1) {
                            next = btlTargetMenu->choice - 4;
                        }
                        btlTargetMenu->choice = next;
                    }
                    btlTargetMenu->page--;
                    btlTargetMenu->slide += -8224.0f;
                }
            }
            btlTargetMenu->page &= 3;
            if (btlTargetMenu->slide > 0x10000) {
                btlTargetMenu->slide -= 0x10000;
            } else if (btlTargetMenu->slide < -0x10000) {
                btlTargetMenu->slide += 0x10000;
            }
        }
        btlTargetMenu->choice &= 7;
        if (btlPads.pressed & 4) {
            if (gSpecialBattle < 101 || TutorialAllowChoice(btlTargetMenu->choice) != 0) {
                if (btlTargetMenu->choice == 7 && btlTargetMenu->noEscape == 0) {
                    SePlay(8, 0);
                } else {
                    SePlay(2, 0);
                }
                switch (btlTargetMenu->page) {
                case 0:
                    btlTargetMenu->slideTo = 0;
                    break;
                case 1:
                    btlTargetMenu->slideTo = 0x2020;
                    break;
                case 2:
                    btlTargetMenu->slideTo = 0x8000;
                    break;
                case 3:
                    btlTargetMenu->slideTo = -0x5FE0;
                    break;
                }
                if (btlTargetMenu->page < 2) {
                    btlTargetMenu->turn = btlTargetMenu->choice << 14;
                } else {
                    btlTargetMenu->turn = ((btlTargetMenu->choice - 2) & 3) << 14;
                }
                btlTargetMenu->angle = 0;
                btlTargetMenu->slide = 0;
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
                    if (btlTargetMenu->actor->data->kind == 3) {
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
        if ((btlPads.pressed & 0x20000) && (btlDebugFlags & 0x80)) {
            Actor *actor;

            actor = btlTargetMenu->actor;
            actor->orderType = 1;
            actor->speed = 1.0f;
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
                range = gPartyMoves[btlTargetMenu->actor->move].range;
                btlTargetMenu->cost = gPartyMoves[btlTargetMenu->actor->move].cost;
                move = &gPartyMoves[btlTargetMenu->actor->move];
                if ((move->flags & 0x80) && (move->target < 5 || move->target == 8)) {
                    TargetListBuild(range, 1);
                } else {
                    TargetListBuild(range, 0);
                }
                BtlTargetMenuSetState(0x43);
            } else {
                range = *(s8 *)(((u8 *)gItems + gItems[btlTargetMenu->actor->move].data) + 1);
                btlTargetMenu->cost = *(s16 *)(((u8 *)gItems + gItems[btlTargetMenu->actor->move].data) + 4);
                if ((*(s8 *)(((u8 *)gItems + gItems[btlTargetMenu->actor->move].data) + 0x16) & 0x80) &&
                    (*(s8 *)((u8 *)gItems + gItems[btlTargetMenu->actor->move].data) < 5 ||
                        *(s8 *)((u8 *)gItems + gItems[btlTargetMenu->actor->move].data) == 8)) {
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
                btlTargetMenu->targeting = 1;
                btlTargetMenu->aimed = 0;
                btlTargetMenu->aimedAlly = 0;
                btlTargetMenu->target = &btlUnitPositions[btlTargetMenu->actor->unit];
                if (range == 7) {
                    btlTargetMenu->ally = 1;
                } else {
                    btlTargetMenu->ally = 0;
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
            if ((btlOptionFlags & 0xF) || btlTargetMenu->actor->charged != 0) {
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
            if (btlTargetMenu->kind == 0x40) {
                BtlUnitSetState(btlTargetMenu->actor, 0x85);
            } else {
                BtlUnitSetState(btlTargetMenu->actor, 0x86);
            }
            if (btlTargetMenu->actor->data->kind == 3) {
                btlChar3Gauge[0] += (f32)syRand() * (1.0f / 32768.0f) * 2.0f + 1.0f;
            }
            BtlTargetMenuSetState(0);
        }
        break;
    case 0x43:
        BtlTargetMenuSelectInput();
        if (btlPadPressed & 2) {
            SePlay(3, 0);
            btlTargetMenu->busy = 2;
            BtlTargetMenuSetState(0x23);
        } else if (btlPadPressed & 4) {
            SePlay(2, 0);
            if (btlTargetMenu->actor->move >= 0x3D) {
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
            btlTargetMenu->busy = 2;
            BtlTargetMenuSetState(0x22);
        } else if (btlPadPressed & 4) {
            SePlay(2, 0);
            BtlUnitSetState(btlTargetMenu->actor, 0xA3);
            BtlTargetMenuSetState(0);
        }
        break;
    case 0x45:
        if (++btlTargetMenu->timer >= 0x30) {
            btlTargetMenu->timer = 0;
        }
        if (btlPads.pressed & 0x40) {
            SePlay(1, 0);
            if (--btlTargetMenu->spot < 0) {
                btlTargetMenu->spot = 4;
            }
            btlTargetMenu->busy = 0;
        } else if (btlPads.pressed & 0x80) {
            SePlay(1, 0);
            if (++btlTargetMenu->spot >= 5) {
                btlTargetMenu->spot = 0;
            }
            btlTargetMenu->busy = 0;
        }
        if (btlPads.pressed & 2) {
            SePlay(3, 0);
            BtlTargetMenuSetState(0x10);
        } else if (btlPads.pressed & 4) {
            Actor *actor;

            SePlay(2, 0);
            actor = btlTargetMenu->actor;
            actor->x = btlTargetMenu->spots[btlTargetMenu->spot].x;
            actor->z = btlTargetMenu->spots[btlTargetMenu->spot].z;
            actor->orderType = 1;
            actor->speed = btlChrParams[actor->data->kind - 1].speed * 0.0001f;
            actor->flags |= 0x10;
            BtlUnitSetState(actor, 0x80);
            BtlTargetMenuSetState(0);
        }
        break;
    }
}
