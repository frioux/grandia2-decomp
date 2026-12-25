#include "common.h"

extern s32 D_0023A3D8;
extern void func_001F8288(void);
extern void func_001F8490(void);
extern s32 func_001FA328(void);

s32 func_00207950(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    for (;;) {
        if (func_001FA328() == 1) {
            func_001F8288();
        }
        if ((*(s32 (**)(s32, s32, s32, s32)) 0x100030)(arg0, arg1, arg2, arg3) == 0) {
            break;
        }
        if (func_001FA328() == 1) {
            func_001F8288();
        }
        func_001F8490();
//{
        if (++D_0023A3D8 >= 0x15) {
//|
        D_0023A3D8++;
        if (D_0023A3D8 >= 0x15) {
//|
        {
            s32 tries = D_0023A3D8 + 1;

            D_0023A3D8 = tries;
        }
        if (D_0023A3D8 >= 0x15) {
//|
        D_0023A3D8 += 1;
        if (D_0023A3D8 > 0x14) {
//}
            (*(void (**)(s32, s32)) 0x103E34)(1, arg0);
        }
    }
    D_0023A3D8 = 0;
    return 0;
}
