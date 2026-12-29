#include "common.h"

extern void func_001FBB58(s32);

void OccMovieForward(u8 *object) {
    func_001FBB58(*(s16 *) (object + 0x20));
}
