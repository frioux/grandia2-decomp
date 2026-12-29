/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

/* volatile in delay slots */
typedef struct {
    u32 header[9];
    void *serve;
} sceSifClientData;

#define UNCACHED(p) ((u32)(p) | 0x20000000)
extern volatile s32 _sceCdNCmdSema;
extern volatile s32 _sceCdSCmdSema;
extern volatile s32 _sceCdCbSema;
extern volatile s32 _sceCdCbCmd;
extern s32 _sceCdSCmdRecvBuf[];
extern sceSifClientData _sceCdSCmdClient;
s32 _sceCdCheckSCmd(s32);
s32 sceSifCallRpc(sceSifClientData *, s32, s32, void *, s32, void *, s32, void *, void *);
void SignalSema(s32);

s32 sceCdGetReadPos(void) {
    s32 *buf;

    if (_sceCdCheckSCmd(0x1E) == 0) {
        return 0;
    }
    buf = _sceCdSCmdRecvBuf;
    _sceCdCbCmd = 8;
    if (sceSifCallRpc(&_sceCdSCmdClient, 0x16, 0, NULL, 0, buf, 4, NULL, NULL) < 0) {
        SignalSema(_sceCdSCmdSema);
        _sceCdCbCmd = 0;
        return 0;
    }
    _sceCdCbCmd = 0;
    SignalSema(_sceCdSCmdSema);
    return *(s32 *)UNCACHED(buf);
}
