/* near: one branch lands one instruction later on the disc. */
#include "common.h"

typedef struct  {
    u8 pad0[0x524];
    u8 flags[0x21];
} Script;
extern Script *D_0023A358;

s32 func_002075C0(s32 index, s32 bit, s32 value) {
    if (index >= 0) {
        if (index < 0x21) {
            u8 flags = D_0023A358->flags[index];

            if (value != 0) {
                if ((flags >> bit) & 1) {
                    return 1;
                }
            } else if (!((flags >> bit) & 1)) {
                return 1;
            }
        }
    }
    return 0;
}
