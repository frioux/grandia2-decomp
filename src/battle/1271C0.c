#include "common.h"

typedef struct {
    u8 pad0[0x48];
    s32 state;
    u8 pad4C[0x34];
    f32 x;
    f32 y;
    f32 z;
    u8 pad8C[0x254 - 0x8C];
} Unk161B18;

extern Unk161B18 D_00161B18[];

f32 func_001271C0(s32 *index, f32 x, f32 z) {
    f32 best = 0.0f;
    s32 i;
    s32 found;
    Unk161B18 *e = D_00161B18;

    for (i = 0; i < 0xC; i++, e++) {
        if (e->state >= 0x40) {
            f32 dx = e->x - x;
            f32 dz = e->z - z;
            f32 d = (*(f32 (**)(f32))0x100A4C)(dx * dx + dz * dz);

            if (best < d) {
                best = d;
                found = i;
            }
        }
    }
    if (index != NULL) {
        *index = found;
    }
    return best;
}
