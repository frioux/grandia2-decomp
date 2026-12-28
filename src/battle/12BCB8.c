#include "common.h"
#include "slots.h"

extern s32 D_00161800;
extern s32 gSpecialBattle;
extern s32 D_0016D938;

void func_0012BCB8(void) {
    if (D_00161800 != 0 && gSpecialBattle < 0x65) {
        return;
    }
    if (D_0016D938 != 0) {
        (*(s32 (**)(s32 *))njReleaseTextureSlot)(&D_0016D938);
    }
}
