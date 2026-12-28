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

extern s32 _sceMcCmdNo;
extern sceSifClientData _sceMcClient;
extern McParam _sceMcCmdArg;
extern McRecv _sceMcRecvBuf;
s32 sceSifCallRpc(sceSifClientData *, s32, s32, void *, s32, void *, s32, void *, void *);
void FlushCache(s32);

s32 sceMcWrite(s32 fd, u8 *buf, s32 size) {
    s32 ret;
    s32 n;
    u32 i;
    u32 a;
    u32 b;

    if (_sceMcCmdNo != 0) {
        return _sceMcCmdNo;
    }
    if (_sceMcClient.serve == 0) {
        return -100;
    }
    _sceMcCmdArg.fd = fd;
    if (size <= 16) {
        _sceMcCmdArg.origin = size;
        _sceMcCmdArg.size = 0;
        _sceMcCmdArg.buffer = 0;
    } else {
        a = (u32)(buf - 1) & ~0xF;
        b = (u32)buf - 16;
        n = a - b;
        _sceMcCmdArg.buffer = buf + n;
        _sceMcCmdArg.size = size - n;
        do {
        } while (0);
        _sceMcCmdArg.origin = n;
    }
    for (i = 0; i < _sceMcCmdArg.origin; i++) {
        _sceMcCmdArg.data[i] = buf[i];
    }
    FlushCache(0);
    ret = sceSifCallRpc(&_sceMcClient, 6, 1, &_sceMcCmdArg, 0x30, &_sceMcRecvBuf, 4, NULL, NULL);
    if (ret == 0) {
        _sceMcCmdNo = 6;
    }
    return ret;
}
