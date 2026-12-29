#include "common.h"
#include "sound_slots.h"

extern SoundWork D_0018C9B0;

void func_001847E8(void) {
    s32 i;
    SoundStatus status;

    for (i = 0; i < D_0018C9B0.slotCount; i++) {
        if (D_0018C9B0.slots[i].used != 0) {
            if ((*(s32 (**)(s32, SoundStatus *))0x10222C)(i, &status) != -3) {
                (*(s32 (**)(s32))0x102240)(i);
            }
        }
    }
}
