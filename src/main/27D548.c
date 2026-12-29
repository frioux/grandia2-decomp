/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"
#include "sce_pad.h"

struct ScePadData;
struct ScePadData *_scePadGetDmaStr(s32, s32);
s32 scePadSetReqState(s32, s32, s32);

extern ScePadPort _scePadPortTable[2][4];
s32 scePadSetReqState(s32 arg0, s32 arg1, s32 arg2) {
    if (_scePadPortTable[arg0][arg1].open == 0) {
        return 0;
    }
    _scePadGetDmaStr(arg0, arg1)->reqState = arg2;
    return 1;
}
