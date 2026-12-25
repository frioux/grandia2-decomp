#include "common.h"

extern s32 D_002480D4;
extern s32 D_002480D8;
extern s32 D_002480DC;
extern s32 func_001793F8(void);
extern void func_00178CC0(void);

void func_00207AB0(s32 a, s32 b, s32 c) {
    D_002480D4 = a;
    D_002480DC = b;
    D_002480D8 = c;
    (*(s32 (**)(s32, s32, s32))0x10003C)(D_002480D4, D_002480DC, D_002480D8);
}
