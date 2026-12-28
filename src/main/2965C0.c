/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

typedef struct {
    u32 header[9];
    void *serve;
} sceSifClientData;

#define UNCACHED(p) ((u32)(p) | 0x20000000)
extern volatile s32 _sceCdNCmdSema;
extern volatile s32 _sceCdSCmdSema;
extern volatile s32 _sceCdCbSema;
extern s32 _sceCdSCmdRecvBuf[];
extern sceSifClientData _sceCdSCmdClient;
s32 _sceCdCheckSCmd(s32);
s32 sceSifCallRpc(sceSifClientData *, s32, s32, void *, s32, void *, s32, void *, void *);
void SignalSema(s32);

s32 sceCdGetDiskType(void) {
    if (_sceCdCheckSCmd(1) == 0) {
        return 0;
    }
    if (sceSifCallRpc(&_sceCdSCmdClient, 3, 0, NULL, 0, _sceCdSCmdRecvBuf, 4, NULL, NULL) < 0) {
        SignalSema(_sceCdSCmdSema);
        return 0;
    }
    SignalSema(_sceCdSCmdSema);
    return *(s32 *)UNCACHED(_sceCdSCmdRecvBuf);
}
