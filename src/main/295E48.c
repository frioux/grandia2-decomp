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

extern s32 _sceCdDebug;
extern sceSifClientData _sceCdSCmdClient;
struct _sif_queue_data;
struct _sif_serve_data;
void _sceCdSleep(u16);
s32 sceCdSyncS(s32);
void printf(s32, ...);
s32 sceSifCheckStatRpc(void *);
extern u8 _sceCdSCmdWaitStr[];
s32 sceCdSyncS(s32 arg0) {
    if (arg0 == 0) {
        if (_sceCdDebug > 0) {
            printf(_sceCdSCmdWaitStr);
        }
        while (sceSifCheckStatRpc(&_sceCdSCmdClient) != 0) {
            _sceCdSleep(0x78);
        }
        return 0;
    }
    return sceSifCheckStatRpc(&_sceCdSCmdClient);
}
