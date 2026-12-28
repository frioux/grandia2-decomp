#include "common.h"

extern void func_00232880(u8 *, f32 *, u32);

void func_00214A48(u8 *arg0) {
    f32 size[4];
    f32 v = *(f32 *)(arg0 + 0x14) + *(f32 *)(arg0 + 0x14);

//P
    size[0] = v;
    size[1] = v;
    size[2] = v;
//E
    func_00232880(arg0 + 8, size, 0xFFC0C0C0);
}
