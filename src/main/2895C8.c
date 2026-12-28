#include "common.h"

extern s32 D_003F8D1C;
extern s32 D_003F8D20;
extern s32 D_003F8D24;
extern s32 D_003F8D28;
extern s32 D_003F8D2C;
extern s32 D_003F8D30;
extern s32 D_003F8D34;

u32 func_0028CC38(s32);
void func_002895C8(void);
void func_002895C8(void) {
    s32 *p;
    s32 *q;

    p = &D_003F8D1C;
    q = &D_003F8D20;
    *p = func_0028CC38(3);
    if ((*q = func_0028CC38(1)) != 0) {
        p = &D_003F8D24;
        *p = func_0028CC38(8);
        q = &D_003F8D28;
        *q = func_0028CC38(8);
        p = &D_003F8D2C;
        *p = func_0028CC38(8);
    }
    p = &D_003F8D30;
    *p = func_0028CC38(0xE);
    q = &D_003F8D34;
    func_0028CC38(1);
    *q = func_0028CC38(0xE);
}
