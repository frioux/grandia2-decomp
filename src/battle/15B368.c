#include "common.h"
#include "btl_actor.h"

extern Actor btlUnits[];

s32 AiBuffShortfall(s32 which, s32 limit) {
    s32 bonus[4][4];
    s32 short_of = 0;
    s32 i;
    Actor *unit;
    s32 *p;

    for (i = 0, p = bonus[0]; i < 16; i++) {
        *p++ = 0;
    }
    for (i = 0, unit = btlUnits; i < 4; i++, unit++) {
        if (unit->life == 0xA0 && unit->target < 4) {
            if (which & 1 && unit->command == 0x18) {
                bonus[0][unit->target] += 2;
            }
            if (which & 2 && unit->command == 0x12) {
                bonus[1][0]++;
            }
            if (which & 4 && unit->command == 0x1F) {
                bonus[2][unit->target] += 2;
            }
            if (which & 8 && unit->command == 8) {
                bonus[3][0]++;
            }
        }
    }
    bonus[1][1] = bonus[1][2] = bonus[1][3] = bonus[1][0];
    bonus[3][1] = bonus[3][2] = bonus[3][3] = bonus[3][0];
    for (i = 0, unit = btlUnits; i < 4; i++, unit++) {
        if (unit->life >= 0x40) {
            if (which & 1) {
                s32 left = unit->boosts[0] + bonus[0][i] - limit;

                if (left < 0) {
                    short_of -= left;
                }
            }
            if (which & 2) {
                s32 left = unit->boosts[1] + bonus[1][i] - limit;

                if (left < 0) {
                    short_of -= left;
                }
            }
            if (which & 4) {
                s32 left = unit->boosts[2] + bonus[2][i] - limit;

                if (left < 0) {
                    short_of -= left;
                }
            }
            if (which & 8) {
                s32 left = unit->boosts[3] + bonus[3][i] - limit;

                if (left < 0) {
                    short_of -= left;
                }
            }
        }
    }
    return short_of;
}
