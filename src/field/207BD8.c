#include "common.h"
#include "slots.h"

extern s32 func_001FA328(void);
extern void func_001F8288(void);

s32 func_00207BD8(s32 a, s32 b, s32 c) {
    s32 result;

    while (func_002550A0() != 0) {
        if (func_001FA328() == 1) {
            func_001F8288();
        }
    }
    result = func_00255538(a, b, c);
    if (result != 0) {
        if (func_001FA328() == 1) {
            func_001F8288();
        }
        return result;
    }
    return 0;
}
