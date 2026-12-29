/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

typedef struct {
    u32 header[9];
    void *serve;
} sceSifClientData;

#define UNCACHED(p) ((u32)(p) | 0x20000000)
extern s32 _sceCdSCmdSema;
extern s32 _sceCdSCmdRecvBuf[];
extern sceSifClientData _sceCdSCmdClient;
extern s32 _sceCdThreadPriorityArg;
s32 _sceCdCheckSCmd(s32);
s32 sceSifCallRpc(sceSifClientData *, s32, s32, void *, s32, void *, s32, void *, void *);
void sceSifWriteBackDCache(void *, s32);
void SignalSema(s32);

s32 sceCdChangeThreadPriority(s32 arg0) {
    s32 r;
    s32 *p;

    if (_sceCdCheckSCmd(0x23) == 0) {
        return -1;
    }
    p = &_sceCdThreadPriorityArg;
    *p = arg0;
    sceSifWriteBackDCache(p, 4);
    if (sceSifCallRpc(&_sceCdSCmdClient, 0x23, 0, p, 4, _sceCdSCmdRecvBuf, 4, NULL, NULL) < 0) {
        SignalSema(_sceCdSCmdSema);
        return -1;
    }
    r = *(s32 *)UNCACHED(_sceCdSCmdRecvBuf);
    SignalSema(_sceCdSCmdSema);
    return r;
}
