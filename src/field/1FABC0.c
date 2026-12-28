#include "common.h"
#include "slots.h"

extern void func_00233CB0(s32);
extern s32 func_002343D8(s32);

void func_001FABC0(void) {
    s32 temp_v0;

    temp_v0 = func_002343D8(0x1002);
    if (temp_v0 != 0) {
        (*(s32 (**)(s32))njReleaseTextureNumSlot)(temp_v0);
        func_00233CB0(temp_v0);
    }
}

void func_001FAC10(void *arg0, f32 fparg0, f32 fparg1, f32 fparg2) {
    *((f32 *) (((u8 *) arg0) + 0x28)) = fparg0;
    *((f32 *) (((u8 *) arg0) + 0x2C)) = fparg1;
    *((f32 *) (((u8 *) arg0) + 0x30)) = fparg2;
}
