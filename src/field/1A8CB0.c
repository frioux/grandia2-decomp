#include "common.h"

extern u8 *D_0023A358;
extern u8 *D_0023A3A0;
extern s32 D_0023A3A4;

s32 func_00207568(void);

#define send (*(void (**)(s32, s32))0x100408)

void func_001A8CB0(void) {
    if (func_00207568() != 0) {
        send(*(s32 *)(D_0023A358 + 0x660), *(s32 *)(D_0023A358 + 0x664));
    } else if (D_0023A3A4 & 1) {
        send(*(s32 *)(D_0023A3A0 + 0x78), *(s32 *)(D_0023A3A0 + 0x7C));
    } else {
        send(0, 0);
    }
}
