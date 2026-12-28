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

extern s32 D_0016184C;
extern s32 D_00164B2C;
extern u8 D_001682F0[];
extern u8 D_00168300[];
extern u8 D_00168308[];
extern u8 D_00168310[];
extern u8 D_00168318[];
extern void func_0010E350(s32, s32);
extern void func_0010E3A8(s32, s32, s32);

#define mPrint (*(void (**)(s32, u8 *))0x100810)

/* Debug menu page that switches the radar, damage and information displays. */
void DebugDisplayPage(void) {
    if (D_0016184C & 0x10) {
        if (--D_00164B2C < 0) {
            D_00164B2C = 3;
        }
    } else if (D_0016184C & 0x20) {
        if (++D_00164B2C >= 4) {
            D_00164B2C = 0;
        }
    } else if (D_0016184C & 0xC0) {
        D_0016F668 ^= 1 << D_00164B2C;
    }
    mPrint(0x10007, D_001682F0);
    func_0010E350(2, D_00164B2C + 9);
    mPrint(0x40009, D_00168300);
    mPrint(0x4000A, D_00168308);
    mPrint(0x4000B, D_00168310);
    mPrint(0x4000C, D_00168318);
    func_0010E3A8(0xB, 9, D_0016F668 & 1);
    func_0010E3A8(0xB, 0xA, D_0016F668 & 2);
    func_0010E3A8(0xB, 0xB, D_0016F668 & 4);
    func_0010E3A8(0xB, 0xC, D_0016F668 & 8);
}
