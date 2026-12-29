/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

extern void sceGsPutDispEnv(s32);
extern void sceGsPutDrawEnv(s32);

void sceGsSwapDBuff(s32 arg0, s32 arg1) {
    s32 temp_s0;
    temp_s0 = arg1 & 1;
    sceGsPutDispEnv((temp_s0 * 0x28) + arg0);
    if (temp_s0 != 0) {
        sceGsPutDrawEnv(arg0 + 0x140);
        NO_TAIL_CALL();
        return;
    }
    sceGsPutDrawEnv(arg0 + 0x50);
    NO_TAIL_CALL();
}
