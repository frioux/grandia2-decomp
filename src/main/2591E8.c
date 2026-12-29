#include "common.h"

extern s32 thMotionGetValue(s32, void *, s32);

void njGetCnkMotionScale(void *arg0, s32 arg1) {
    if (thMotionGetValue(4, arg0, arg1) == 0) {
        *((f32 *) (((u8 *) arg0) + 0)) = 1.0f;
        *((f32 *) (((u8 *) arg0) + 4)) = 1.0f;
        *((f32 *) (((u8 *) arg0) + 8)) = 1.0f;
    }
}
