#include "common.h"
#include "slots.h"

extern s32 gMcWork;
extern volatile s32 D_0023A3B0;

void func_00204490(void) {
    mcDeleteFile();
}

void func_002044B8(s32 arg0) {
    int new_var;
    s32 temp_a2;
    void *temp_s0;
    temp_s0 = gMcWork + (arg0 * 0x5C);
    if ((*((s32 *) (((u8 *) temp_s0) + 0x50))) == 0) {
        temp_a2 = *((s32 *) (((u8 *) temp_s0) + 0x54));
        if (temp_a2 != 0) {
            new_var = D_0023A3B0;
            *((s32 *) (((u8 *) temp_s0) + 0x50)) = (s32) new_var;
            (*((s32 (**)(s32, s32, s32, s32)) memsetSlot))(new_var, 0, temp_a2, new_var);
            mcMount(arg0, *((s32 *) (((u8 *) temp_s0) + 0x50)), *((s32 *) (((u8 *) temp_s0) + 0x54)));
        } else {
            *((s32 *) (((u8 *) temp_s0) + 0x50)) = 0;
        }
    }
}
