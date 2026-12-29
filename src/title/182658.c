#include "common.h"

extern void func_00179B70(s32);
extern s32 gTitleCursor;
extern void *titlePad;

void func_00182658(void) {
    if ((*((s32 *) (((u8 *) titlePad) + 0x10))) & 0x10) {
        func_00179B70(1);
        if (gTitleCursor != 0) {
            gTitleCursor -= 1;
        }
    }
    if ((*((s32 *) (((u8 *) titlePad) + 0x10))) & 0x20) {
        func_00179B70(1);
        if (gTitleCursor < 3) {
            gTitleCursor += 1;
        }
    }
}
