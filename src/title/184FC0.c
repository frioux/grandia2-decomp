#include "common.h"
#include "slots.h"

extern s32 D_0018F114;
extern s32 D_0018F118;
extern s32 D_0018F11C;
extern s32 func_001793F8(void);
extern void func_00178CC0(void);

void func_00184FC0(s32 a, s32 b, s32 c) {
    D_0018F114 = a;
    D_0018F11C = b;
    D_0018F118 = c;
    (*(s32 (**)(s32, s32, s32))func_00252610Slot)(D_0018F114, D_0018F11C, D_0018F118);
}
