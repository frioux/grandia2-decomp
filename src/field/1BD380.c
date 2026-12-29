#include "common.h"

extern void MenuMemberPanelsMove(s32 *);
extern s32 D_00237970;
extern s32 D_00237978;

void MenuMemberPanelsInit(void) {
    s32 *var_a0;
    s32 var_v0;
    char new_var;
    D_00237970 = 0x101E;
    var_a0 = &D_00237978;
    new_var = 1;
    var_v0 = 3;
    do {
        *((s32 *) (((u8 *) var_a0) + 0)) = 0;
        var_v0 -= 1;
        *((s32 *) (((u8 *) var_a0) + 4)) = new_var;
        var_a0 += 8;
    }
    while (var_v0 >= 0);
    MenuMemberPanelsMove(var_a0);
}
