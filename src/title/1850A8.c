#include "common.h"

extern s32 func_00179BA8(void);
extern void func_00178E28(void);

s32 func_001850A8(s32 a, s32 b, s32 c) {
    s32 result;

    while ((*(s32 (**)(void))0x10036C)() != 0) {
        if (func_00179BA8() == 1) {
            func_00178E28();
        }
    }
    result = (*(s32 (**)(s32, s32, s32))0x10038C)(a, b, c);
    if (result != 0) {
        if (func_00179BA8() == 1) {
            func_00178E28();
        }
        return result;
    }
    return 0;
}
