#include "common.h"
#include "battle.h"
#include "btl_actor.h"
#include "btl_hud.h"


void BtlHudSetVisible(s32 on) {
    if (on == 0) {
        btlHudHideFlags |= 0x1000;
    } else {
        btlHudHideFlags &= 0xFFF;
    }
}
