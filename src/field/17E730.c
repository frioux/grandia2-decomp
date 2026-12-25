#include "common.h"

extern s32 D_0023664C;
extern s8 D_00239801;
extern void *D_00239834;

void DebugNindowsPage(void) {
    s32 (*temp_a2)();
    s32 temp_a0;
    s32 var_v1;
    (*((s32 (**)()) 0x100818))(0xA0002, STR_0023CE70, temp_a2);
    if ((*((s32 *) (((u8 *) D_00239834) + 8))) & 0x200) {
        if ((*((s32 *) (((u8 *) D_00239834) + 0x10))) & 0x10) {
            D_0023664C -= 1;
        }
        temp_a0 = *((s32 *) (((u8 *) D_00239834) + 0x10));
        if (temp_a0 & 0x20) {
            D_0023664C += 1;
        }
        var_v1 = D_0023664C;
        if (var_v1 >= 2) {
            D_0023664C = 0;
            var_v1 = 0;
        }
        if (var_v1 < 0) {
            D_0023664C = 1;
            var_v1 = 1;
        }
        if ((var_v1 == 0) && (temp_a0 & 0xC0)) {
            if (D_00239801 == 1) {
                D_00239801 = 0;
            } else {
                D_00239801 = 1;
            }
        }
    }
    (*((s32 (**)()) 0x100818))((D_0023664C + 5) | 0x10000, STR_0023CE78);
    temp_a2 = *((s32 *) 0x100818);
    temp_a2(0x20005, STR_0023CE80);
    if (D_00239801 == 1) {
        (*((s32 (**)()) 0x100818))(0xA0005, STR_0023CE88);
        return;
    }
    (*((s32 (**)()) 0x100818))(0xA0005, STR_0023CE90);
}
