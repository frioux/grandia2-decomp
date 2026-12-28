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
void sceSifWriteBackDCache(void *, s32);

s32 sceMcGetDir(s32 port, s32 slot, const char *name, s32 mode, s32 maxent, void *table) {
    s32 ret;

    if (_sceMcCmdNo != 0) {
        return _sceMcCmdNo;
    }
    if (_sceMcClient.serve == 0) {
        return -100;
    }
    _sceMcCmdName.port = port;
    _sceMcCmdName.slot = slot;
    _sceMcCmdName.flags = mode;
    _sceMcCmdName.maxent = maxent;
    _sceMcCmdName.table = table;
    strncpy(_sceMcCmdName.name, name, 0x3FF);
    _sceMcCmdName.name[0x3FF] = 0;
    sceSifWriteBackDCache(table, maxent << 6);
    ret = sceSifCallRpc(&_sceMcClient, 0xD, 1, &_sceMcCmdName, 0x414, &_sceMcRecvBuf, 4, NULL, NULL);
    if (ret == 0) {
        _sceMcCmdNo = 0xD;
    }
    return ret;
}
