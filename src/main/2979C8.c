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
void FlushCache(s32);

s32 func_002979C8(s32 fd, u8 *buf, s32 size) {
    s32 ret;
    s32 n;
    u32 i;
    u32 a;
    u32 b;

    if (_sceMcCmdNo != 0) {
        return _sceMcCmdNo;
    }
    if (D_01147B40.serve == 0) {
        return -100;
    }
    D_01147BC0.fd = fd;
    if (size <= 16) {
        D_01147BC0.origin = size;
        D_01147BC0.size = 0;
        D_01147BC0.buffer = 0;
    } else {
        a = (u32)(buf - 1) & ~0xF;
        b = (u32)buf - 16;
        n = a - b;
        D_01147BC0.buffer = buf + n;
        D_01147BC0.size = size - n;
        do {
        } while (0);
        D_01147BC0.origin = n;
    }
    for (i = 0; i < D_01147BC0.origin; i++) {
        D_01147BC0.data[i] = buf[i];
    }
    FlushCache(0);
    ret = sceSifCallRpc(&D_01147B40, 6, 1, &D_01147BC0, 0x30, &D_01149100, 4, NULL, NULL);
    if (ret == 0) {
        _sceMcCmdNo = 6;
    }
    return ret;
}
