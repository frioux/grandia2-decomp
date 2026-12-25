#include "common.h"

extern void func_00144880();
extern s32 func_00144890(s32 *, s32);
extern s32 D_00161884;
extern s32 D_001657F0;
extern s32 D_00166518;
extern s32 D_00166538;

void func_0010FD10(void) {
    if (D_001657F0 == 0) {
        func_00144880();
        if (D_00161884 >= 0) {
            (*(s32 (**)(s32 *))0x100300)(&D_00166518);
            D_001657F0 = func_00144890(&D_00166538, 0);
        }
    }
}
