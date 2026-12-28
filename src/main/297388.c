/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

typedef struct {
    u32 header[9];
    void *serve;
} sceSifClientData;
typedef struct {
    s32 fd;
    s32 port;
    s32 slot;
    s32 size;
    s32 offset;
    s32 origin;
    void *buffer;
    void *param;
    u8 data[16];
} McParam;
typedef struct {
    s32 result;
    s32 mcservVersion;
    s32 mcmanVersion;
} McRecv;

extern sceSifClientData _sceMcClient;
extern McParam _sceMcCmdArg;
extern McRecv _sceMcRecvBuf;
void printf(const char *, ...);
void sceSifInitRpc(s32);
s32 sceSifBindRpc(sceSifClientData *, u32, s32);
s32 sceSifCallRpc(sceSifClientData *, s32, s32, void *, s32, void *, s32, void *, void *);
extern char D_00400628[];
extern char D_00400640[];
extern char D_00400668[];

s32 sceMcInit(void) {
    s32 i;
    s32 r;

    sceSifInitRpc(0);
    while (1) {
        if (sceSifBindRpc(&_sceMcClient, 0x80000400, 0) < 0) {
            printf(D_00400628);
            while (1) {
            }
        }
        if (_sceMcClient.serve != 0) {
            break;
        }
        for (i = 0x100000; i != 0; i--) {
        }
    }
    r = sceSifCallRpc(&_sceMcClient, 0xFE, 0, &_sceMcCmdArg, 0x30, &_sceMcRecvBuf, 0xC, NULL, NULL);
    if (r < 0) {
        _sceMcClient.serve = 0;
        return r - 100;
    }
    if (_sceMcRecvBuf.mcservVersion < 0x20A) {
        printf(D_00400640);
        _sceMcClient.serve = 0;
        return -120;
    }
    if (_sceMcRecvBuf.mcmanVersion < 0x20E) {
        printf(D_00400668);
        _sceMcClient.serve = 0;
        return -121;
    }
    return _sceMcRecvBuf.result;
}
