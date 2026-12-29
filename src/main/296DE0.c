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
extern s32 _sceCdTrayReqArg;
s32 _sceCdCheckSCmd(s32);
s32 sceSifCallRpc(sceSifClientData *, s32, s32, void *, s32, void *, s32, void *, void *);
void sceSifWriteBackDCache(void *, s32);
void SignalSema(s32);

s32 sceCdTrayReq(s32 arg0, s32 *status) {
    s32 r;
    s32 *p;

    if (_sceCdCheckSCmd(0x1A) == 0) {
        return -1;
    }
    p = &_sceCdTrayReqArg;
    *p = arg0;
    sceSifWriteBackDCache(p, 4);
    if (sceSifCallRpc(&_sceCdSCmdClient, 5, 0, p, 4, _sceCdSCmdRecvBuf, 8, NULL, NULL) < 0) {
        SignalSema(_sceCdSCmdSema);
        return -1;
    }
    if (status != NULL) {
        *status = *(s32 *)UNCACHED(&_sceCdSCmdRecvBuf[1]);
    }
    r = *(s32 *)UNCACHED(_sceCdSCmdRecvBuf);
    SignalSema(_sceCdSCmdSema);
    return r;
}
