#include "common.h"

void func_00256B20(void) {
}

void func_00256B28(void) {
}

void func_00256B30(void) {
}

typedef struct {
    f32 v[4];
} Vec4;

extern void func_00255878(void);
extern Vec4 D_0040B760[];

void func_00256B38(s32 unused, s32 index, f32 a, f32 b, f32 c, f32 d) {
    D_0040B760[index].v[3] = a;
    D_0040B760[index].v[0] = b;
    D_0040B760[index].v[1] = c;
    D_0040B760[index].v[2] = d;
    func_00255878();
}
