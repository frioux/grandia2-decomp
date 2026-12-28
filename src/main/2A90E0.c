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

typedef union sceSifLoadBuf {
    struct {
        s32 result;
        s32 argLen;
        char path[0xFC];
        char args[0xFC];
    } module;
    struct {
        s32 addr;
        s32 type;
        union {
            u8 b;
            u16 h;
            u32 w;
        } value;
    } val;
    u8 raw[0x200];
} sceSifLoadBuf;
extern s32 _sceSifLoadBindState;
extern sceSifLoadBuf _sceSifLoadBuf;
extern sceSifClientData _sceSifLoadClient;
extern u8 _sceSifLoadIopVersion[4];
s32 sceSifBindRpc(sceSifClientData *, s32, s32);
s32 sceSifCallRpc(sceSifClientData *, s32, s32, s32, s32, void *, s32, s32, s32);
typedef struct {
    u8 b[4];
} B4;
s32 _sceSifLoadFileInit(void) {
    s32 i;

    if (_sceSifLoadBindState < 0) {
    retry:
        if (sceSifBindRpc(&_sceSifLoadClient, 0x80000006, 0) < 0) {
            return -1;
        }
        if (_sceSifLoadClient.serve != 0) {
            _sceSifLoadBindState = 0;
            if (sceSifCallRpc(&_sceSifLoadClient, 0xFF, 0, 0, 0, &_sceSifLoadBuf, 4, 0, 0) < 0) {
                return 0xFFFEFFFF;
            }
            *(B4 *)_sceSifLoadIopVersion = *(B4 *)&_sceSifLoadBuf;
            return 0;
        }
        i = 0x100000;
        do {
            i--;
        } while (i != -1);
        goto retry;
    }
    return 0;
}
