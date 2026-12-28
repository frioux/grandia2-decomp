#include "common.h"

typedef struct {
    u8 pad[0x10];
    s32 unk10;
    s32 unk14;
} S;
S *func_002A2C00(s32, s32);
S *func_002A3080(s32 arg0, s32 arg1) {
    S *p = func_002A2C00(arg0, 1);
    p->unk14 = arg1;
    p->unk10 = 1;
    return p;
}
