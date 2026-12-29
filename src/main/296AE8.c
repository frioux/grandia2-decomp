/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

typedef struct {
    u32 header[9];
    void *serve;
} sceSifClientData;
typedef struct {
    u8 c[8];
} Str8;

#define UNCACHED(p) ((u32)(p) | 0x20000000)
extern s32 _sceCdDebug;
extern s32 _sceCdSCmdSema;
extern s32 _sceCdSCmdRecvBuf[];
extern sceSifClientData _sceCdSCmdClient;
s32 _sceCdCheckSCmd(s32);
void printf(const char *, ...);
s32 sceSifCallRpc(sceSifClientData *, s32, s32, void *, s32, void *, s32, void *, void *);
void SignalSema(s32);
extern char D_00400490[];
extern char D_004004B0[];

s32 sceCdReadClock(Str8 *out) {
    s32 r;

    if (_sceCdCheckSCmd(0xF) == 0) {
        return 0;
    }
    if (_sceCdDebug > 0) {
        printf(D_00400490);
    }
    if (sceSifCallRpc(&_sceCdSCmdClient, 1, 0, NULL, 0, _sceCdSCmdRecvBuf, 0x10, NULL, NULL) < 0) {
        SignalSema(_sceCdSCmdSema);
        return 0;
    }
    *out = *(Str8 *)UNCACHED(&_sceCdSCmdRecvBuf[1]);
    if (_sceCdDebug > 0) {
        printf(D_004004B0);
    }
    r = *(s32 *)UNCACHED(_sceCdSCmdRecvBuf);
    SignalSema(_sceCdSCmdSema);
    return r;
}

typedef struct {
    u16 id;
    u16 size;
    u8 data[0x80];
} Request;

extern s32 _sceCdNCmdNum;
extern s32 _sceCdNCmdSema;
extern s32 _sceCdNCmdBind;
extern sceSifClientData _sceCdNCmdClient;
extern Request _sceCdApplyNCmdArgs;
extern s32 _sceCdNCmdRecvBuf[];
extern char D_004004D0[];
extern char D_004004E0[];
extern char D_004004F8[];
extern char D_00400508[];
s32 sceCdSync(s32);
void sceSifInitRpc(s32);
s32 sceSifBindRpc(sceSifClientData *, u32, s32);
void sceSifWriteBackDCache(void *, s32);
void *memcpy(void *, const void *, u32);
s32 WaitSema(s32);

/* Send a parameter block to the CD/DVD server. */
s32 sceCdApplyNCmd(u8 id, const void *data, u32 size) {
    s32 i;

    WaitSema(_sceCdNCmdSema);
    _sceCdNCmdNum = 0xE;
    sceCdSync(0);
    if (_sceCdDebug > 0) {
        printf(D_004004D0);
    }
    sceSifInitRpc(0);
    if (_sceCdNCmdBind < 0) {
        for (;;) {
            if (sceSifBindRpc(&_sceCdNCmdClient, 0x80000595, 0) < 0) {
                if (_sceCdDebug > 0) {
                    printf(D_004004E0);
                }
                for (i = 0x100000; i != -1; i--) {
                }
                continue;
            }
            if (_sceCdNCmdClient.serve != 0) {
                _sceCdNCmdBind = 0;
                break;
            }
            for (i = 0x100000; i != -1; i--) {
            }
        }
    }
    _sceCdApplyNCmdArgs.id = id;
    _sceCdApplyNCmdArgs.size = size;
    memcpy(_sceCdApplyNCmdArgs.data, data, size);
    if (_sceCdDebug > 0) {
        printf(D_004004F8);
    }
    sceSifWriteBackDCache(&_sceCdApplyNCmdArgs, 0x84);
    while (sceSifCallRpc(&_sceCdNCmdClient, 0xC, 0, &_sceCdApplyNCmdArgs, 0x84, _sceCdNCmdRecvBuf, 4, NULL, NULL) < 0) {
    }
    if (_sceCdDebug > 0) {
        printf(D_00400508);
    }
    SignalSema(_sceCdNCmdSema);
    return 1;
}
