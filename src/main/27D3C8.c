/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"
#include "sce_pad.h"

struct ScePadData;
struct ScePadData *_scePadGetDmaStr(s32, s32);
s32 scePadGetFrameCount(s32, s32);

extern ScePadPort _scePadPortTable[2][4];
s32 scePadGetFrameCount(s32 a, s32 b) {
    if (_scePadPortTable[a][b].open == 0) {
        return 0;
    }
    return _scePadGetDmaStr(a, b)->frame;
}
