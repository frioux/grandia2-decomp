#include "common.h"
#include "slots.h"

extern s32 D_00249510;
extern u8 D_0023B260[];
extern u8 D_0023B270[];
extern u8 D_0023B280[];
extern void func_00222538(u8 *);
extern void func_00229B58(void);

void func_00221FF0(void) {
    if (D_00249510 != 0) {
        njFogEnable();
    } else {
        njFogDisable();
    }
    if (D_00249510 != 0) {
        njFogDisable();
    }
    func_00222538(D_0023B270);
    func_00222538(D_0023B280);
    func_00222538(D_0023B260);
    func_00229B58();
    if (D_00249510 != 0) {
        njFogEnable();
    }
}
