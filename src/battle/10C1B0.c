#include "common.h"

typedef struct {
    s32 id;
    u8 pad4[0x54];
    s32 target;             /* +0x58 */
    u8 pad5C[0x24];
    f32 x, y, z;            /* +0x80 */
    u8 pad8C[0x1C];
    s32 facing;             /* +0xA8 */
    u8 padAC[4];
    s32 turning;            /* +0xB0 */
    u8 padB4[0x1A0];
} Unit0010C1B0;

extern Unit0010C1B0 D_00161B18[];

/* Turns a unit towards its target, speeding up and slowing down; returns the
 * angle still to go. */
s32 func_0010C1B0(Unit0010C1B0 *unit) {
    Unit0010C1B0 *target = &D_00161B18[unit->target];
    s32 delta;
    s32 speed;
    f32 distance;

    delta = ((s32)((*(f32 (**)(f32, f32))0x10190C)(target->x - unit->x, target->z - unit->z) * 65536.0 / 6.283184) - unit->facing) & 0xFFFF;
    distance = (*(f32 (**)(f32))0x100A4C)((target->x - unit->x) * (target->x - unit->x) + (target->z - unit->z) * (target->z - unit->z));
    if (distance <= 1.0f) {
        return 0;
    }
    if (delta < 0x8000) {
        if (delta < 0x1000) {
            unit->turning += delta / 64;
        } else {
            unit->turning += 0x40;
        }
        if (unit->turning > 0x400) {
            unit->turning = 0x400;
        }
    } else {
        delta -= 0x10000;
        if (delta >= -0xFFF) {
            unit->turning += delta / 64;
        } else {
            unit->turning -= 0x40;
        }
        if (unit->turning < -0x400) {
            unit->turning = -0x400;
        }
        if (unit->turning < delta) {
            unit->turning = delta;
        }
    }
    speed = unit->turning;
    if (speed > 0) {
        unit->turning = speed - 0x20;
        if (speed - 0x20 < 0) {
            unit->turning = 0;
        }
    } else if (speed < 0) {
        unit->turning = speed + 0x20;
        if (speed + 0x20 > 0) {
            unit->turning = 0;
        }
    }
    speed = unit->turning;
    if (fabsf(delta) < fabsf(speed)) {
        unit->facing = (unit->facing + delta) & 0xFFFF;
    } else {
        unit->facing = (unit->facing + speed) & 0xFFFF;
    }
    delta = ((s32)((*(f32 (**)(f32, f32))0x10190C)(target->x - unit->x, target->z - unit->z) * 65536.0 / 6.283184) - unit->facing) & 0xFFFF;
    if (delta < 0x8000) {
        return delta;
    }
    return delta - 0x10000;
}

/* The same turn with the pace and its limit given. */
s32 func_0010C460(Unit0010C1B0 *unit, s32 rate, s32 limit) {
    Unit0010C1B0 *target = &D_00161B18[unit->target];
    s32 delta;
    s32 speed;
    f32 distance;

    delta = ((s32)((*(f32 (**)(f32, f32))0x10190C)(target->x - unit->x, target->z - unit->z) * 65536.0 / 6.283184) - unit->facing) & 0xFFFF;
    distance = (*(f32 (**)(f32))0x100A4C)((target->x - unit->x) * (target->x - unit->x) + (target->z - unit->z) * (target->z - unit->z));
    if (distance <= 1.0f) {
        return 0;
    }
    if (delta < 0x8000) {
        if (delta < 0x1000) {
            unit->turning += delta / (0x1000 / rate);
        } else {
            unit->turning += rate;
        }
        if (unit->turning > limit) {
            unit->turning = limit;
        }
        if (delta < unit->turning) {
            unit->turning = delta;
        }
    } else {
        delta -= 0x10000;
        if (delta >= -0xFFF) {
            unit->turning += delta / (0x1000 / rate);
        } else {
            unit->turning -= rate;
        }
        if (unit->turning < -limit) {
            unit->turning = -limit;
        }
        if (unit->turning < delta) {
            unit->turning = delta;
        }
    }
    speed = unit->turning;
    if (speed > 0) {
        unit->turning = speed - rate / 2;
        if (speed - rate / 2 < 0) {
            unit->turning = 0;
        }
    } else if (speed < 0) {
        unit->turning = speed + rate / 2;
        if (speed + rate / 2 > 0) {
            unit->turning = 0;
        }
    }
    speed = unit->turning;
    if (fabsf(delta) < fabsf(speed)) {
        unit->facing = (unit->facing + delta) & 0xFFFF;
    } else {
        unit->facing = (unit->facing + speed) & 0xFFFF;
    }
    delta = ((s32)((*(f32 (**)(f32, f32))0x10190C)(target->x - unit->x, target->z - unit->z) * 65536.0 / 6.283184) - unit->facing) & 0xFFFF;
    if (delta < 0x8000) {
        return delta;
    }
    return delta - 0x10000;
}
