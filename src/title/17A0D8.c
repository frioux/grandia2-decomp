#include "common.h"
#include "slots.h"

extern s32 gCardPorts;
extern volatile s32 gTitleWorkBuffer;
extern s32 CardClearPort(s32);

void CardDeleteFile(void) {
    mcDeleteFile();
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
            new_var2 = gTitleWorkBuffer;
            *((s32 *) (((u8 *) (gCardPorts + (arg0 * 0x5C))) + 0x50)) = (s32) new_var2;
            (*((s32 (**)(s32, s32, s32, s32)) memsetSlot))(new_var2, 0, temp_a2, new_var2);
            mcMount(arg0, *new_var, *((s32 *) (((u8 *) temp_s0) + 0x54)));
        } else {
            *new_var = 0;
        }
    }
}

s32 CardUnmount(s32 arg0) {
    void *temp_s1;
    temp_s1 = gCardPorts + (arg0 * 0x5C);
    if (((*((s32 *) (((u8 *) temp_s1) + 0x50))) != 0) && (mcStat(arg0) == 0)) {
        mcUnmount(arg0);
        *((s32 *) (((u8 *) temp_s1) + 0x50)) = 0;
        return CardClearPort(arg0);
    }
}
