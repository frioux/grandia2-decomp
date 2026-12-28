#include "common.h"
#include "slots.h"

extern s32 func_001793F8(void);
extern void func_00178CC0(void);

void func_0017B410(void) {
    func_00255330();
}

s32 func_0017B438(s32 a) {
    for (;;) {
        if ((*(s32 (**)(s32))func_00254CD0Slot)(a) == 0) {
            return 0;
        }
        if (func_001793F8() == 1) {
            func_00178CC0();
        }
    }
}
