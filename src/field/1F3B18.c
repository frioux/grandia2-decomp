#include "common.h"

extern s32 func_002093F8(s32 *);
extern s32 func_00209718();
extern s32 D_0023A1F0;
extern s32 *D_002471A8;

void func_001F3B18(void) {
    func_002093F8(&D_0023A1F0);
    func_00209718();
    *D_002471A8 = 0;
}

void func_001F3B50(s32 arg0) {
    *D_002471A8 = arg0;
}
