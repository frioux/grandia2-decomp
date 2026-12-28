#include "common.h"

extern s32 D_003F8DC4;
extern s32 D_003F8DC8;
extern s32 D_003F8DCC;
extern s32 D_003F8DD0;
extern s32 D_003F8DD4;
extern s32 D_003F8DD8;

void func_0028D6F0(void);
u32 func_0028CC38(s32);
void func_0028D6F0(void) {
    s32 *p;

    p = &D_003F8DC4;
    *p = func_0028CC38(1);
    p = &D_003F8DC8;
    *p = func_0028CC38(8);
    p = &D_003F8DCC;
    *p = func_0028CC38(1);
    func_0028CC38(7);
    func_0028CC38(1);
    p = &D_003F8DD0;
    *p = func_0028CC38(0x14);
    func_0028CC38(1);
    p = &D_003F8DD4;
    *p = func_0028CC38(0x16);
    func_0028CC38(1);
    p = &D_003F8DD8;
    *p = func_0028CC38(0x16);
}
