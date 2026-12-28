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
extern McName D_01147BF0;
extern char _sceMcCurDirBuf[];
extern McRecv _sceMcRecvBuf;
char *strncpy(char *, const char *, u32);
s32 sceSifCallRpc(sceSifClientData *, s32, s32, void *, s32, void *, s32, void *, void *);
void sceSifWriteBackDCache(void *, s32);
void _sceMcChdirApdx(s32);

s32 sceMcChdir(s32 port, s32 slot, const char *name, char *cwd) {
    s32 ret;

    if (_sceMcCmdNo != 0) {
        return _sceMcCmdNo;
    }
    if (_sceMcClient.serve == 0) {
        return -100;
    }
    D_01147BF0.port = port;
    D_01147BF0.table = _sceMcCurDirBuf;
    D_01147BF0.slot = slot;
    strncpy(D_01147BF0.name, name, 0x3FF);
    D_01147BF0.name[0x3FF] = 0;
    sceSifWriteBackDCache(_sceMcCurDirBuf, 0x400);
    ret = sceSifCallRpc(&_sceMcClient, 0xC, 1, &D_01147BF0, 0x414, &_sceMcRecvBuf, 4, _sceMcChdirApdx, cwd);
    if (ret == 0) {
        _sceMcCmdNo = 0xC;
    }
    return ret;
}
