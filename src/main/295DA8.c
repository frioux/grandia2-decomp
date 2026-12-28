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
extern s32 D_003F9F40;
extern volatile s32 D_003F9F5C;
extern sceSifClientData D_011467C0;
struct _sif_queue_data;
struct _sif_serve_data;
void _sceCdSleep(u16);
s32 func_00295DA8(s32);
void printf(s32, ...);
s32 sceSifCheckStatRpc(void *);
extern u8 D_004003A8[];
s32 func_00295DA8(s32 arg0) {
    if (arg0 == 0) {
        if (D_003F9F40 > 0) {
            printf(D_004003A8);
        }
        while (D_003F9F5C != 0 || sceSifCheckStatRpc(&D_011467C0) != 0) {
            _sceCdSleep(0x3C);
        }
        return 0;
    }
    if (D_003F9F5C != 0 || sceSifCheckStatRpc(&D_011467C0) != 0) {
        return 1;
    }
    return 0;
}
