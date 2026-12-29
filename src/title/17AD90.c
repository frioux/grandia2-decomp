#include "common.h"
#include "slots.h"

extern s32 gTitleDebugMenu;
extern s32 gCardFileList;

void CardClearFileList(void) {
    s32 new_var;
    new_var = gCardFileList;
    if (gTitleDebugMenu != 0) {
        (*((s32 (**)(s32, s32, s32)) memsetSlot))(new_var, 0, 0x564);
        return;
    }
    (*((s32 (**)()) memsetSlot))(new_var, 0, 0x258);
}
