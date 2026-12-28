#include "common.h"

extern void (*D_003F9500[11])(void);

void func_0028D070(void);
void func_0028CB20(u32);
u32 func_0028CC38(s32);
void func_0028CDA0(void);
u32 func_0028C9E8(s32);
void func_0028D070(void) {
    u32 code, id;

    func_0028CDA0();
    while ((code = func_0028C9E8(32)) == 0x1B5 || code == 0x1B2) {
        if (code == 0x1B5) {
            func_0028CB20(32);
            id = func_0028CC38(4);
            id = id > 10 ? 0 : id;
            D_003F9500[id]();
            func_0028CDA0();
        } else {
            func_0028CB20(32);
            func_0028CDA0();
        }
    }
}
