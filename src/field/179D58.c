#include "common.h"

extern void *func_001CEE38(s32);
extern void *D_00239834[];

void DebugMoveLeaderHeight(void) {
    void *temp_a0;
    void *temp_v0;
    void *temp_v0_2;
    if (((*((s32 *) (((u8 *) D_00239834[0]) + 0xC))) & 0x200) && ((*((s32 *) (((u8 *) D_00239834[0]) + 8))) & 0x400)) {
        temp_a0 = func_001CEE38(0);
        if ((*((s32 *) (((u8 *) D_00239834[0]) + 8))) & 0x10) {
            temp_v0 = *((void **) (((u8 *) temp_a0) + 0x24));
            *((f32 *) (((u8 *) temp_v0) + 0xC)) = (f32) ((*((f32 *) (((u8 *) temp_v0) + 0xC))) + 10.0f);
        }
        if ((*((s32 *) (((u8 *) D_00239834[0]) + 8))) & 0x20) {
            temp_v0_2 = *((void **) (((u8 *) temp_a0) + 0x24));
            *((f32 *) (((u8 *) temp_v0_2) + 0xC)) = (f32) ((*((f32 *) (((u8 *) temp_v0_2) + 0xC))) - 10.0f);
        }
    }
}
