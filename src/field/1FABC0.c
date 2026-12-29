#include "common.h"
#include "field_light.h"

extern void func_00233CB0(s32);
extern s32 func_002343D8(s32);

void func_001FABC0(void) {
    s32 handle = func_002343D8(0x1002);

    if (handle != 0) {
        (*(s32 (**)(s32))0x1008B4)(handle);
        func_00233CB0(handle);
    }
}

void func_001FAC10(FieldLight *light, f32 x, f32 y, f32 z) {
    light->unk28[0] = x;
    light->unk28[1] = y;
    light->unk28[2] = z;
}
