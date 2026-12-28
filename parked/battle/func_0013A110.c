/* Parked: score 2925, same size. The command menu input; real C, registers of the choice and menu pointer differ. */
#include "common.h"

typedef struct {
    u8 unk0[0x10];
    u32 pressed;
} Pad;

typedef struct {
    s32 kind;
} Data;

typedef struct {
    u8 unk0[0x60];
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
    s32 unk84;
    s32 unk88;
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

extern Menu *D_001703A0;
extern Pad D_00161808;
extern u32 D_00161818;
extern Stat *D_00161B00;
extern Unit D_00161B98[];
extern u8 D_00164F73;
extern u8 D_0016548D;
extern f32 D_001656D0[];
extern Move *gPartyMoves;
extern Item *gItems;
extern s32 gSpecialBattle;
extern void SePlay(s32, f32 *);
extern void func_00139648(s32, s32);
extern void func_00139C10(void);
extern void func_00139E18(u32);
extern void func_0011A2C8(Actor *, s32);
extern s32 func_0013F218(void);
extern s32 func_00143570(void);
extern s32 func_0014DBA0(s32);
extern void func_0015A8C0(Actor *);

#define Random (*(s32 (**)(void))0x101970)

void func_0013A110(void) {
    Actor *actor;
    Move *move;
    u8 *data;
    s32 range;
    s32 next;
    s32 result;

    switch (D_001703A0->kind) {
    case 0x10:
        if (D_00161808.pressed & 0xC0) {
            SePlay(1, 0);
            if (D_00161808.pressed & 0x40) {
                if (D_001703A0->choice < 4) {
                    next = D_001703A0->choice + 1;
                    if (D_001703A0->page <= 1) {
                        next = D_001703A0->choice - 1;
                    }
                    D_001703A0->choice = next & 3;
                } else {
                    next = D_001703A0->choice + 1;
                    if (D_001703A0->page <= 1) {
                        next = D_001703A0->choice - 1;
                    }
                    D_001703A0->choice = next | 4;
                }
                next = D_001703A0->angle + 0x4000;
                if (D_001703A0->page <= 1) {
                    next = D_001703A0->angle - 0x4000;
                }
                D_001703A0->angle = next;
            } else {
                if (D_001703A0->choice < 4) {
                    next = D_001703A0->choice - 1;
                    if (D_001703A0->page <= 1) {
                        next = D_001703A0->choice + 1;
                    }
                    D_001703A0->choice = next & 3;
                } else {
                    next = D_001703A0->choice - 1;
                    if (D_001703A0->page <= 1) {
                        next = D_001703A0->choice + 1;
                    }
                    D_001703A0->choice = next | 4;
                }
                next = D_001703A0->angle - 0x4000;
                if (D_001703A0->page <= 1) {
                    next = D_001703A0->angle + 0x4000;
                }
                D_001703A0->angle = next;
            }
            if (D_001703A0->angle < -0x10000) {
                D_001703A0->angle += 0x10000;
            } else if (D_001703A0->angle > 0x10000) {
                D_001703A0->angle -= 0x10000;
            }
        } else if (D_00161808.pressed & 0x30) {
            SePlay(1, 0);
            if (!(D_001703A0->page & 1)) {
                if (D_00161808.pressed & 0x20) {
                    next = D_001703A0->choice - 4;
                    if (D_001703A0->page == 0) {
                        next = D_001703A0->choice + 4;
                    }
                    D_001703A0->choice = next;
                    D_001703A0->page++;
                    D_001703A0->slide += 8224.0f;
                } else {
                    if (D_001703A0->choice < 4) {
                        next = D_001703A0->choice - 2;
                        if (D_001703A0->page == 0) {
                            next = D_001703A0->choice + 2;
                        }
                        D_001703A0->choice = next & 3;
                    } else {
                        next = D_001703A0->choice - 2;
                        if (D_001703A0->page == 0) {
                            next = D_001703A0->choice + 2;
                        }
                        D_001703A0->choice = next | 4;
                    }
                    D_001703A0->page--;
                    D_001703A0->slide += -24544.0f;
                }
            } else {
                if (D_00161808.pressed & 0x20) {
                    if (D_001703A0->choice < 4) {
                        next = D_001703A0->choice - 2;
                        if (D_001703A0->page == 1) {
                            next = D_001703A0->choice + 2;
                        }
                        D_001703A0->choice = next & 3;
                    } else {
                        next = D_001703A0->choice - 2;
                        if (D_001703A0->page == 1) {
                            next = D_001703A0->choice + 2;
                        }
                        D_001703A0->choice = next | 4;
                    }
                    D_001703A0->page++;
                    D_001703A0->slide += 24544.0f;
                } else {
                    next = D_001703A0->choice + 4;
                    if (D_001703A0->page == 1) {
                        next = D_001703A0->choice - 4;
                    }
                    D_001703A0->choice = next;
                    D_001703A0->page--;
                    D_001703A0->slide += -8224.0f;
                }
            }
            D_001703A0->page &= 3;
            if (D_001703A0->slide > 0x10000) {
                D_001703A0->slide -= 0x10000;
            } else if (D_001703A0->slide < -0x10000) {
                D_001703A0->slide += 0x10000;
            }
        }
        D_001703A0->choice &= 7;
        if (D_00161808.pressed & 4) {
            if (gSpecialBattle < 101 || func_0014DBA0(D_001703A0->choice) != 0) {
                if (D_001703A0->choice == 7 && D_001703A0->noEscape == 0) {
                    SePlay(8, 0);
                } else {
                    SePlay(2, 0);
                }
                switch (D_001703A0->page) {
                case 0:
                    D_001703A0->slideTo = 0;
                    break;
                case 1:
                    D_001703A0->slideTo = 0x2020;
                    break;
                case 2:
                    D_001703A0->slideTo = 0x8000;
                    break;
                case 3:
                    D_001703A0->slideTo = -0x5FE0;
                    break;
                }
                if (D_001703A0->page < 2) {
                    D_001703A0->turn = D_001703A0->choice << 14;
                } else {
                    D_001703A0->turn = ((D_001703A0->choice - 2) & 3) << 14;
                }
                D_001703A0->angle = 0;
                D_001703A0->slide = 0;
                switch (D_001703A0->choice) {
                case 0:
                    func_00139648(4, 0);
                    func_00139E18(0x40);
                    break;
                case 1:
                    func_00139648(4, 0);
                    func_00139E18(0x41);
                    break;
                case 2:
                    func_00139E18(0x22);
                    break;
                case 3:
                    func_00139E18(0x23);
                    break;
                case 4:
                    func_0011A2C8(D_001703A0->actor, 0x84);
                    if (D_001703A0->actor->data->kind == 3) {
                        D_001656D0[0] += (f32)Random() * (1.0f / 32768.0f) * 3.0f + 2.0f;
                    }
                    func_00139E18(0);
                    break;
                case 5:
                    func_00139E18(0x45);
                    break;
                case 6:
                    func_00139E18(0x26);
                    break;
                case 7:
                    if (D_001703A0->noEscape != 0) {
                        func_0011A2C8(D_001703A0->actor, 0x88);
                        func_00139E18(0);
                    }
                    break;
                }
            }
        }
        if ((D_00161808.pressed & 0x20000) && (D_0016548D & 0x80)) {
            actor = D_001703A0->actor;
            actor->orderType = 1;
            actor->speed = 1.0f;
            func_0011A2C8(actor, 0x80);
            func_00139E18(0);
        }
        break;
    case 0x22:
    case 0x23:
        result = func_0013F218();
        switch (result) {
        case -1:
            func_00139E18(0x10);
            break;
        case 3:
            func_0011A2C8(D_001703A0->actor, 0x87);
            func_00139E18(0);
            break;
        case 1:
        case 2:
            if (result == 1) {
                D_001703A0->cost = gPartyMoves[D_001703A0->actor->move].cost;
                range = gPartyMoves[D_001703A0->actor->move].range;
                move = &gPartyMoves[D_001703A0->actor->move];
                if ((move->flags & 0x80) && (move->target < 5 || move->target == 8)) {
                    func_00139648(range, 1);
                } else {
                    func_00139648(range, 0);
                }
                func_00139E18(0x43);
            } else {
                data = (u8 *)gItems + gItems[D_001703A0->actor->move].data;
                D_001703A0->cost = *(s16 *)(data + 4);
                range = *(s8 *)(data + 1);
                data = (u8 *)gItems + gItems[D_001703A0->actor->move].data;
                if ((*(s8 *)(data + 0x16) & 0x80) && (*(s8 *)data < 5 || *(s8 *)data == 8)) {
                    func_00139648(range, 1);
                } else {
                    func_00139648(range, 0);
                }
                func_00139E18(0x42);
            }
            switch (range) {
            case 2:
            case 5:
            case 7:
            case 10:
            case 12:
            case 13:
                D_001703A0->targeting = 1;
                D_001703A0->unk84 = 0;
                D_001703A0->unk88 = 0;
                D_001703A0->target = &D_00161B98[*(s32 *)((u8 *)D_001703A0->actor + 0x58)];
                if (range == 7) {
                    D_001703A0->ally = 1;
                } else {
                    D_001703A0->ally = 0;
                }
                break;
            }
            break;
        }
        break;
    case 0x26:
        switch (func_00143570()) {
        case -1:
            func_00139E18(0x10);
            break;
        case 1:
            if ((D_00164F73 & 0xF) || D_001703A0->actor->charged != 0) {
                func_0015A8C0(D_001703A0->actor);
                func_00139E18(0);
            } else {
                func_00139E18(0x10);
            }
            break;
        }
        break;
    case 0x40:
    case 0x41:
        func_00139C10();
        if (D_00161818 & 2) {
            SePlay(3, 0);
            func_00139E18(0x10);
        } else if (D_00161818 & 4) {
            SePlay(2, 0);
            if (D_001703A0->kind == 0x40) {
                func_0011A2C8(D_001703A0->actor, 0x85);
            } else {
                func_0011A2C8(D_001703A0->actor, 0x86);
            }
            if (D_001703A0->actor->data->kind == 3) {
                D_001656D0[0] += (f32)Random() * (1.0f / 32768.0f) * 2.0f + 1.0f;
            }
            func_00139E18(0);
        }
        break;
    case 0x43:
        func_00139C10();
        if (D_00161818 & 2) {
            SePlay(3, 0);
            D_001703A0->busy = 2;
            func_00139E18(0x23);
        } else if (D_00161818 & 4) {
            SePlay(2, 0);
            if (D_001703A0->actor->move >= 0x3D) {
                func_0011A2C8(D_001703A0->actor, 0xA1);
            } else {
                func_0011A2C8(D_001703A0->actor, 0xA0);
            }
            func_00139E18(0);
        }
        break;
    case 0x42:
        func_00139C10();
        if (D_00161818 & 2) {
            SePlay(3, 0);
            D_001703A0->busy = 2;
            func_00139E18(0x22);
        } else if (D_00161818 & 4) {
            SePlay(2, 0);
            func_0011A2C8(D_001703A0->actor, 0xA3);
            func_00139E18(0);
        }
        break;
    case 0x45:
        if (++D_001703A0->timer >= 0x30) {
            D_001703A0->timer = 0;
        }
        if (D_00161808.pressed & 0x40) {
            SePlay(1, 0);
            if (--D_001703A0->spot < 0) {
                D_001703A0->spot = 4;
            }
            D_001703A0->busy = 0;
        } else if (D_00161808.pressed & 0x80) {
            SePlay(1, 0);
            if (++D_001703A0->spot >= 5) {
                D_001703A0->spot = 0;
            }
            D_001703A0->busy = 0;
        }
        if (D_00161808.pressed & 2) {
            SePlay(3, 0);
            func_00139E18(0x10);
        } else if (D_00161808.pressed & 4) {
            SePlay(2, 0);
            actor = D_001703A0->actor;
            actor->orderType = 1;
            actor->x = D_001703A0->spots[D_001703A0->spot].x;
            actor->z = D_001703A0->spots[D_001703A0->spot].z;
            actor->flags |= 0x10;
            actor->speed = D_00161B00[actor->data->kind - 1].speed * 0.0001f;
            func_0011A2C8(actor, 0x80);
            func_00139E18(0);
        }
        break;
    }
}
