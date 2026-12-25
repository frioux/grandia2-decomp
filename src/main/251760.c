#include "common.h"

extern void func_00257068(s32, s32, s32);
extern void func_00259598(s32, s32, s32);
extern void func_002595D8(s32 *, s32);
extern void func_00259688();
extern void func_0025AF58(s32);
extern void func_0025C5B0(s32, s32, s32);
extern void func_0025C5D0(s32);
extern u32 func_0025EF40();
extern s32 D_002E5090;

void func_00251760(void) {
    int new_var; /* from the permuter: keeps the compiler from folding the two tests into "< 2" */
    s32 var_a0;
    u32 temp_v0;
    func_0025C5D0(0);
    temp_v0 = func_0025EF40();
    var_a0 = 0x38;
    if ((temp_v0 != (new_var = 2)) && (temp_v0 < 3U)) {
        var_a0 = (temp_v0 == 0) ? (1) : (0x38);
    }
    func_00257068(var_a0, 0, 1);
    func_0025C5B0(0, 0, 0);
    func_00259688(0xFFF3CB00, 0, 0x30D40, 0, 0);
    func_002595D8(&D_002E5090, 0x40);
    func_00259598(0, 0, 0);
    func_0025AF58(0xC);
}
