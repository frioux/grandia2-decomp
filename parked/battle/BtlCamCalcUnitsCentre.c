/* Parked: score 725. The camera focus point; the weight register is another one. */
#include "common.h"

typedef struct  {
    u32 id;
    s32 gone;
    u8 pad8[0x40];
    s32 state;
    u8 pad4C[0xC];
    u32 target;
    u8 pad5C[0x24];
    f32 position[3];
    u8 pad8C[0x34];
    s32 action;
    u8 padC4[4];
    f32 gauge;
    u8 padCC[0x254 - 0xCC];
} Unit00126F88;
extern Unit00126F88 btlUnits[];
extern s32 btlPartyLeft;
extern s32 btlHitStoredDamage[];

void BtlCamCalcUnitsCentre(f32 *x, f32 *z, s16 weighted) {
    f32 total;
    f32 sum_x;
    f32 sum_z;
    Unit00126F88 *unit = btlUnits;
    s32 i;
    sum_x = (sum_z = (total = 0.0f));
    do {
        if (weighted == 0) {
            for (i = 0xB; i >= 0; i--, unit++) {
                if ((unit->state >= 0x40) && (unit->gone == 0)) {
                    total += 1.0f;
                    sum_x += unit->position[0];
                    sum_z += unit->position[2];
                }
            }
        } else {
            s32 extra = 5 - btlPartyLeft;
            for (i = 0; i < 0xC; i++, unit++) {
                if ((unit->state >= 0x40) && (unit->gone == 0)) {
                    f32 pz;
                    f32 px;
                    f32 w;
                    w = unit->gauge;
                    if (w > 1.0f) {
                        w = 1.0f;
                    }
                    if (btlHitStoredDamage[unit->id] > 0) {
                        px = unit->position[0];
                        total += 1.0f;
                        pz = unit->position[2];
                        sum_x += px;
                        sum_z += pz;
                    } else
                        if (unit->action == 2) {
                        if (w == 0.0f) {
                            total += 96.0f;
                            px = unit->position[0];
                            pz = unit->position[2];
                            sum_x += px * 96.0f;
                            sum_z += pz * 96.0f;
                            if (btlUnits[unit->target].state > 0) {
                                total += 144.0f;
                                sum_x += btlUnits[unit->target].position[0] * 144.0f;
                                sum_z += btlUnits[unit->target].position[2] * 144.0f;
                            }
                        } else {
                            w = 1.0f - w;
                            px = unit->position[0];
                            pz = unit->position[2];
                            w = (w * 8.0f) + 16.0f;
                            total += w;
                            sum_x += px * w;
                            sum_z += pz * w;
                        }
                    } else {
                        w = 1.0f - w;
                        px = unit->position[0];
                        pz = unit->position[2];
                        w = (w * 4.0f) + 1.0f;
                        total += w;
                        sum_x += px * w;
                        sum_z += pz * w;
                    }
                    if (i < 4) {
                        w = ((f32) extra) * 2.0f;
                        sum_z += pz * w;
                        total += w;
                        sum_x += px * w;
                    }
                }
            }
        }
    }
    while (0);
    total = 1.0f / total;
    *x = sum_x * total;
    *z = sum_z * total;
}
