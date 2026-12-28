/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

typedef struct {
    u32 header[9];
    void *serve;
} sceSifClientData;
typedef struct {
    s32 port;
    s32 slot;
    s32 flags;
    s32 maxent;
    void *table;
    char name[0x400];
} McName;
typedef struct {
    s32 result;
    s32 mcservVersion;
    s32 mcmanVersion;
} McRecv;

extern s32 _sceMcCmdNo;
extern sceSifClientData _sceMcClient;
extern McName _sceMcCmdName;
extern McRecv _sceMcRecvBuf;
char *strncpy(char *, const char *, u32);
s32 sceSifCallRpc(sceSifClientData *, s32, s32, void *, s32, void *, s32, void *, void *);

s32 sceMcOpen(s32 port, s32 slot, const char *name, s32 mode) {
    s32 ret;

    if (_sceMcCmdNo != 0) {
        return _sceMcCmdNo;
    }
    if (_sceMcClient.serve == 0) {
        return -100;
    }
    strncpy(_sceMcCmdName.name, name, 0x3FF);
    _sceMcCmdName.port = port;
    _sceMcCmdName.flags = mode;
    _sceMcCmdName.slot = slot;
    _sceMcCmdName.name[0x3FF] = 0;
    ret = sceSifCallRpc(&_sceMcClient, 2, 1, &_sceMcCmdName, 0x414, &_sceMcRecvBuf, 4, NULL, NULL);
    if (ret == 0) {
        _sceMcCmdNo = 2;
    }
    return ret;
}
