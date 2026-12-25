#include "common.h"

extern s32 func_00255860(s32);
extern s32 D_401E20;

void func_00252678(void) {
}

void func_00252680(void) {
}

void func_00252688(void *arg0) {
    u8 *temp_new;
    temp_new = (u8 *) ((s32 *) (((u8 *) (&D_401E20)) + ((*((s32 *) (((u8 *) arg0) + 0xC))) * 0x7C)));
    func_00255860(*((s32 *) (((u8 *) ((s32 *) (((u8 *) (&D_401E20)) + ((*((s32 *) (((u8 *) arg0) + 0xC))) * 0x7C)))) + 0x38)));
    *((s8 *) (((u8 *) arg0) + 1)) = 1;
}
