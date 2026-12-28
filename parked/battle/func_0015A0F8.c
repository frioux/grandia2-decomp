/* Parked: score 555 (permuter). Like func_0015A338, counting neighbours; register and load order differ. */
#include "common.h"

typedef struct  {
    u8 unk0[0x48];
    s32 state;
    u8 unk4C[0x34];
    f32 x;
    f32 y;
    f32 z;
    u8 unk8C[0x254 - 0x8C];
} Unit;
typedef struct  {
    s32 unk0;
    s32 first;
    s32 second;
} Choice;
extern Unit D_00161B18[];

void func_0015A0F8(Choice *choice, s32 start, s32 end, s32 ascending) {
    f32 best[2];
    Unit *unit = &D_00161B18[start];
    Unit *other;
    s32 i;
    u16 j;
    do {
        best[0] = (best[1] = (!ascending) ? (-1.0f) : (13.0f));
    }
    while (0);
    for (i = start; i < end; i++, unit++) {
        if (unit->state >= 0x40) {
            f32 count = (((s32 (*)()) (*((s32 *) ((short) 0x101970))))(start) * 0.000030517578f) * 0.5f;
            for (j = start, other = &D_00161B18[start]; j < end; j++, other++) {
                if (other->state >= 0x40) {
                    f32 dx = unit->x - other->x;
                    f32 dz = unit->z - other->z;
                    if (((f32 (*)(f32)) (*((s32 *) 0x100A4C)))((dx * dx) + (dz * dz)) < 400.0f) {
                        count += 1.0f;
                    }
                }
            }
            if ((!ascending) ? (best[0] < count) : (count < best[0])) {
                best[1] = best[0];
                best[0] = count;
                choice->second = choice->first;
                (*choice).first = i;
            } else
                if ((!ascending) ? (best[1] < count) : (count < best[1])) {
                best[1] = count;
                choice->second = i;
            }
        }
    }
}
