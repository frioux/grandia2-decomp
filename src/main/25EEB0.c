#include "common.h"

extern void FlushCache(s32);
extern void func_002A5458(s32, s32);

void func_0025EEB0(s32 arg0, s32 arg1) {
    FlushCache(0);
    func_002A5458(arg0, arg0 + arg1);
}
