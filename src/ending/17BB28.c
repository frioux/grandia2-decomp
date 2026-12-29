#include "common.h"

extern s32 endingSndManager;

s32 SoundGetEmitter(s32 arg0) {
    if ((arg0 < 0) || (arg0 >= *(s32 *)((u8 *)(&endingSndManager) + 0))) {
        return 0;
    }
    return *(s32 *)((u8 *)(&endingSndManager) + 4) + (arg0 * 0x6C);
}
