#include "common.h"

extern void func_001E3F18(s16 *);
extern s32 func_002075C0(s32, s32, s32);

void func_001EDB40(s16 *arg0) {
    if (func_002075C0(0x19, 0, 1) != 0) {
        func_001E3F18(arg0);
        return;
    }
    *arg0 = 1;
}
