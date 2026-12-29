#include "common.h"
#include "btl_actor.h"

#define SLOT(type, address) ((type)*(s32 *)(address))
#define Random() (SLOT(s32 (*)(void), 0x101970)() * 0.000030517578f)

extern Actor btlUnits[];

s32 AiPickBuffTarget(s32 which) {
    s32 bonus[4];
    s32 pick;
    s32 count;
    f32 best;
    f32 value;
    Actor *unit;
    s32 i;

    bonus[0] = bonus[1] = bonus[2] = bonus[3] = 0;
    pick = 0;
    count = 0;
    for (i = 0, unit = btlUnits; i < 4; i++, unit++) {
        if (unit->life == 0xA0 && unit->target < 4) {
            if (which & 1 && unit->command == 0x18) {
                bonus[unit->target] += 2;
            } else if (which & 2 && unit->command == 0x12) {
                bonus[0]++;
            } else if (which & 4 && unit->command == 0x1F) {
                bonus[unit->target] += 2;
            } else if (which & 8 && unit->command == 8) {
                bonus[0]++;
            }
        }
    }
    if (which & 0xA) {
        bonus[1] = bonus[2] = bonus[3] = bonus[0];
    }
    best = which & 0x10 ? -20.0f : 20.0f;
    for (i = 0, unit = btlUnits; i < 4; i++, unit++) {
        if (unit->life >= 0x40) {
            value = Random() * 0.5f + bonus[i];
            if (which & 1) {
                value += unit->boosts[0];
            } else if (which & 2) {
                value += unit->boosts[1];
            } else if (which & 4) {
                value += unit->boosts[2];
            } else if (which & 8) {
                value += unit->boosts[3];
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
