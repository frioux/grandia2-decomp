#include "common.h"

extern s32 SndAlloc(s16);
extern s32 SndPlayAt(s32, s16, s32);
extern void SndFree(s32);

s32 func_001D6F60(s16 arg0, s32 arg1) {
    s32 temp_v0;

    temp_v0 = SndAlloc(arg0);
    if (SndPlayAt(temp_v0, arg0, arg1) == -8) {
        SndFree(temp_v0);
    }
    return temp_v0;
}
