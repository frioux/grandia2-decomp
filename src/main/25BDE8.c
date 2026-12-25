#include "common.h"

extern char D_003FCDD8[];
extern void func_002A6A80(char *);
extern void func_0025BEA0(s32, s32);
extern void func_0025BF98(s32, s32, s32, s32);
extern void func_0025C228(s32, s32);
extern void func_0025C320(s32, s32);

void njRotateCameraPositionZ(void) {
    func_002A6A80(D_003FCDD8);
}

void func_0025BDF8(void *arg0, s32 arg1) {
    if (arg1 == 1) {
        func_0025C228(0, *(s32 *)((u8 *)(arg0) + 4));
        func_0025BEA0(0, *(s32 *)((u8 *)(arg0) + 0));
        func_0025C320(0, *(s32 *)((u8 *)(arg0) + 8));
        return;
    }
    func_0025BF98(0, *(s32 *)((u8 *)(arg0) + 0), *(s32 *)((u8 *)(arg0) + 4), *(s32 *)((u8 *)(arg0) + 8));
}
