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
extern s32 _sceCdDebug;
extern volatile s32 _sceCdNCmdBusy;
extern sceSifClientData _sceCdNCmdClient;
struct _sif_queue_data;
struct _sif_serve_data;
void _sceCdSleep(u16);
s32 sceCdSync(s32);
void printf(s32, ...);
s32 sceSifCheckStatRpc(void *);
extern u8 _sceCdNCmdWaitStr[];
s32 sceCdSync(s32 arg0) {
    if (arg0 == 0) {
        if (_sceCdDebug > 0) {
            printf(_sceCdNCmdWaitStr);
        }
        while (_sceCdNCmdBusy != 0 || sceSifCheckStatRpc(&_sceCdNCmdClient) != 0) {
            _sceCdSleep(0x3C);
        }
        return 0;
    }
    if (_sceCdNCmdBusy != 0 || sceSifCheckStatRpc(&_sceCdNCmdClient) != 0) {
        return 1;
    }
    return 0;
}
