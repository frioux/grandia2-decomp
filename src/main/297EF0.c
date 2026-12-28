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
extern sceSifClientData D_01147B40;
extern McName D_01147BF0;
extern char D_01148100[];
extern McRecv D_01149100;
char *strncpy(char *, const char *, u32);
s32 sceSifCallRpc(sceSifClientData *, s32, s32, void *, s32, void *, s32, void *, void *);
void sceSifWriteBackDCache(void *, s32);
void func_00297E68(s32);

s32 func_00297EF0(s32 port, s32 slot, const char *name, char *cwd) {
    s32 ret;

    if (_sceMcCmdNo != 0) {
        return _sceMcCmdNo;
    }
    if (D_01147B40.serve == 0) {
        return -100;
    }
    D_01147BF0.port = port;
    D_01147BF0.table = D_01148100;
    D_01147BF0.slot = slot;
    strncpy(D_01147BF0.name, name, 0x3FF);
    D_01147BF0.name[0x3FF] = 0;
    sceSifWriteBackDCache(D_01148100, 0x400);
    ret = sceSifCallRpc(&D_01147B40, 0xC, 1, &D_01147BF0, 0x414, &D_01149100, 4, func_00297E68, cwd);
    if (ret == 0) {
        _sceMcCmdNo = 0xC;
    }
    return ret;
}
