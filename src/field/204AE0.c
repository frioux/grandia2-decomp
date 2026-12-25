#include "common.h"

extern void *func_00204360();
extern void func_002044B8(s32);
extern void func_00205F60();
extern s32 D_002395C4;

void func_00204AE0(s32 arg0) {
    void *temp_v0;
    temp_v0 = func_00204360();
    if (((u32) (*((u32 *) (((u8 *) temp_v0) + 0x54)))) > 0xDFFFU) {
        *((s32 *) (((u8 *) temp_v0) + 0x4C)) = 0;
        *((u32 *) (((u8 *) temp_v0) + 0x54)) = 0U;
        *((s32 *) (((u8 *) temp_v0) + 0x58)) = 0;
        return;
    }
    func_002044B8(arg0);
    func_00205F60();
    D_002395C4 = 5;
}
