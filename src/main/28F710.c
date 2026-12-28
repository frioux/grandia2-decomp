/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

extern void func_0028F518(f32);
extern void func_0028F5C0(s32, s32, f32);
extern void func_0028F668(s32, s32, f32);

void func_0028F710(s32 arg0, s32 arg1, void *arg2) {
    func_0028F518(*((f32 *) (((u8 *) arg2) + 8)));
    func_0028F668(arg0, arg0, *((f32 *) (((u8 *) arg2) + 4)));
    func_0028F5C0(arg0, arg0, *((f32 *) (((u8 *) arg2) + 0)));
}
