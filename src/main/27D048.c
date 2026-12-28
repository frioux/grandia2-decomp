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

extern s32 _scePadInitDone;
extern sceSifClientData _scePadClient[2];
extern ScePadRpcBuf _scePadRpcBuf;
s32 sceSifCallRpc(void *, s32, s32, ScePadRpcBuf *, s32, ScePadRpcBuf *, s32, void *, void *);
s32 scePadEnd(void) {
    _scePadRpcBuf.port.command = 0xF;
    if (sceSifCallRpc(_scePadClient, 1, 0, &_scePadRpcBuf, 0x80, &_scePadRpcBuf, 0x80, ((void *)0), ((void *)0)) < 0) {
        return 0;
    }
    if (_scePadRpcBuf.port.result == 1) {
        _scePadInitDone = 0;
    }
    return _scePadRpcBuf.port.result;
}
