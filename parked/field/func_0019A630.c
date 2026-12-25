#include "common.h"

/* PARKED at score 895: the disc never has cvt.s.w in a branch delay slot (gcc puts it there), and keeps a copy of the size in a1. */

typedef struct {
    u8 pad0[0x32];
    u16 flags;
    u8 pad34[4];
    s16 key;
    u8 pad3A[6];
    f32 frame;
} Item;

typedef struct {
    u32 a;
    u32 size;
} Found;

Found *func_00216FB0(void *item, s16 key);

/* Keeps the animation frame inside its motion. */
void func_0019A630(Item *item) {
    Found *f = func_00216FB0(item, item->key);

    if (f != 0) {
        f32 end;
        u32 size = f->size;

        if (item->flags & 0x800) {
            end = item->frame + 2.0f;
            if (size <= end) {
                item->frame = size - 2.0f;
            }
        } else {
            end = item->frame + 1.0f;
            if (size <= end) {
                item->frame = size - 1.0f;
            }
        }
    }
}
