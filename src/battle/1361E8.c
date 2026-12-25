#include "common.h"

extern void func_001333A0();
extern void func_001342B8();
extern void func_00138FF8();
extern s32 func_00133200();
extern s32 func_00133470();
extern s32 func_00134C80();
extern s32 func_00139080();
extern s32 D_0016F668;

void func_001361E8(void) {
    func_001342B8();
    func_001333A0();
    func_00138FF8();
}

void func_00136210(void) {
    s32 temp_v1;
    s32 var_v0;
    int new_var;
    s32 var_v0_2;
    s32 var_v0_3;
    temp_v1 = D_0016F668;
    if (!(temp_v1 & 0x1000)) {
        new_var = 4;
        var_v0 = temp_v1 & new_var;
        if (temp_v1 & 1) {
            func_00133200();
            ;
        }
        var_v0_2 = D_0016F668 & 2;
        if ((D_0016F668 & 4) != 0) {
            func_00134C80();
            ;
        }
        if ((D_0016F668 & 2) != 0) {
            func_00133470();
            var_v0_3 = D_0016F668 & 8;
        }
        var_v0_3 = D_0016F668 & 8;
        if (var_v0_3 != 0) {
            func_00139080();
        }
    }
}
