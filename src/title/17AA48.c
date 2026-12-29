#include "common.h"
#include "slots.h"

extern s32 D_0018BA78;

void CardSetSaveData(s32 arg0) {
    (*(s32 (**)(s32, s32, s32))memcpySlot)(D_0018BA78, arg0, 0xE84);
}
