#include "common.h"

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
extern s32 D_003F8A40;
extern sceSifClientData D_01140740[2];
extern ScePadRpcBuf D_01140A80;
s32 sceSifCallRpc(void *, s32, s32, ScePadRpcBuf *, s32, ScePadRpcBuf *, s32, void *, void *);
s32 func_0027D048(void) {
    D_01140A80.port.command = 0xF;
    if (sceSifCallRpc(D_01140740, 1, 0, &D_01140A80, 0x80, &D_01140A80, 0x80, ((void *)0), ((void *)0)) < 0) {
        return 0;
    }
    if (D_01140A80.port.result == 1) {
        D_003F8A40 = 0;
    }
    return D_01140A80.port.result;
}
