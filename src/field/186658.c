#include "common.h"

extern s8 D_00236B7C;
extern void *D_00239834;

void DebugWindowPage(void) {
    s32 *temp_new;
    (*((s32 (**)()) 0x10081C))(0xFFC00000, temp_new);
    (*((s32 (**)(s32, s32 *)) 0x100810))(0x20002, STR_0023DF40);
    temp_new = (s32 *) (((u8 *) D_00239834) + 8);
    if ((*temp_new) & 0x200) {
        if ((*((s32 *) (((u8 *) D_00239834) + 0x10))) & 0x40) {
            D_00236B7C = 0;
        }
        if ((*((s32 *) (((u8 *) D_00239834) + 0x10))) & 0x80) {
            D_00236B7C = 1;
        }
    }
    if (D_00236B7C != 0) {
        (*((s32 (**)(s32, s32 *)) 0x100818))(0x140002, STR_0023DF58);
    } else {
        (*((s32 (**)()) 0x100818))(0x140002, STR_0023DF70);
    }
    (*((s32 (**)()) 0x10081C))(0xFFC0C0C0);
}
