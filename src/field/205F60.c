#include "common.h"
#include "slots.h"

extern s8 gDebugEnabled;
extern s32 gMenuSaveList;

void SaveSlotsClear(void) {
    s32 (*new_var2)(); /* matching quirk */
    s32 (**new_var)(s32, s32, s32); /* matching quirk */
    s32 (*new_var3)(); /* matching quirk */
    s32 new_var4; /* matching quirk */
    new_var = &(*((s32 (**)(s32, s32, s32)) memsetSlot));
    new_var4 = gMenuSaveList;
    if (gDebugEnabled != 0) {
        (*new_var)(new_var4, 0, 0x564);
        return;
    }
    new_var3 = *((s32 (**)()) memsetSlot);
    (new_var2 = new_var3)(new_var4, 0, 0x258);
}
