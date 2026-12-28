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
    u8 create[8];
    u8 modify[8];
    u32 size;
    u16 attr;
    u16 reserve1;
    u32 reserve2;
    u32 pdaAplNo;
    char name[32];
} McDir;
typedef struct {
    s32 result;
    s32 mcservVersion;
    s32 mcmanVersion;
} McRecv;

extern s32 _sceMcCmdNo;
extern sceSifClientData _sceMcClient;
extern McName D_01147BF0;
extern McRecv _sceMcRecvBuf;
extern McDir D_01147B80;
char *strncpy(char *, const char *, u32);
s32 sceSifCallRpc(sceSifClientData *, s32, s32, void *, s32, void *, s32, void *, void *);
void FlushCache(s32);

s32 sceMcSetFileInfo(s32 port, s32 slot, const char *name, McDir *info, u32 flags) {
    s32 ret;
    McDir *buf;

    if (_sceMcCmdNo != 0) {
        return _sceMcCmdNo;
    }
    if (_sceMcClient.serve == 0) {
        return -100;
    }
    flags &= 7;
    D_01147BF0.port = port;
    D_01147BF0.slot = slot;
    D_01147BF0.flags = flags;
    buf = &D_01147B80;
    *buf = *info;
    D_01147BF0.table = buf;
    strncpy(D_01147BF0.name, name, 0x3FF);
    D_01147BF0.name[0x3FF] = 0;
    FlushCache(0);
    ret = sceSifCallRpc(&_sceMcClient, 0xE, 1, &D_01147BF0, 0x414, &_sceMcRecvBuf, 4, NULL, NULL);
    if (ret == 0) {
        _sceMcCmdNo = 0xE;
    }
    return ret;
}
