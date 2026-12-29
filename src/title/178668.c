#include "common.h"
#include "slots.h"

extern void func_00178780();
extern s32 func_00178B78();
extern s32 TitleMenuUpdate();
extern s32 func_001860A0();
extern s32 D_00187A80;
extern s32 gTitleResult;
extern volatile s32 D_00187C2C;
extern s32 D_0018BA78;

s32 func_00178668(s32 a, s32 b) {
    s32 done;

    func_001860A0();
    (*(s32 (**)(char *))scePrintfSlot)(STR_0018CA80);
    
    (*(s32 (**)(s32))njSetBorderColorSlot)(0);

    gTitleResult = a;
    D_0018BA78 = b;
    func_00178780();
    D_00187A80 = 0;
    do {
        D_00187C2C = 0;
        done = TitleMenuUpdate();
        sdUpdate();
        if (D_00187C2C == 0 && D_00187C2C == 0) {
            do {
            } while (D_00187C2C == 0);
        }
        vmsLcdUpdateBoot();
        njWaitVSync();
    } while (done == 0);
    func_00178B78();
    return gTitleResult;
}
