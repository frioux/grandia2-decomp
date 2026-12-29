#include "common.h"

typedef struct {
    u8 pad0[0x38];
    s16 key;
} Item;

typedef struct {
    u32 a;
    u32 size;
} Found;

Found *ChrModelGetMotion(void *item, s16 key);

f32 ChrObjMotionLastFrameMiniGameDraw(Item *item) {
    Found *f = ChrModelGetMotion(item, item->key);

    if (f == 0) {
        return -1.0f;
    }
    return f->size - 2;
}
