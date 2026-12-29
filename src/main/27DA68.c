/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"
#include "sce_pad.h"

struct ScePadData;
struct ScePadData *_scePadGetDmaStr(s32, s32);
void _scePadSendActDirect(s32, s32);
s32 scePadSetActDirect(s32, s32, u8 *);

extern ScePadPort _scePadPortTable[2][4];
s32 scePadSetActDirect(s32 arg0, s32 arg1, u8 *arg2) {
    ScePadActBuf *pkt;
    s32 i;

    if (_scePadGetDmaStr(arg0, arg1)->currentTask != 1) {
        return 0;
    }
    pkt = _scePadPortTable[arg0][arg1].actBuf;
    for (i = 0; i < 6; i++) {
        pkt->data[i] = arg2[i];
    }
    pkt->unk8 = 6;
    pkt->unk4 = 1;
    _scePadSendActDirect(arg0, arg1);
    return 1;
}
