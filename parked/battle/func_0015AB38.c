/* Parked: score 405. Picks the member to heal; the loop counter and pointer registers are exchanged. */
#include "common.h"

typedef struct {
    u8 pad0[0x16];
    s8 type;
    s8 target;
    u8 pad18[0x54];
} Move15AB38;

typedef struct {
    s32 id;
    u8 pad4[0x44];
    s32 state;
    u8 pad4C[0xC];
    s32 target;
    u8 pad5C[0x1C];
    s32 move;
    u8 pad7C[0xB4];
    s32 max_hp;
    s32 hp;
    u8 pad138[0x11C];
} Unit15AB38;

extern Move15AB38 *gPartyMoves;
extern Unit15AB38 D_00161B18[];

/* The party member most in need of healing: one at or under `ratio` of its hit
 * points that no other healing is already aimed at. Gives the number of such
 * members times 256 plus the one with the fewest points, or 0. */
s32 func_0015AB38(f32 ratio) {
    s32 taken[4];
    Unit15AB38 *unit = D_00161B18;
    s32 found = 0;
    s32 best = 0;
    s32 lowest = 99999;
    s32 i;

    for (i = 3; i >= 0; i--) {
        taken[i] = 0;
    }
    for (i = 0, unit = D_00161B18; i < 4; i++, unit++) {
        if (unit->state == 0xA0) {
            Move15AB38 *move = &gPartyMoves[unit->move];

            if (move->type == 1 && unit->target < 4) {
                if (move->target == 3) {
                    return 0;
                }
                taken[unit->target] = move->type;
            }
        }
    }
    for (i = 0, unit = D_00161B18; i < 4; i++, unit++) {
        if (unit->state >= 0x40 && (f32)unit->hp / (f32)unit->max_hp <= ratio && taken[i] == 0) {
            if (unit->hp < lowest) {
                lowest = unit->hp;
                best = i;
            }
            found++;
        }
    }
    return (found << 8) + best;
}
