#include "common.h"
#include "slots.h"

extern void CardStartMount(s32);
extern void CardShowMessage(s32);
extern void func_0017B9B8();
extern void func_0017BDC8(s32);
extern void func_001826E0();
extern s32 D_00187C78;
extern s32 D_00187CB8;

void CardScreenOpen(void) {
    D_00187CB8 = 1;
    func_001826E0();
    func_0017B9B8();
    func_0017BDC8(0);
    CardShowMessage(0);
    mcInit(0, 0, 0, 0);
    CardStartMount(D_00187C78);
}

extern s8 gTitleFading;
extern s32 gTitleCursor;
extern u8 gTitleState;
extern void CardClosePort(s32 x);
extern s32 FadeBegin(s32 mode);

void CardScreenClose(void) {
    CardClosePort(D_00187C78);
    if (gTitleFading != -1) {
        gTitleCursor = 1;
        D_00187CB8 = 0;
        gTitleState = 6;
        FadeBegin(1);
    } else {
        gTitleState |= 0xF0;
    }
}
