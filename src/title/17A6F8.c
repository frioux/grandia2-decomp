#include "common.h"

extern void *func_00179FA8();
extern void func_0017A100(s32);
extern void func_0017AD90();
extern s32 D_00187B38;

void func_0017A6F8(s32 arg0) {
    void *temp_v0;
    temp_v0 = func_00179FA8();
    if (((u32) (*((u32 *) (((u8 *) temp_v0) + 0x54)))) > 0xDFFFU) {
        *((s32 *) (((u8 *) temp_v0) + 0x4C)) = 0;
        *((u32 *) (((u8 *) temp_v0) + 0x54)) = 0U;
        *((s32 *) (((u8 *) temp_v0) + 0x58)) = 0;
        return;
    }
    func_0017A100(arg0);
    func_0017AD90();
    D_00187B38 = 5;
}
