#include "common.h"

extern u8 D_0017FBC0[];
extern f32 D_0017FBB0;
extern f32 D_0017FBB4;

u8 *func_0017BAC8(void) {
    return D_0017FBC0;
}

void func_0017BAD8(f32 value) {
    D_0017FBB0 = value;
}

f32 func_0017BAE8(void) {
    return D_0017FBB0;
}

void func_0017BAF8(f32 value) {
    D_0017FBB4 = value;
}

f32 func_0017BB08(void) {
    return D_0017FBB4;
}
