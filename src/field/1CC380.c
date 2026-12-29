#include "common.h"
#include "slots.h"

extern void *ChrTrailGet();

f32 PartyDistXZ(s32 arg0, s32 arg1, void *arg2) {
    f32 temp_f0;
    f32 temp_f12;
    void *temp_v0;
    temp_v0 = ChrTrailGet();
    temp_f0 = (*((f32 *) (((u8 *) temp_v0) + 0))) - (*((f32 *) (((u8 *) arg2) + 0)));
    temp_f12 = (temp_f0 * temp_f0) + (((*((f32 *) (((u8 *) temp_v0) + 8))) - (*((f32 *) (((u8 *) arg2) + 8)))) * ((*((f32 *) (((u8 *) temp_v0) + 8))) - (*((f32 *) (((u8 *) arg2) + 8)))));
    if (temp_f12 < 0.01f) {
        return 0.0f;
    }
    return sqrtf(temp_f12);
}
