#include "common.h"

typedef struct {
    u8 unk0[0x48];
    s32 state;
    u8 unk4C[0xC];
    s32 slot;
    u8 unk5C[0x1C];
    s32 command;
    u8 unk7C[0x18C];
    s32 stats[4];
    u8 unk218[0x3C];
} Unit;

extern Unit D_00161B18[];

s32 func_0015B368(s32 which, s32 limit) {
    s32 bonus[4][4];
    s32 short_of = 0;
    s32 i;
    Unit *unit;
    s32 *p;

    for (i = 0, p = bonus[0]; i < 16; i++) {
        *p++ = 0;
    }
    for (i = 0, unit = D_00161B18; i < 4; i++, unit++) {
        if (unit->state == 0xA0 && unit->slot < 4) {
            if (which & 1 && unit->command == 0x18) {
                bonus[0][unit->slot] += 2;
            }
            if (which & 2 && unit->command == 0x12) {
                bonus[1][0]++;
            }
            if (which & 4 && unit->command == 0x1F) {
                bonus[2][unit->slot] += 2;
            }
            if (which & 8 && unit->command == 8) {
                bonus[3][0]++;
            }
        }
    }
    bonus[1][1] = bonus[1][2] = bonus[1][3] = bonus[1][0];
    bonus[3][1] = bonus[3][2] = bonus[3][3] = bonus[3][0];
    for (i = 0, unit = D_00161B18; i < 4; i++, unit++) {
        if (unit->state >= 0x40) {
            if (which & 1) {
                s32 left = unit->stats[0] + bonus[0][i] - limit;

                if (left < 0) {
                    short_of -= left;
                }
            }
            if (which & 2) {
                s32 left = unit->stats[1] + bonus[1][i] - limit;

                if (left < 0) {
                    short_of -= left;
                }
            }
            if (which & 4) {
                s32 left = unit->stats[2] + bonus[2][i] - limit;

                if (left < 0) {
                    short_of -= left;
                }
            }
            if (which & 8) {
                s32 left = unit->stats[3] + bonus[3][i] - limit;

                if (left < 0) {
                    short_of -= left;
                }
            }
        }
    }
    return short_of;
}
