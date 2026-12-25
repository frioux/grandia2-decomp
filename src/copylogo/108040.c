#include "common.h"

extern u16 D_0010AC9C;
extern s32 D_0010AC90;
extern s32 D_0010AC94;
extern void func_00108858(void);
extern void func_001080E0(void);
extern s32 func_001083E0(void);
extern void func_001083A8(void);

s32 func_00108040(s32 arg0) {
    s32 result;

    func_00108858();
    D_0010AC94 = arg0;
    D_0010AC9C = arg0;
    D_0010AC90 = 0xF0;
    func_001080E0();
    do {
        result = func_001083E0();
        (*(void (**)(void))0x100AB0)();
        if (result == -2) {
            (*(void (**)(void))0x101708)();
        }
    } while (result == 0);
    func_001083A8();
    return 0x10004;
}
