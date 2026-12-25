/* near: the disc leaves a nop after the branch over the unsigned conversion. */
#include "common.h"

typedef struct {
    s32 unk0;
    s32 count;
} Info;

extern Info *func_00216FB0(void *, s16);

f32 func_001F5968(u8 *object) {
    Info *info = func_00216FB0(object, *(s16 *) (object + 0x38));

    if (info == NULL) {
        return -1.0f;
    }
    return (u32) (info->count - 2);
}
