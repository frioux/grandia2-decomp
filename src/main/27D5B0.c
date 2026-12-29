/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"
#include "sce_pad.h"

struct ScePadData;
struct ScePadData *_scePadGetDmaStr(s32, s32);
u8 scePadGetReqState(s32, s32);

extern ScePadPort _scePadPortTable[2][4];
u8 scePadGetReqState(s32 arg0, s32 arg1) {
    if (_scePadPortTable[arg0][arg1].open == 0) {
        return 0;
    }
    return _scePadGetDmaStr(arg0, arg1)->reqState;
}
