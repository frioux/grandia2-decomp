/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"
#include "sce_sif.h"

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

extern sceSifLoadBuf _sceSifLoadBuf;
extern sceSifClientData _sceSifLoadClient;
struct _sif_queue_data;
struct _sif_serve_data;
s32 _sceSifLoadFileInit(void);
s32 sceSifIopGetVal(s32, void *, u32);
s32 sceSifCallRpc(void *, s32, s32, void *, s32, void *, s32, void *, void *);
s32 sceSifIopGetVal(s32 arg0, void *arg1, u32 arg2) {
    if (_sceSifLoadFileInit() < 0) {
        return 0xFFFF0000;
    }
    if (arg2 >= 3) {
        goto err;
    }
    _sceSifLoadBuf.val.addr = arg0;
    _sceSifLoadBuf.val.type = arg2;
    if (sceSifCallRpc(&_sceSifLoadClient, 3, 0, &_sceSifLoadBuf, 0x20, &_sceSifLoadBuf, 0x20, ((void *)0), ((void *)0)) < 0) {
        return 0xFFFEFFFF;
    }
    if (arg2 == 0) {
        *(u8 *)arg1 = *(u8 *)&_sceSifLoadBuf;
    } else if (arg2 == 1) {
        *(u16 *)arg1 = *(u16 *)&_sceSifLoadBuf;
    } else if (arg2 != 2) {
    err:
        return 0xFFFEFFFE;
    } else {
        *(u32 *)arg1 = _sceSifLoadBuf.val.addr;
    }
    return 0;
}
