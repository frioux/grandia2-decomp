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
extern s32 _sceMcGetInfoType;
extern s32 *_sceMcGetInfoFree;
extern s32 *_sceMcGetInfoFormat;
extern u8 _sceMcRecvInfoBuf[];
extern McRecv _sceMcRecvBuf;
s32 sceSifCallRpc(sceSifClientData *, s32, s32, void *, s32, void *, s32, void *, void *);
void sceSifWriteBackDCache(void *, s32);
void _sceMcGetInfoApdx(s32);

s32 sceMcGetInfo(s32 port, s32 slot, s32 *type, s32 *free, s32 *format) {
    s32 ret;

    if (_sceMcCmdNo != 0) {
        return _sceMcCmdNo;
    }
    if (_sceMcClient.serve == 0) {
        return -100;
    }
    _sceMcCmdArg.port = port;
    _sceMcCmdArg.slot = slot;
    _sceMcCmdArg.param = _sceMcRecvInfoBuf;
    if (type != NULL) {
        _sceMcCmdArg.origin = 1;
    } else {
        _sceMcCmdArg.origin = 0;
    }
    if (free != NULL) {
        _sceMcCmdArg.offset = 1;
    } else {
        _sceMcCmdArg.offset = 0;
    }
    if (format != NULL) {
        _sceMcCmdArg.size = 1;
    } else {
        _sceMcCmdArg.size = 0;
    }
    _sceMcGetInfoType = (s32)type;
    _sceMcGetInfoFree = free;
    _sceMcGetInfoFormat = format;
    sceSifWriteBackDCache(_sceMcRecvInfoBuf, 0xC0);
    ret = sceSifCallRpc(&_sceMcClient, 1, 1, &_sceMcCmdArg, 0x30, &_sceMcRecvBuf, 4, _sceMcGetInfoApdx, _sceMcRecvInfoBuf);
    if (ret == 0) {
        _sceMcCmdNo = 1;
    }
    return ret;
}
