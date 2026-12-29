#include "common.h"
#include "slots.h"

extern s32 gFogOn;
extern u8 gScreenDim[];
extern u8 gScreenFade[];
extern u8 D_0023B280[];
extern void func_00222538(u8 *);
extern void WipeUpdate(void);

void func_00221FF0(void) {
    if (gFogOn != 0) {
        njFogEnable();
    } else {
        njFogDisable();
    }
    if (gFogOn != 0) {
        njFogDisable();
    }
    func_00222538(gScreenFade);
    func_00222538(D_0023B280);
    func_00222538(gScreenDim);
    WipeUpdate();
    if (gFogOn != 0) {
        njFogEnable();
    }
}
