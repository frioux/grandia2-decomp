#include "common.h"

void func_00290D50(void *arg0) {
    *(s32 *)((u8 *)(arg0) + 0xC) = (s32) ((*(s32 *)((u8 *)(arg0) + 0xC) | 1) & ~2);
}

typedef struct {
    u8 pad[8];
    void *unk8;
} O;
extern void func_00290C30(O *, void *);
void func_00290D68(O *o) {
    func_00290C30(o, o->unk8);
}
