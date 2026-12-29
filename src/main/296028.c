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
extern volatile s32 _sceCdInitRunning;
extern s32 _sceCdInitBusy;
extern s32 _sceCdSearchFileBind;
extern s32 _sceCdNCmdBind;
extern s32 D_003F9F70;
extern s32 _sceCdSCmdBind;
extern s32 _sceCdDiskReadyBind;
extern s32 _sceCdSifCmdBind;
extern s32 _sceCdInitBind;
extern s32 _sceCdInitCount;
extern s32 _sceCdThreadId;
extern s32 _sceCdSCmdRecvBuf[];
extern sceSifClientData _sceCdInitClient;
extern s32 _sceCdInitSendBuf;
void _sceCdSemaInit(void);
void _sceCdSemaExit(void);
s32 _sceCdPOffInit(void);
s32 sceCdSyncS(s32);
void printf(const char *, ...);
void sceSifInitRpc(s32);
s32 sceSifBindRpc(sceSifClientData *, u32, s32);
s32 sceSifCallRpc(sceSifClientData *, s32, s32, void *, s32, void *, s32, void *, void *);
void sceSifWriteBackDCache(void *, s32);
s32 GetThreadId(void);
extern char _sceCdInitBindErrFmt[];
extern char _sceCdExitStr[];

s32 sceCdInit(s32 arg0) {
    s32 ret;
    s32 i;
    s32 r1;
    s32 r2;
    s32 r3;
    s32 result;

    if (sceCdSyncS(1) != 0) {
        return 0;
    }
    sceSifInitRpc(0);
    _sceCdThreadId = GetThreadId();
    _sceCdInitRunning = 1;
    _sceCdSearchFileBind = -1;
    _sceCdNCmdBind = -1;
    D_003F9F70 = -1;
    _sceCdSCmdBind = -1;
    _sceCdDiskReadyBind = -1;
    _sceCdSifCmdBind = -1;
    _sceCdInitBind = -1;
    _sceCdInitBusy = -1;
    _sceCdInitCount++;
    while (1) {
        ret = sceSifBindRpc(&_sceCdInitClient, 0x80000592, 0);
        if (ret < 0) {
            if (_sceCdDebug > 0) {
                printf(_sceCdInitBindErrFmt, ret, _sceCdInitCount);
            }
            i = 0x100000;
            do {
                i--;
            } while (i != -1);
        } else if (_sceCdInitClient.serve != 0) {
            _sceCdInitSendBuf = arg0;
            _sceCdInitBind = 0;
            sceSifWriteBackDCache(&_sceCdInitSendBuf, 4);
            ret = sceSifCallRpc(&_sceCdInitClient, 0, 0, &_sceCdInitSendBuf, 4, _sceCdSCmdRecvBuf, 0x10, 0, 0);
            break;
        } else {
            i = 0x100000;
            do {
                i--;
            } while (i != -1);
        }
    }
    if (ret < 0) {
        _sceCdInitRunning = 0;
        return 0;
    }
    r1 = *(s32 *)UNCACHED(&_sceCdSCmdRecvBuf[1]);
    r2 = *(s32 *)UNCACHED(&_sceCdSCmdRecvBuf[2]);
    r3 = *(s32 *)UNCACHED(&_sceCdSCmdRecvBuf[3]);
    result = 1;
    if (r3 != 0xFF) {
        if (r3 == 0xFE) {
            _sceCdDebug = 1;
        } else if (r1 / 256 < 2 || r2 / 256 < 2) {
            result = 2;
        }
    }
    _sceCdInitRunning = 0;
    switch (arg0) {
    case 0:
    case 1:
        break;
    case 5:
        if (_sceCdDebug > 0) {
            printf(_sceCdExitStr);
        }
        _sceCdSemaExit();
        _sceCdNCmdSema = -1;
        _sceCdSCmdSema = -1;
        _sceCdCbSema = -1;
        goto out;
    }
    _sceCdSemaInit();
    _sceCdPOffInit();
out:
    return result;
}
