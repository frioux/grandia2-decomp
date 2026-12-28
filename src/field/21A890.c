#include "common.h"

extern s16 D_0023AF1C;
extern f32 D_0023AF38;
extern f32 D_0023AF40;
extern f32 D_0023AF44;
extern f32 D_0023AF48;
extern s32 func_002220D8(void);

void func_0021A890(s32 arg0, s32 arg1) {
    s32 flags = D_0023AF1C;

    if (flags & 8) {
        (*(void (**)(void))0x10080C)();
    }
    if (flags & 0x20) {
        if (func_002220D8() != 0) {
            (*(void (**)(void))0x100670)();
        }
        if (arg1 != 0) {
            (*(void (**)(f32, f32, f32))0x10334C)(D_0023AF38 * D_0023AF40, D_0023AF38 * D_0023AF44, D_0023AF38 * D_0023AF48);
        }
    }
}
