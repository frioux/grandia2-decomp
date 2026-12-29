#include "common.h"
#include "slots.h"

extern s32 gBattleBuffer;

void FieldBattleParamsFree(void) {
    if (gBattleBuffer != 0) {
        (*(s32 (**)(s32))memFreeSlot)(gBattleBuffer);
    }
}
