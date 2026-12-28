#include "common.h"

extern s32 D_003F8D38;
extern s32 D_003F8D3C;
extern s32 D_003F8D40;
extern s32 D_003F8D44;
extern s32 D_003F8D48;
extern s32 D_003F8D4C;
extern s32 D_003F8D50;

void func_0028D070(void);
void func_0028D350(void);
u32 func_0028CC38(s32);
void func_0028CFA0(void);
void func_0028D388(void);
void func_0028CFA0(void) {
    s32 *p;

    p = &D_003F8D38;
    *p = func_0028CC38(0xA);
    p = &D_003F8D3C;
    *p = func_0028CC38(3);
    p = &D_003F8D40;
    *p = func_0028CC38(0x10);
    if (D_003F8D3C == 2 || D_003F8D3C == 3) {
        p = &D_003F8D44;
        *p = func_0028CC38(1);
        p = &D_003F8D48;
        *p = func_0028CC38(3);
    }
    if (D_003F8D3C == 3) {
        p = &D_003F8D4C;
        *p = func_0028CC38(1);
        p = &D_003F8D50;
        *p = func_0028CC38(3);
    }
    func_0028D350();
    func_0028D070();
    func_0028D388();
}
