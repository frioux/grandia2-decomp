#include "common.h"

extern s32 D_003F8CC8;
extern s32 D_003F9470;

void func_0028CB20(u32);
s32 func_0028B808(void);
void func_00288C98(s32, s32);
s32 func_0028C830(s32);
u32 func_0028C9E8(s32);
extern u8 D_00400020[];
s32 func_0028B808(void) {
    s32 val = 0;
    u32 code;
    s32 cont;

    do {
        code = func_0028C830(0);
        switch (code) {
        case 0x22:
            cont = 1;
            break;
        case 0x23:
            cont = 1;
            val += 33;
            break;
        case 0:
            {
                u32 v = func_0028C9E8(11);
                if (D_003F9470 != 0 && v == 15) {
                    func_0028CB20(11);
                    cont = 1;
                    break;
                }
            }
            func_00288C98(D_00400020, code);
            D_003F8CC8 = 1;
            return 1;
        default:
            val += code;
            cont = 0;
            break;
        }
    } while (cont);
    return val;
}
