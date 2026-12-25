#include "common.h"

extern void func_001A1E50(s32);
extern void func_001A2628();
extern void func_001FBA00(s32);

void func_001FBB58(s32 arg0) {
    func_001A1E50(0x10);
    func_001FBA00(arg0);
    func_001A2628();
}
