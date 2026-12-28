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
extern s32 D_01147B68;
extern s32 *D_01147B6C;
extern s32 *D_01147B70;
extern u8 D_01148040[];
extern McRecv D_01149100;
s32 sceSifCallRpc(sceSifClientData *, s32, s32, void *, s32, void *, s32, void *, void *);
void sceSifWriteBackDCache(void *, s32);
void func_00297BF0(s32);

s32 func_00297C48(s32 port, s32 slot, s32 *type, s32 *free, s32 *format) {
    s32 ret;

    if (_sceMcCmdNo != 0) {
        return _sceMcCmdNo;
    }
    if (D_01147B40.serve == 0) {
        return -100;
    }
    D_01147BC0.port = port;
    D_01147BC0.slot = slot;
    D_01147BC0.param = D_01148040;
    if (type != NULL) {
        D_01147BC0.origin = 1;
    } else {
        D_01147BC0.origin = 0;
    }
    if (free != NULL) {
        D_01147BC0.offset = 1;
    } else {
        D_01147BC0.offset = 0;
    }
    if (format != NULL) {
        D_01147BC0.size = 1;
    } else {
        D_01147BC0.size = 0;
    }
    D_01147B68 = (s32)type;
    D_01147B6C = free;
    D_01147B70 = format;
    sceSifWriteBackDCache(D_01148040, 0xC0);
    ret = sceSifCallRpc(&D_01147B40, 1, 1, &D_01147BC0, 0x30, &D_01149100, 4, func_00297BF0, D_01148040);
    if (ret == 0) {
        _sceMcCmdNo = 1;
    }
    return ret;
}
