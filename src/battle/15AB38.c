#include "common.h"
#include "btl_actor.h"

typedef struct  {
    u8 pad0[0x16];
    s8 type;
    s8 target;
    u8 pad18[0x54];
} Move15AB38;
extern Move15AB38 *gPartyMoves;
extern Actor btlUnits[];

s32 AiFindWoundedAlly(f32 ratio) {
    s32 taken[4];
    Actor *unit = btlUnits;
    s32 found = 0;
    s32 best = 0;
    s32 lowest = 99999;
    s32 i;

    for (i = 3; i >= 0; i--) {
        taken[i] = 0;
    }
    for (i = 0; i < 4; i++, unit++) {
        do {
        } while (0);
        if (unit->life == 0xA0) {
            Move15AB38 *move = &gPartyMoves[unit->command];

            if (move->type == 1 && unit->target < 4) {
                if (move->target == 3) {
                    return 0;
                }
                taken[unit->target] = move->type;
            }
        }
    }
    for (i = 0, unit = btlUnits; i < 4; i++, unit++) {
        if (unit->life >= 0x40 && (f32)unit->health / unit->maxHealth <= ratio && taken[i] == 0) {
            if (unit->health < lowest) {
                lowest = unit->health;
                best = i;
            }
            found++;
        }
    }
    return (found << 8) + best;
}
