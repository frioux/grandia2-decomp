/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"
#include "sce_sif.h"
#include "sce_pad.h"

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
extern ScePadPort _scePadPortTable[2][4];
extern ScePadRpcBuf _scePadRpcBuf;
s32 sceSifCallRpc(void *, s32, s32, void *, s32, void *, s32, s32, s32);
s32 _scePadPortInit(s32 arg0) {
    s32 i;

    for (i = 0; i < 4; i++) {
        _scePadPortTable[0][i].open = 0;
        _scePadPortTable[0][i].unk18 = 0;
        _scePadPortTable[0][i].unk14 = 0;
        _scePadPortTable[1][i].open = 0;
        _scePadPortTable[1][i].unk18 = 0;
        _scePadPortTable[1][i].unk14 = 0;
    }
    _scePadRpcBuf.port.command = 0x10;
    _scePadRpcBuf.port.mode = 0;
    if (sceSifCallRpc(&_scePadClient, 1, 0, &_scePadRpcBuf, 0x80, &_scePadRpcBuf, 0x80, 0, 0) < 0) {
        return 0;
    }
    return _scePadRpcBuf.port.result;
}
