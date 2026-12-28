/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"
#include "sce_sif.h"
#include "sce_pad.h"

struct ScePadData;
struct ScePadData *_scePadGetDmaStr(s32, s32);
s32 scePadInfoMode(s32, s32, s32, s32);

extern ScePadPort _scePadPortTable[2][4];
typedef struct {
    u8 pad0[0x50];
    u16 f50[10];
    u8 f64;
    u8 f65;
    u8 pad66[2];
    u8 f68;
    u8 f69;
    u8 pad6A[7];
    u8 f71;
    u8 f72;
} Info;
s32 scePadInfoMode(s32 arg0, s32 arg1, s32 kind, s32 idx) {
    Info *p;

    if (_scePadPortTable[arg0][arg1].open == 0) {
        return 0;
    }
    p = _scePadGetDmaStr(arg0, arg1);
    if (p->f72 != 1) {
        return 0;
    }
    if (p->f71 == 2) {
        return 0;
    }
    switch (kind) {
    case 1:
        if (p->f65 == 0xF3) {
            return 0;
        }
        return p->f65 >> 4;
    case 2:
        if (p->f64 == 1) {
            return 0;
        }
        return p->f50[p->f69];
    case 3:
        if (p->f64 == 1) {
            return 0;
        }
        return p->f69;
    case 4:
        if (p->f64 == 1) {
            return 0;
        }
        if (idx == -1) {
            return p->f68;
        }
        if (idx < p->f68) {
            return p->f50[idx];
        }
        return 0;
    }
    return 0;
}

struct _sif_serve_data;

typedef struct _sif_client_data {
    sceSifRpcData rpcd;
    u32 command;
    void *buff;
    void *cbuff;
    sceSifEndFunc func;
    void *para;
    struct _sif_serve_data *serve;
} sceSifClientData;
struct _sif_queue_data;

typedef struct _sif_serve_data {
    u32 command;
    sceSifRpcFunc func;
    void *buff;
    s32 size;
    sceSifRpcFunc cfunc;
    void *cbuff;
    s32 csize;
    sceSifClientData *client;
    void *paddr;
    u32 fno;
    void *receive;
    s32 rsize;
    s32 rmode;
    u32 rid;
    struct _sif_serve_data *link;
    struct _sif_serve_data *next;
    struct _sif_queue_data *base;
} sceSifServeData;

extern sceSifClientData _scePadClient[2];
extern ScePadRpcBuf _scePadRpcBuf;
struct ScePadVrefParam;
struct _sif_queue_data;
struct _sif_serve_data;
s32 scePadSetMainMode(s32, s32, s32, s32);
s32 scePadSetReqState(s32, s32, s32);
s32 sceSifCallRpc(void *, s32, s32, void *, s32, void *, s32, s32, s32);
s32 scePadSetMainMode(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    _scePadRpcBuf.mainMode.offs = arg2;
    _scePadRpcBuf.mainMode.lock = arg3;
    _scePadRpcBuf.mainMode.port = arg0;
    _scePadRpcBuf.mainMode.slot = arg1;
    _scePadRpcBuf.mainMode.command = 6;
    if (sceSifCallRpc(_scePadClient, 1, 0, &_scePadRpcBuf, 0x80, &_scePadRpcBuf, 0x80, 0, 0) < 0) {
        return 0;
    }
    if (_scePadRpcBuf.mainMode.result == 1) {
        scePadSetReqState(arg0, arg1, 2);
    }
    return _scePadRpcBuf.mainMode.result;
}
