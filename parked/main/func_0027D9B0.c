/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
/* score 55 */
#include "common.h"
#pragma nosched

typedef struct _sif_rpc_data {
    void *paddr;
    u32 pid;
    s32 tid;
    u32 mode;
} sceSifRpcData;
typedef void (*sceSifEndFunc)(void *);
typedef void *(*sceSifRpcFunc)(u32 fno, void *data, s32 size);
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

typedef struct _sif_queue_data {
    s32 key;
    s32 active;
    struct _sif_serve_data *link;
    struct _sif_serve_data *start;
    struct _sif_serve_data *end;
    struct _sif_queue_data *next;
} sceSifQueueData;

typedef struct ScePadVrefParam {
    u8 data[12];
} ScePadVrefParam;

typedef union ScePadRpcBuf {
    s32 command;
    struct {
        s32 command;
        s32 port;
        s32 slot;
        s32 result;
        s32 mode;
        s32 iopAddr;
    } port;
    struct {
        s32 command;
        s32 arg;
        s32 result;
    } cmd14;
    struct {
        s32 command;
        s32 port;
        s32 slot;
        s32 mask;
        s32 result;
    } buttonInfo;
    struct {
        s32 command;
        s32 port;
        s32 slot;
        s32 offs;
        s32 lock;
        s32 result;
    } mainMode;
    struct {
        s32 command;
        s32 port;
        s32 slot;
        u8 align[6];
        u8 pad12[2];
        s32 result;
    } actAlign;
    struct {
        s32 command;
        s32 port;
        s32 slot;
        ScePadVrefParam param;
        s32 unk18;
        s32 result;
    } vref;
    u8 raw[0x80];
} ScePadRpcBuf;
extern sceSifClientData _scePadClient[2];
extern ScePadRpcBuf _scePadRpcBuf;
struct ScePadVrefParam;
struct _sif_queue_data;
struct _sif_serve_data;
s32 func_0027D9B0(s32, s32, s32, s32);
s32 scePadSetReqState(s32, s32, s32);
s32 sceSifCallRpc(void *, s32, s32, void *, s32, void *, s32, s32, s32);
s32 func_0027D9B0(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    _scePadRpcBuf.mainMode.offs = arg2;
    _scePadRpcBuf.mainMode.lock = arg3;
    _scePadRpcBuf.mainMode.command = 6;
    _scePadRpcBuf.mainMode.port = arg0;
    _scePadRpcBuf.mainMode.slot = arg1;
    if (sceSifCallRpc(_scePadClient, 1, 0, &_scePadRpcBuf, 0x80, &_scePadRpcBuf, 0x80, 0, 0) < 0) {
        return 0;
    }
    if (_scePadRpcBuf.mainMode.result == 1) {
        scePadSetReqState(arg0, arg1, 2);
    }
    return _scePadRpcBuf.mainMode.result;
}
