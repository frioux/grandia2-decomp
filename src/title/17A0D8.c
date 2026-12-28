#include "common.h"

extern s32 D_00187B28;
extern volatile s32 D_0018BA7C;
extern s32 func_0017A218(s32);

void func_0017A0D8(void) {
    (*(void (**)(void))0x100210)();
}

void func_0017A100(s32 arg0) {
    s32 *new_var;
    int new_var2;
    s32 temp_a2;
    void *temp_s0;
    temp_s0 = D_00187B28 + (arg0 * 0x5C);
    if ((*((s32 *) (((u8 *) (D_00187B28 + (arg0 * 0x5C))) + 0x50))) == 0) {
        temp_a2 = *((s32 *) (((u8 *) temp_s0) + 0x54));
        new_var = (s32 *) (((u8 *) temp_s0) + 0x50);
        if (temp_a2 != 0) {
            new_var2 = D_0018BA7C;
            *((s32 *) (((u8 *) (D_00187B28 + (arg0 * 0x5C))) + 0x50)) = (s32) new_var2;
            (*((s32 (**)(s32, s32, s32, s32)) 0x10199C))(new_var2, 0, temp_a2, new_var2);
            (*((s32 (**)(s32, s32, s32)) 0x100270))(arg0, *new_var, *((s32 *) (((u8 *) temp_s0) + 0x54)));
        } else {
            *new_var = 0;
        }
    }
}

s32 EvtScnrInputUpdate(s32 arg0) {
    void *temp_s1;
    temp_s1 = D_00187B28 + (arg0 * 0x5C);
    if (((*((s32 *) (((u8 *) temp_s1) + 0x50))) != 0) && ((*((s32 (**)(s32)) 0x1002A0))(arg0) == 0)) {
        (*((s32 (**)(s32)) 0x1002A4))(arg0);
        *((s32 *) (((u8 *) temp_s1) + 0x50)) = 0;
        return func_0017A218(arg0);
    }
}
