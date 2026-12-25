#include "common.h"

extern void func_001780D8();
extern s32 D_00236400;
extern void *D_00239834;
extern s32 D_0023BD00;

void func_00178040(void) {
    s32 temp_v0;

    (*(s32 (**)(s32, s32 *, s32))0x100810)(0x10002, &D_0023BD00, D_00236400);
    if ((*(s32 *)((u8 *)(D_00239834) + 8)) & 0x200) {
        if ((*(s32 *)((u8 *)(D_00239834) + 0x10)) & 0x10000) {
            temp_v0 = D_00236400 + 1;
            D_00236400 = temp_v0;
            if (temp_v0 >= 4) {
                D_00236400 = 0;
            }
        }
    }
    if (D_00236400 == 0) {
        func_001780D8();
    }
}
