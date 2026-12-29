/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

typedef struct {
    u32 header[9];
    void *serve;
} sceSifClientData;

#define UNCACHED(p) ((u32)(p) | 0x20000000)
extern s32 _sceCdDebug;
extern volatile s32 _sceCdNCmdSema;
extern volatile s32 _sceCdSCmdSema;
extern volatile s32 _sceCdCbSema;
extern s32 _sceCdDiskReadyBind;
extern s32 _sceCdSCmdRecvBuf[];
extern sceSifClientData _sceCdDiskReadyClient;
extern s32 _sceCdDiskReadySendBuf;
void _sceCdSemaInit(void);
s32 sceCdSyncS(s32);
void printf(const char *, ...);
void sceSifInitRpc(s32);
s32 sceSifBindRpc(sceSifClientData *, u32, s32);
s32 sceSifCallRpc(sceSifClientData *, s32, s32, void *, s32, void *, s32, void *, void *);
void sceSifWriteBackDCache(void *, s32);
void SignalSema(s32);
s32 PollSema(s32);
extern char _sceCdDiskReadyStartStr[];
extern char _sceCdDiskReadyBindErrStr[];
extern char _sceCdDiskReadyEndStr[];

s32 sceCdDiskReady(s32 arg0) {
    s32 i;
    s32 *buf;

    if (_sceCdDebug > 0) {
        printf(_sceCdDiskReadyStartStr);
    }
    _sceCdSemaInit();
    if (_sceCdSCmdSema != PollSema(_sceCdSCmdSema)) {
        return 6;
    }
    if (sceCdSyncS(1) != 0) {
        SignalSema(_sceCdSCmdSema);
        return (arg0 != 8) ? 6 : -1;
    }
    do {
        sceSifInitRpc(0);
        i = _sceCdDiskReadyBind;
    } while (0);
    if (i < 0) {
        while (1) {
            if (sceSifBindRpc(&_sceCdDiskReadyClient, 0x8000059A, 0) < 0) {
                if (_sceCdDebug > 0) {
                    printf(_sceCdDiskReadyBindErrStr);
                }
                for (i = 0x100000; i != -1; i--) {
                }
                continue;
            }
            if (_sceCdDiskReadyClient.serve != 0) {
                break;
            }
            for (i = 0x100000; i != -1; i--) {
            }
        }
        _sceCdDiskReadyBind = 0;
    }
    _sceCdDiskReadySendBuf = arg0;
    sceSifWriteBackDCache(&_sceCdDiskReadySendBuf, 4);
    buf = _sceCdSCmdRecvBuf;
    if (sceSifCallRpc(&_sceCdDiskReadyClient, 0, 0, &_sceCdDiskReadySendBuf, 4, buf, 4, NULL, NULL) < 0) {
        SignalSema(_sceCdSCmdSema);
        return (arg0 != 8) ? 6 : -1;
    }
    if (_sceCdDebug > 0) {
        printf(_sceCdDiskReadyEndStr);
    }
    SignalSema(_sceCdSCmdSema);
    return *(s32 *)UNCACHED(buf);
}
