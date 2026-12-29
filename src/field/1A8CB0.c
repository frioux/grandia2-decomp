#include "common.h"
#include "slots.h"

extern u8 *gSaveData;
extern u8 *D_0023A3A0;
extern s32 D_0023A3A4;

s32 FieldGetState(void);


void MenuApplyScreenOffset(void) {
    if (FieldGetState() != 0) {
        njAdjustDisplay(*(s32 *)(gSaveData + 0x660), *(s32 *)(gSaveData + 0x664));
    } else if (D_0023A3A4 & 1) {
        njAdjustDisplay(*(s32 *)(D_0023A3A0 + 0x78), *(s32 *)(D_0023A3A0 + 0x7C));
    } else {
        njAdjustDisplay(0, 0);
    }
}
