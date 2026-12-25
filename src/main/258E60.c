#include "common.h"

extern s32 D_002E6D28;
extern s32 func_002745D8(s32);
extern void func_00267A20(s32, s32, s32, u64);
extern struct { u64 low : 7; u64 flag : 1; } D_002E74F8;

void func_00258E60(s32 a, s32 b) {
    func_00267A20(func_002745D8(D_002E6D28), b, a, D_002E74F8.flag);
}
