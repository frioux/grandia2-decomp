#include "common.h"
#include "slots.h"

extern void TexEntryClear(s32);
extern s32 TexEntryFind(s32);

void FieldFreeLoadingSign(void) {
    s32 temp_v0;

    temp_v0 = TexEntryFind(0x1002);
    if (temp_v0 != 0) {
        (*(s32 (**)(s32))njReleaseTextureNumSlot)(temp_v0);
        TexEntryClear(temp_v0);
    }
}

void LightSetColorState(void *arg0, f32 fparg0, f32 fparg1, f32 fparg2) {
    *((f32 *) (((u8 *) arg0) + 0x28)) = fparg0;
    *((f32 *) (((u8 *) arg0) + 0x2C)) = fparg1;
    *((f32 *) (((u8 *) arg0) + 0x30)) = fparg2;
}
