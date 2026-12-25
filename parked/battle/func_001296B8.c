#include "common.h"

typedef struct {
    u32 time;
    f32 x, y, z;
} Unk16D828;

extern Unk16D828 D_0016D828[];

void func_001296B8(f32 x, f32 y, f32 z) {
    u32 oldest = 0xFFFFFFFF;
    s32 slot = 0;
    s32 i;

    for (i = 0; i < 12; i++) {
        if (D_0016D828[i].time <= 0xFFFFFF) {
            slot = i;
            break;
        }
        if (D_0016D828[i].time < oldest) {
            oldest = D_0016D828[i].time;
            slot = i;
        }
    }
    D_0016D828[slot].time = 0xFFFFFFFF;
    D_0016D828[slot].x = x;
    D_0016D828[slot].y = y;
    D_0016D828[slot].z = z;
}
