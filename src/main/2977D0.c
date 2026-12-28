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

s32 sceMcSeek(s32 fd, s32 offset, s32 origin) {
    s32 ret;

    if (_sceMcCmdNo != 0) {
        return _sceMcCmdNo;
    }
    if (_sceMcClient.serve == 0) {
        return -100;
    }
    _sceMcCmdArg.fd = fd;
    _sceMcCmdArg.offset = offset;
    _sceMcCmdArg.origin = origin;
    ret = sceSifCallRpc(&_sceMcClient, 4, 1, &_sceMcCmdArg, 0x30, &_sceMcRecvBuf, 4, NULL, NULL);
    if (ret == 0) {
        _sceMcCmdNo = 4;
    }
    return ret;
}
