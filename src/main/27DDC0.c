/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"
#include "sce_pad.h"

extern ScePadPort _scePadPortTable[2][4];
struct ScePadData;
s32 scePadEnterPressMode(s32, s32);
s32 scePadSetButtonInfo(s32, s32, s32);
s32 scePadEnterPressMode(s32 arg0, s32 arg1) {
    if (_scePadPortTable[arg0][arg1].open == 0) {
        return 0;
    }
    return scePadSetButtonInfo(arg0, arg1, 0xFFF);
}
