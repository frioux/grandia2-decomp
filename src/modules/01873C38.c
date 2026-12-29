#include "common.h"
#include "btl_slots.h"


void func_01873C38(s32 a0) {
    BtlLightFadeStart(0, 0, 32, 0.0f);
    SoundSetVolume(126, 255, 245);
    BtlSchedActFinish(*(s32 *)a0);
}
