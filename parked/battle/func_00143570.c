/* Parked: score 165. The battle options menu input; only the order of the two stores on the way out differs. */
#include "common.h"

typedef struct {
    u32 state;
    u8 unk4[4];
    s32 focus;
    u8 unkC[4];
    s32 result;
    s32 row;
    s32 cursor;
    s32 message;
    s32 wait;
    s32 rows;
    s32 values[5];
} Menu;

typedef struct {
    u8 unk0[0x1E8];
    s32 behaviour;
    u8 unk1EC[0x68];
} Actor;

typedef struct {
    u8 unk0[0x23];
    u8 options;
} Flags;

typedef struct {
    u8 unk0[0x10];
    u32 pressed;
} Pad;

extern Menu *D_00170420;
extern Actor D_00161B18[];
extern Flags D_00164F50;
extern Pad D_00161808;
extern void BattleFree(void *);
extern s32 SePlay(s32, s32);

s32 func_00143570(void) {
    Menu *menu = D_00170420;
    s32 i;

    if (menu->state == 0xFF) {
        if (menu->result == 1) {
            for (i = 0; i < 4; i++) {
                D_00161B18[i].behaviour = menu->values[i];
            }
            D_00164F50.options = menu->values[4];
            for (i = 0; i < 5; i++) {
                if (menu->values[i] != 0) {
                    break;
                }
            }
            if (i < 5) {
                D_00164F50.options |= 0x10;
            }
        }
        BattleFree(menu);
        D_00170420 = 0;
        return menu->result;
    }
    if (menu->state - 0x10 < 0x10) {
        if (menu->focus < 0x20) {
            if (D_00161808.pressed & 0x10) {
                SePlay(1, 0);
                if (--menu->cursor < 0) {
                    menu->cursor = 3;
                } else if (menu->cursor == 3) {
                    menu->cursor = 7;
                }
            } else if (D_00161808.pressed & 0x20) {
                SePlay(1, 0);
                if (++menu->cursor >= 8) {
                    menu->cursor = 4;
                } else if (menu->cursor == 4) {
                    menu->cursor = 0;
                }
            } else if (D_00161808.pressed & 0x40) {
                SePlay(1, 0);
                if ((menu->cursor -= 4) < 0) {
                    menu->cursor += 8;
                }
            } else if (D_00161808.pressed & 0x80) {
                SePlay(1, 0);
                if ((menu->cursor += 4) >= 8) {
                    menu->cursor -= 8;
                }
            }
            if (D_00161808.pressed & 4) {
                SePlay(2, 0);
                if (menu->row >= 2) {
                    menu->values[menu->row - 2] = menu->cursor;
                } else {
                    if (menu->values[4] == 0) {
                        if (menu->cursor != 0) {
                            menu->wait = 0;
                            menu->message = 1;
                        }
                    } else if (menu->cursor == 0) {
                        menu->wait = 0;
                        menu->message = 2;
                    }
                    menu->values[4] = menu->cursor;
                }
                menu->focus = 0x20;
            } else if (D_00161808.pressed & 2) {
                SePlay(3, 0);
                menu->focus = 0x20;
            }
        } else {
            if (D_00161808.pressed & 0x10) {
                SePlay(1, 0);
                if (--menu->row < 0) {
                    if (menu->values[4] == 0) {
                        menu->row = menu->rows + 1;
                    } else {
                        menu->row = 1;
                    }
                }
            } else if (D_00161808.pressed & 0x20) {
                SePlay(1, 0);
                menu->row++;
                if (menu->values[4] == 0) {
                    if (menu->rows + 1 < menu->row) {
                        menu->row = 0;
                    }
                } else if (menu->row >= 2) {
                    menu->row = 0;
                }
            }
            if (D_00161808.pressed & 4) {
                SePlay(2, 0);
                if (menu->row == 0) {
                    menu->state = 0x20;
                    menu->result = 1;
                } else {
                    menu->focus = 0;
                    if (menu->row >= 2) {
                        menu->cursor = menu->values[menu->row - 2];
                    } else {
                        menu->cursor = menu->values[4];
                    }
                }
            } else if (D_00161808.pressed & 2) {
                SePlay(3, 0);
                menu->state = 0x20;
                menu->result = -1;
            }
        }
    }
    return 0;
}
