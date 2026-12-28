/* Parked: score 70. The order of the two loads of the last call differs. */
#include "common.h"
#include "slots.h"

extern s32 D_0018F10C;
extern s32 D_0018F118;
extern s32 D_0018F11C;
extern s32 func_00179BA8(void);
extern void func_00178E28(void);
extern void func_00179ED8(void);

s32 func_00185008(s32 arg0) {
    s32 one = 1;

    D_0018F10C = (*(s32 (**)(void))func_00252010Slot)();
    if (func_00179BA8() == one) {
        func_00178E28();
    }
    if (D_0018F10C == 1 || D_0018F10C == 4) {
        func_00179ED8();
        (*(void (**)(s32, s32, s32))func_00252610Slot)(arg0, D_0018F11C, D_0018F118);
        return 2;
    }
    return D_0018F10C;
}
