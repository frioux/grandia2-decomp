#include "common.h"

typedef struct  {
    u32 time;
    f32 x;
    f32 y;
    f32 z;
} Unk16D828;
extern Unk16D828 D_0016D828[];

void TimedPointPush(f32 x, f32 y, f32 z) {
    Unk16D828 *e = D_0016D828;
    s32 slot = 0;
    u32 oldest = 0xFFFFFFFF;
    s32 i;

    for (i = 0; i < 12; i++, e++) {
        if (e->time <= 0xFFFFFF) {
            slot = i;
            break;
        }
        if (e->time < oldest) {
            oldest = e->time;
            slot = i;
        }
    }
    e = &D_0016D828[slot];
    e->time = 0xFFFFFFFF;
    e->x = x;
    e->y = y;
    e->z = z;
}
