#include "common.h"
#include "slots.h"

extern s32 D_00187C28;
extern s32 D_0018BA80;

void CardClearFileList(void) {
    s32 new_var;
    new_var = D_0018BA80;
    if (D_00187C28 != 0) {
        (*((s32 (**)(s32, s32, s32)) memsetSlot))(new_var, 0, 0x564);
        return;
    }
    (*((s32 (**)()) memsetSlot))(new_var, 0, 0x258);
}
