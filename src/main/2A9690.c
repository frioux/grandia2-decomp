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
extern char _sceSifLoadBufPath[];
extern sceSifClientData _sceSifLoadClient;
struct _sif_queue_data;
struct _sif_serve_data;
s32 _sceSifLoadElfPart(s32, s32, s32 *, s32);
s32 _sceSifLoadFileInit(void);
s32 _sceSifLoadFileVersionMismatch(void);
unsigned int strncpy(u8 *, s32, s32);
s32 sceSifCallRpc(void *, s32, s32, void *, s32, void *, s32, s32, s32);
s32 _sceSifLoadElfPart(s32 arg0, s32 arg1, s32 *arg2, s32 arg3) {
    u8 *p;

    if (_sceSifLoadFileInit() < 0) {
        return 0xFFFF0000;
    }
    if (_sceSifLoadFileVersionMismatch() != 0) {
        return 0xFFFEFFFC;
    }
    strncpy(_sceSifLoadBufPath, arg0, 0xFC);
    p = _sceSifLoadBufPath - 8;
    p[0x103] = 0;
    strncpy(_sceSifLoadBufPath + 0xFC, arg1, 0xFC);
    p[0x1FF] = 0;
    if (sceSifCallRpc(&_sceSifLoadClient, arg3, 0, p, 0x200, p, 0x10, 0, 0) < 0) {
        return 0xFFFEFFFF;
    }
    if (*(s32 *)(_sceSifLoadBufPath - 8) == 0) {
        return 0xFFFEFFFD;
    }
    arg2[0] = *(s32 *)(_sceSifLoadBufPath - 8);
    arg2[1] = ((s32 *)p)[1];
    return 0;
}
