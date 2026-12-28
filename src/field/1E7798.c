#include "common.h"

typedef struct {
    u8 pad0[0x38];
    s16 key;
} Item;

typedef struct {
    u32 a;
    u32 size;
} Found;

Found *func_00216FB0(void *item, s16 key);

f32 ChrMotGetLastFrame(Item *item) {
    Found *f = func_00216FB0(item, item->key);

    if (f == 0) {
        return -1.0f;
    }
    return f->size - 2;
}
