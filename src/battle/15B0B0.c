#include "common.h"

#define SLOT(type, address) ((type)*(s32 *)(address))
#define Random() (SLOT(s32 (*)(void), 0x101970)() * 0.000030517578f)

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

s32 func_0015B0B0(s32 which) {
    s32 bonus[4];
    s32 pick;
    s32 count;
    f32 best;
    f32 value;
    Unit *unit;
    s32 i;

    bonus[0] = bonus[1] = bonus[2] = bonus[3] = 0;
    pick = 0;
    count = 0;
    for (i = 0, unit = D_00161B18; i < 4; i++, unit++) {
        if (unit->state == 0xA0 && unit->slot < 4) {
            if (which & 1 && unit->command == 0x18) {
                bonus[unit->slot] += 2;
            } else if (which & 2 && unit->command == 0x12) {
                bonus[0]++;
            } else if (which & 4 && unit->command == 0x1F) {
                bonus[unit->slot] += 2;
            } else if (which & 8 && unit->command == 8) {
                bonus[0]++;
            }
        }
    }
    if (which & 0xA) {
        bonus[1] = bonus[2] = bonus[3] = bonus[0];
    }
    best = which & 0x10 ? -20.0f : 20.0f;
    for (i = 0, unit = D_00161B18; i < 4; i++, unit++) {
        if (unit->state >= 0x40) {
            value = Random() * 0.5f + bonus[i];
            if (which & 1) {
                value += unit->stats[0];
            } else if (which & 2) {
                value += unit->stats[1];
            } else if (which & 4) {
                value += unit->stats[2];
            } else if (which & 8) {
                value += unit->stats[3];
            }
            if (which & 0x10 ? best < value : value < best) {
                pick = i;
                best = value;
                count++;
            }
        }
    }
    return (count << 8) + pick;
}
