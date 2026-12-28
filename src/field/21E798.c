#include "common.h"

typedef struct {
    s32 count;
    u8 entries[20][0x4C];
} S23B140;

extern S23B140 *D_0023B140;
extern void func_0021E7F8(S23B140 *);

void *func_0021E798(u32 memory) {
    u32 p = memory;
    S23B140 *t;

    p = (p & 0x1F) ? (p & ~0x1F) + 0x20 : p;
    t = (S23B140 *) p;
    D_0023B140 = t;
    p += sizeof(S23B140);
    t->count = 20;
    func_0021E7F8(t);
    return (void *) p;
}
