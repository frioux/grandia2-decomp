#include "common.h"
#include "slots.h"

extern s32 func_00179BA8(void);
extern void func_00178E28(void);

s32 func_001850A8(s32 a, s32 b, s32 c) {
    s32 result;

    while (gdFsGetReadingFile() != 0) {
        if (func_00179BA8() == 1) {
            func_00178E28();
        }
    }
    result = gdFsRead(a, b, c);
    if (result != 0) {
        if (func_00179BA8() == 1) {
            func_00178E28();
        }
        return result;
    }
    return 0;
}
