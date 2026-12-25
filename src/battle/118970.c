#include "common.h"

typedef struct {
    u8 pad[0x2C];
    s32 unk2C;
} Unk118970;

extern s32 D_0016CC90;
extern void func_001189D8(s32);

void func_00118970(Unk118970 *p) {
    D_0016CC90 = 0;
    (*(s32 (**)(void))0x10087C)();
    (*(s32 (**)(s32, Unk118970 *, s32))0x1004BC)(0, p, 0);
    func_001189D8(p->unk2C);
    (*(s32 (**)(void))0x10080C)();
}
