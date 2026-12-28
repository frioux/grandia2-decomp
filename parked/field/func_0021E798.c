/* score 570 - 3 instructions fewer than the disc, so the shape of the code differs */
#include "common.h"

typedef struct {
    s32 count;
    u8 entries[20][0x4C];
} S23B140;

extern S23B140 *D_0023B140;
extern void func_0021E7F8(void);

void *func_0021E798(u8 *arg0) {
    S23B140 *t = (S23B140 *)(((u32)arg0 & 0x1F) ? ((u32)arg0 & ~0x1F) + 0x20 : (u32)arg0);

    D_0023B140 = t;
    t->count = 20;
    func_0021E7F8();
    return t + 1;
}
