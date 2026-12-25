#include "common.h"

typedef struct {
    s32 unk0[3];
    s32 flags;
} W;
extern void func_00290C30(W *, s32);

void func_00290D18(W *w) {
    func_00290C30(w, 4);
    w->flags &= ~1;
}
