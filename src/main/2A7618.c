#include "common.h"

s32 func_002A7030(s32, s32, s32, s32, s32, s32);
typedef struct {
    u8 pad[0x14];
    s32 x14;
    s32 x18;
    s32 x1C;
    s32 x20;
    s32 x24;
    s32 x28;
} Obj;
Obj *func_002A74F0(s32);
void func_002A7618(Obj *arg0, s32 arg1) {
    Obj *v = func_002A74F0(arg1);
    s32 a = arg0->x14;
    s32 b = arg0->x1C;
    v->x14 = a;
    v->x1C = b;
    v->x20 = 0x8000000C;
    func_002A7030(0x80000008, v, 0x40, arg0->x20, arg0->x24, arg0->x28);
}
