/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

typedef struct {
    u32 header[9];
    void *serve;
} sceSifClientData;
typedef struct {
    u8 c[16];
} Str16;

#define UNCACHED(p) ((u32)(p) | 0x20000000)
extern s32 _sceCdSCmdSema;
extern s32 _sceCdSCmdRecvBuf[];
extern sceSifClientData _sceCdSCmdClient;
s32 _sceCdCheckSCmd(s32);
s32 sceSifCallRpc(sceSifClientData *, s32, s32, void *, s32, void *, s32, void *, void *);
void SignalSema(s32);

s32 func_00296880(Str16 *out, s32 *status) {
    s32 r;

    if (_sceCdCheckSCmd(5) == 0) {
        return 0;
    }
    if (sceSifCallRpc(&_sceCdSCmdClient, 0x1A, 0, NULL, 0, _sceCdSCmdRecvBuf, 0x18, NULL, NULL) < 0) {
        SignalSema(_sceCdSCmdSema);
        return 0;
    }
    *out = *(Str16 *)UNCACHED(&_sceCdSCmdRecvBuf[2]);
    *status = *(s32 *)UNCACHED(&_sceCdSCmdRecvBuf[1]);
    r = *(s32 *)UNCACHED(_sceCdSCmdRecvBuf);
    SignalSema(_sceCdSCmdSema);
    return r;
}
