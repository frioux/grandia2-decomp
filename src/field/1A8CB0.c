#include "common.h"
#include "slots.h"

extern u8 *gSaveData;
extern u8 *gFieldArgData;
extern s32 gFieldProgramArg;

s32 FieldGetState(void);


void MenuApplyScreenOffset(void) {
    if (FieldGetState() != 0) {
        njAdjustDisplay(*(s32 *)(gSaveData + 0x660), *(s32 *)(gSaveData + 0x664));
    } else if (gFieldProgramArg & 1) {
        njAdjustDisplay(*(s32 *)(gFieldArgData + 0x78), *(s32 *)(gFieldArgData + 0x7C));
    } else {
        njAdjustDisplay(0, 0);
    }
}
