/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

extern void func_002A60A0();

void func_002A6188(s32 arg0) {
    if (arg0 == 0xA) {
        func_002A60A0(0xD);
        func_002A60A0(0xA);
        return;
    }
    func_002A60A0();
}
