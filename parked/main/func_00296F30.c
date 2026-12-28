/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
/* score 235 */
#include "common.h"

s32 func_00297228(s32, s32, s32 *, s32);
s64 func_00296F30(s32, s32);
extern u8 D_003F9F98[];

s64 func_00296F30(s32 arg0, s32 arg1) {
    return func_00297228(arg0, D_003F9F98, arg1, 0x9);
}
