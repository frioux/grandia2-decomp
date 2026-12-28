#include "common.h"

extern s32 gSndManager;

s32 SndGetEmitter(s32 arg0) {
    if ((arg0 < 0) || (arg0 >= *(s32 *)((u8 *)(&gSndManager) + 0))) {
        return 0;
    }
    return *(s32 *)((u8 *)(&gSndManager) + 4) + (arg0 * 0x6C);
}
