/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"
#include "sce_sif.h"

#define UNCACHED(p) ((u32)(p) | 0x20000000)
extern volatile s32 _sceCdNCmdSema;
extern volatile s32 _sceCdSCmdSema;
extern volatile s32 _sceCdCbSema;
extern s32 _sceCdSCmdRecvBuf[];
extern sceSifClientData _sceCdSCmdClient;
s32 _sceCdCheckSCmd(s32);
s32 sceSifCallRpc(sceSifClientData *, s32, s32, void *, s32, void *, s32, void *, void *);
void SignalSema(s32);

s32 sceCdGetError(void) {
    if (_sceCdCheckSCmd(3) == 0) {
        return -1;
    }
    if (sceSifCallRpc(&_sceCdSCmdClient, 4, 0, NULL, 0, _sceCdSCmdRecvBuf, 4, NULL, NULL) < 0) {
        SignalSema(_sceCdSCmdSema);
        return -1;
    }
    SignalSema(_sceCdSCmdSema);
    return *(s32 *)UNCACHED(_sceCdSCmdRecvBuf);
}
