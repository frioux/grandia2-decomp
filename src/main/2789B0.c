#include "common.h"

extern void func_00278020();

s32 func_002789B0(void) {
    func_00278020();
    return 0;
}

typedef struct {
    u32 base;
    u32 start;
    u32 count;
} S;

s32 func_002789D0(S *s, u32 addr) {
    if (addr == ((s->count * 16 + s->start + 0x10) & 0x0FFFFFFF)) {
        return 0;
    }
    return (addr - s->base) >> 11;
}
