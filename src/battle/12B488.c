#include "common.h"
#include "battle.h"
#include "slots.h"

extern void func_0012BCB8();
extern s32 btlStartMode;
extern s32 gSpecialBattle;
extern s32 D_16D91C;
extern s32 D_0016D8E8;

void func_0012B488(void) {
    if ((btlStartMode == 0) || (gSpecialBattle >= 0x65)) {
        (*(s32 (**)(s32 *))njReleaseTextureSlot)(&D_16D91C);
    }
    func_0012BCB8();
}

void func_0012B4D0(s32 value) {
    D_0016D8E8 = value;
}
