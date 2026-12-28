/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

extern s32 *D_01147B68;
extern s32 *D_01147B6C;
extern s32 *D_01147B70;

void func_00297BF0(s32 arg0) {
    s32 *temp_a1;
    s32 *temp_v1;
    s32 *temp_v1_2;
    s32 temp_a0;
    temp_a1 = D_01147B68;
    temp_a0 = arg0 | 0x20000000;
    if (temp_a1 != 0) {
        *temp_a1 = *((s32 *) (((u8 *) temp_a0) + 0));
    }
    temp_v1 = D_01147B6C;
    if (temp_v1 != 0) {
        *temp_v1 = *((s32 *) (((u8 *) temp_a0) + 4));
    }
    temp_v1_2 = D_01147B70;
    if (temp_v1_2 != 0) {
        *temp_v1_2 = *((s32 *) (((u8 *) temp_a0) + 0x90));
    }
}
