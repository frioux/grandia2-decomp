#include "common.h"

extern s32 titleSndManager;

s32 SoundGetEmitter(s32 arg0) {
    if ((arg0 < 0) || (arg0 >= *(s32 *)((u8 *)(&titleSndManager) + 0))) {
        return 0;
    }
    return *(s32 *)((u8 *)(&titleSndManager) + 4) + (arg0 * 0x6C);
}
