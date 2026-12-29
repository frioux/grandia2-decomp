#include "common.h"
#include "slots.h"

extern s32 gTitleSaveData;

void CardSetSaveData(s32 arg0) {
    (*(s32 (**)(s32, s32, s32))memcpySlot)(gTitleSaveData, arg0, 0xE84);
}
