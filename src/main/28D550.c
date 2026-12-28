#include "common.h"

extern s32 D_003F9460;
extern s32 D_003F9464;

u32 func_0028CC38(s32);
void func_0028D550(void);
void func_00288CC8(s32);
void func_0028C6A8(u32);
void func_0028C6D8(void);
extern u8 D_00400130[];
extern u8 D_00400158[];
void func_0028D550(void) {
    s32 *p;

    p = &D_003F9460;
    if ((*p = func_0028CC38(1)) != 0) {
        func_0028C6D8();
        func_0028C6A8(0x50000000);
        func_0028C6D8();
    }
    p = &D_003F9464;
    if ((*p = func_0028CC38(1)) != 0) {
        func_0028C6D8();
        func_0028C6A8(0x58000000);
        func_0028C6D8();
    }
    if (func_0028CC38(1) != 0) {
        func_00288CC8(D_00400130);
    }
    if (func_0028CC38(1) != 0) {
        func_00288CC8(D_00400158);
    }
}
