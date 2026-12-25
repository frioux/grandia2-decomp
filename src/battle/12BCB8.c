#include "common.h"

extern s32 D_00161800;
extern s32 gTutorialNumber;
extern s32 D_0016D938;

void func_0012BCB8(void) {
    if (D_00161800 != 0 && gTutorialNumber < 0x65) {
        return;
    }
    if (D_0016D938 != 0) {
        (*(s32 (**)(s32 *))0x1008AC)(&D_0016D938);
    }
}
