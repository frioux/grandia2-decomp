#include "common.h"

void UtilFillWords(s32 *arg0, s32 arg1, s32 arg2) {
    s32 *var_a0;
    s32 var_a1;

    var_a0 = arg0;
    var_a1 = arg1;
    if (var_a1 > 0) {
        do {
            *var_a0 = arg2;
            var_a1 -= 1;
            var_a0 += 1;
        } while (var_a1 > 0);
    }
}

typedef struct {
    u8 pad0[0x4C];
    s32 time;
    u8 pad50[0x48];
    f32 x, y, z;
} Obj10C078;

/* Shakes an offset: nothing on odd steps, the amounts with alternating sign on even. */
void ShakeOffset(Obj10C078 *o, f32 x, f32 y, f32 z) {
    s32 step = o->time / 2;
    s32 phase = step & 3;

    step &= 1;
    if (step) {
        o->x = o->y = o->z = 0.0f;
    } else if (phase < 2) {
        o->x = x;
        o->y = y;
        o->z = z;
    } else {
        o->x = -x;
        o->y = -y;
        o->z = -z;
    }
}

typedef struct {
    s32 keys[5];
    s32 values[1];
} Map165650;

extern Map165650 btlMotionEvents;

/* Looks a key up in the zero-terminated list, giving its value too if asked. */
s32 BtlMotionEventFind(s32 unused, s32 key, s32 *value) {
    s32 *keys = btlMotionEvents.keys;
    s32 *values = keys + 5;

    while (*keys != 0) {
        if (*keys == key) {
            if (value != NULL) {
                *value = *values;
            }
            return 1;
        }
        keys++;
        values++;
    }
    return 0;
}
