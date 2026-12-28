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
extern sceSifClientData D_01147B40;
extern McParam D_01147BC0;
extern McRecv D_01149100;
s32 sceSifCallRpc(sceSifClientData *, s32, s32, void *, s32, void *, s32, void *, void *);

s32 func_002977D0(s32 fd, s32 offset, s32 origin) {
    s32 ret;

    if (_sceMcCmdNo != 0) {
        return _sceMcCmdNo;
    }
    if (D_01147B40.serve == 0) {
        return -100;
    }
    D_01147BC0.fd = fd;
    D_01147BC0.offset = offset;
    D_01147BC0.origin = origin;
    ret = sceSifCallRpc(&D_01147B40, 4, 1, &D_01147BC0, 0x30, &D_01149100, 4, NULL, NULL);
    if (ret == 0) {
        _sceMcCmdNo = 4;
    }
    return ret;
}
