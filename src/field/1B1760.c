#include "common.h"
#include "field_draw.h"

extern NJS_TEXANIM D_00237D18;
extern void func_001BBD20(s32 n, f32 x, f32 y);
extern void func_001BBC70(NJS_TEXANIM *tanim, s32 n, f32 x, f32 y);

void func_001B1760(void) {
    func_001BBD20(4, 32.0f, 40.0f);
    func_001BBC70(&D_00237D18, 1, 70.0f, 44.0f);
}
