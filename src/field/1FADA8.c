#include "common.h"
#include "slots.h"

extern s32 gBattleDataBuffer;

void FieldBattleParamsFree(void) {
    if (gBattleDataBuffer != 0) {
        (*(s32 (**)(s32))memFreeSlot)(gBattleDataBuffer);
    }
}
