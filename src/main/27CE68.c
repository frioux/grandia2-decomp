/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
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
extern s32 _scePadInitDone;
extern s32 _scePadDebugPrint;
extern sceSifClientData _scePadClient[2];
struct _sif_queue_data;
struct _sif_serve_data;
s32 _scePadPortInit(s32);
s32 printf(const char *, ...);
s32 scePadGetPortMax(void);
s32 scePadInit(s32);
s32 sceSifBindRpc(sceSifClientData *, u32, s32);
s32 scePadInit(s32 mode) {
    s32 i;
    s32 ver;

    _scePadInitDone = 1;
    while (1) {
        sceSifBindRpc(&_scePadClient[0], 0x80000100, 0);
        if (_scePadClient[0].serve != 0)
            break;
        i = 0x10000;
        do {
            i--;
        } while (i != -1);
    }
    while (1) {
        sceSifBindRpc(&_scePadClient[1], 0x80000101, 0);
        if (_scePadClient[1].serve != 0)
            break;
        i = 0x10000;
        do {
            i--;
        } while (i != -1);
    }
    ver = scePadGetPortMax();
    if ((ver >> 8) != 4) {
        if (_scePadDebugPrint != 0) {
            printf(STR_003FEB00);
            printf(STR_003FEB28, 4, 0, ver >> 8, ver & 0xFF);
        }
        return 0;
    }
    return _scePadPortInit(mode);
}
