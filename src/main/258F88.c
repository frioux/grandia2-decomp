#include "common.h"

extern void func_002581D8(s32, s32, s32, s32);

void njDrawTriangle2D(s32 a, s32 b, s32 c) {
    func_002581D8(8, a, b, c);
}

typedef struct {
    u8 pad[0xC];
    void *unkC;
} O;
extern void func_00267930(O *, void *);
void func_00258FA0(O *o) {
    func_00267930(o, o->unkC);
}
