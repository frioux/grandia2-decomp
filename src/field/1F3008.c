#include "common.h"

extern void *D_0023934C[];

void func_001F3008(s16 arg0) {
    s32 temp_a2;
    void *temp_a1;
    void *temp_v0;
    if (arg0 < (*((s32 *) (((u8 *) D_0023934C[0]) + 0)))) {
        temp_a2 = arg0 * 0x98;
        temp_a1 = temp_a2 + (*((s32 *) (((u8 *) D_0023934C[0]) + 4)));
        if ((*((s8 *) (((u8 *) temp_a1) + 0))) == 0) {
            *((s8 *) (((u8 *) temp_a1) + 0)) = 1;
            *((u16 *) (((u8 *) temp_a1) + 6)) = (u16) ((*((u16 *) (((u8 *) temp_a1) + 6))) | 0x10);
            temp_v0 = temp_a2 + (*((s32 *) (((u8 *) D_0023934C[0]) + 4)));
            *((s16 *) (((u8 *) temp_v0) + 4)) = 0;
            *((s8 *) (((u8 *) temp_v0) + 1)) = 0;
        }
    }
}
