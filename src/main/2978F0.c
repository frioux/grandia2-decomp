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
extern u8 _sceMcRecvInfoBuf[];
extern McRecv _sceMcRecvBuf;
s32 sceSifCallRpc(sceSifClientData *, s32, s32, void *, s32, void *, s32, void *, void *);
void sceSifWriteBackDCache(void *, s32);
void _sceMcReadFixAlign(s32);

s32 sceMcRead(s32 fd, void *buf, s32 size) {
    s32 ret;

    if (_sceMcCmdNo != 0) {
        return _sceMcCmdNo;
    }
    if (_sceMcClient.serve == 0) {
        return -100;
    }
    _sceMcCmdArg.fd = fd;
    _sceMcCmdArg.buffer = buf;
    _sceMcCmdArg.size = size;
    _sceMcCmdArg.param = _sceMcRecvInfoBuf;
    sceSifWriteBackDCache(buf, size);
    sceSifWriteBackDCache(_sceMcRecvInfoBuf, 0xC0);
    ret = sceSifCallRpc(&_sceMcClient, 5, 1, &_sceMcCmdArg, 0x30, &_sceMcRecvBuf, 4, _sceMcReadFixAlign, _sceMcRecvInfoBuf);
    if (ret == 0) {
        _sceMcCmdNo = 5;
    }
    return ret;
}
