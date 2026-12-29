#include "common.h"
#include "slots.h"

extern s32 gCardPorts;
extern volatile s32 D_0018BA7C;
extern s32 CardClearPort(s32);

void CardDeleteFile(void) {
    func_002529F8();
}

void CardMount(s32 arg0) {
    s32 *new_var;
    int new_var2;
    s32 temp_a2;
    void *temp_s0;
    temp_s0 = gCardPorts + (arg0 * 0x5C);
    if ((*((s32 *) (((u8 *) (gCardPorts + (arg0 * 0x5C))) + 0x50))) == 0) {
        temp_a2 = *((s32 *) (((u8 *) temp_s0) + 0x54));
        new_var = (s32 *) (((u8 *) temp_s0) + 0x50);
        if (temp_a2 != 0) {
            new_var2 = D_0018BA7C;
            *((s32 *) (((u8 *) (gCardPorts + (arg0 * 0x5C))) + 0x50)) = (s32) new_var2;
            (*((s32 (**)(s32, s32, s32, s32)) memsetSlot))(new_var2, 0, temp_a2, new_var2);
            func_00253478(arg0, *new_var, *((s32 *) (((u8 *) temp_s0) + 0x54)));
        } else {
            *new_var = 0;
        }
    }
}

s32 EvtScnrInputUpdate(s32 arg0) {
    void *temp_s1;
    temp_s1 = gCardPorts + (arg0 * 0x5C);
    if (((*((s32 *) (((u8 *) temp_s1) + 0x50))) != 0) && (func_002544E8(arg0) == 0)) {
        func_00254C10(arg0);
        *((s32 *) (((u8 *) temp_s1) + 0x50)) = 0;
        return CardClearPort(arg0);
    }
}
