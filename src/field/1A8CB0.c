#include "common.h"
#include "slots.h"

extern u8 *D_0023A358;
extern u8 *D_0023A3A0;
extern s32 D_0023A3A4;

s32 FieldGetState(void);


void func_001A8CB0(void) {
    if (FieldGetState() != 0) {
        func_00256C38(*(s32 *)(D_0023A358 + 0x660), *(s32 *)(D_0023A358 + 0x664));
    } else if (D_0023A3A4 & 1) {
        func_00256C38(*(s32 *)(D_0023A3A0 + 0x78), *(s32 *)(D_0023A3A0 + 0x7C));
    } else {
        func_00256C38(0, 0);
    }
}
