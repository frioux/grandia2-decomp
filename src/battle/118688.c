#include "common.h"

typedef struct {
    u8 pad0[4];
    s32 flying;
    u8 pad8[0x7C];
    f32 height;
    u8 pad88[0x1CC];
} Unit00118688;

typedef struct {
    f32 unk0;
    f32 y;
    f32 unk8;
    f32 radius;
} Sphere00118688;

extern Unit00118688 D_00161B18[];
extern Sphere00118688 *UnitPartPosition(s32, s32);

f32 func_00118688(s32 unit) {
    Sphere00118688 *s;
    f32 top;

    if (D_00161B18[unit].flying != 0) {
        return D_00161B18[unit].height + 100.0f;
    }
    top = 0.0f;
    s = UnitPartPosition(unit, 0);
    while (1) {
        s++;
        if (s->radius <= 0.0f) {
            if (s->radius < 0.0f) {
                return top;
            }
            continue;
        }
            if (top < s->y + s->radius) {
                top = s->y + s->radius;
            }
    }
}
