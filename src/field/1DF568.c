#include "common.h"

extern s32 func_001DF588(f32, f32);

s32 func_001DF568(void *arg0, f32 fparg0) {
    return func_001DF588(*((f32 *) (((u8 *) arg0) + 0xC)), fparg0);
}
