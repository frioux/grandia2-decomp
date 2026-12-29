#include "common.h"

extern void *func_00209950(s32);
extern s32 MdlPoolGetModel();
extern void func_0021CCF8();

void *func_00202A00(void) {
    s32 temp_v0_2;
    void *temp_v0;
    temp_v0_2 = MdlPoolGetModel();
    if (temp_v0_2 == 0) {
        return 0;
    }
    temp_v0 = func_00209950(temp_v0_2);
    *((s32 *) (((u8 *) temp_v0) + 4)) = (s32) ((*((s32 *) (((u8 *) temp_v0) + 4))) & (~3));
    *((u16 *) (((u8 *) temp_v0) + 0x32)) = (u16) (((*((u16 *) (((u8 *) temp_v0) + 0x32))) | 0x800) & 0xFFE7);
    func_0021CCF8(*((s32 *) (((u8 *) temp_v0) + 0x2C)), temp_v0 + 0x54, temp_v0 + 0x60);
    return temp_v0;
}
