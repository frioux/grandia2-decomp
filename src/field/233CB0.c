#include "common.h"

void func_00233CB0(void *arg0) {
    void *temp_v1;
    temp_v1 = arg0 + 0x18;
    *((s32 *) (((u8 *) arg0) + 0x18)) = 0;
    *((u32 *) (((u8 *) arg0) + 0)) = 0xFFFFFFFF;
    *((u32 *) (((u8 *) arg0) + 4)) = 0xFFFFFFFF;
    *((s32 *) (((u8 *) arg0) + 8)) = 0;
    *((s32 *) (((u8 *) arg0) + 0xC)) = 0;
    *((s32 *) (((u8 *) temp_v1) + 0x24)) = 0;
    *((s32 *) (((u8 *) arg0) + 0x14)) = 0;
    *((s32 *) (((u8 *) temp_v1) + 8)) = 0;
    *((s32 *) (((u8 *) temp_v1) + 0xC)) = 0;
    *((s32 *) (((u8 *) temp_v1) + 0x10)) = 0;
    *((s32 *) (((u8 *) temp_v1) + 0x14)) = 0;
    *((s32 *) (((u8 *) temp_v1) + 0x18)) = 0;
    *((s32 *) (((u8 *) temp_v1) + 0x1C)) = 0;
    *((s32 *) (((u8 *) temp_v1) + 0x20)) = 0;
    *((s32 *) (((u8 *) temp_v1) + 4)) = 0;
}
