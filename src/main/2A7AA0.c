/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

typedef struct sceSifCmdHdr {
    u32 psize : 8;
    u32 dsize : 24;
    u32 dest;
    s32 fcode;
    u32 opt;
} sceSifCmdHdr;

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

typedef struct sceSifRpcPktHeader {
    sceSifCmdHdr sifcmd;
    s32 rec_id;
    void *pkt_addr;
    s32 rpc_id;
} sceSifRpcPktHeader;

typedef union sceSifRpcPkt {
    sceSifRpcPktHeader hdr;
    u8 data[0x40];
} sceSifRpcPkt;

typedef struct sceSifRpcCtrl {
    s32 pid;
    sceSifRpcPkt *pkt_table;
    s32 pkt_table_len;
    s32 unused1;
    s32 unused2;
    sceSifRpcPkt *rdata_table;
    s32 rdata_table_len;
    sceSifRpcPkt *client_table;
    s32 client_table_len;
    s32 rdata_table_idx;
    sceSifQueueData *active_queue;
} sceSifRpcCtrl;
extern sceSifRpcCtrl _sceSifRpcData;

typedef struct SemaParam {
    s32 currentCount;
    s32 maxCount;
    s32 initCount;
    s32 numWaitThreads;
    u32 attr;
    u32 option;
} SemaParam;
struct _sif_queue_data;
struct _sif_serve_data;
struct sceSifCmdHdr;
void _rpc_free_packet(void *);
u32 sceSifSendCmd(s32, s32, s32, s32, s32, s32);
typedef struct Client Client;
typedef struct Call {
    u8 pad0[0x14];
    s32 self;
    void *id;
    s32 client;
    s32 rpc_number;
    s32 ssize;
    s32 recv;
    s32 rsize;
    s32 rmode;
    void *server;
} Call;
struct Client {
    union { Call *p; s32 i; } call;
    s32 id;
    s32 sema;
    s32 xC;
    s32 x10;
    s32 buff;
    s32 x18;
    s32 endfunc;
    union { void *p; s32 i; } endparam;
    s32 server;
};
Call *_rpc_get_packet(void *);
s32 CreateSema(SemaParam *);
s32 DeleteSema(s32);
s32 WaitSema(s32);
void sceSifWriteBackDCache(void *, s32);
s32 sceSifCallRpc(Client *c, s32 rpc_number, u32 mode, void *send, s32 ssize, void *recv, s32 rsize, void *endfunc, void *endparam) {
    SemaParam sp;
    Call *call;
    s32 id;

    call = _rpc_get_packet(&_sceSifRpcData);
    if (call == ((void *)0)) {
        return -1;
    }
    id = (s32)call->id;
    c->call.p = call;
    c->id = id;
    c->endfunc = (s32)endfunc;
    c->endparam.p = endparam;
    call->rpc_number = rpc_number;
    call->ssize = ssize;
    call->recv = (s32)recv;
    call->rsize = rsize;
    call->self = (s32)call;
    call->server = (void *)c->server;
    call->client = (s32)c;
    if (!(mode & 2)) {
        if (send == recv) {
            sceSifWriteBackDCache(send, ssize < rsize ? rsize : ssize);
        } else {
            if (ssize > 0) {
                sceSifWriteBackDCache(send, ssize);
            }
            if (rsize > 0) {
                sceSifWriteBackDCache(recv, rsize);
            }
        }
    }
    if (mode & 1) {
        if (endfunc == ((void *)0)) {
            call->rmode = 0;
        } else {
            call->rmode = 1;
        }
        c->sema = -1;
        if (sceSifSendCmd(0x8000000A, call, 0x40, send, c->buff, ssize) != 0) {
            return 0;
        }
        _rpc_free_packet(call);
        return -2;
    }
    sp.maxCount = 1;
    sp.initCount = 0;
    if ((c->sema = CreateSema(&sp)) < 0) {
        _rpc_free_packet(call);
        return -3;
    }
    call->rmode = 1;
    if (sceSifSendCmd(0x8000000A, call, 0x40, send, c->buff, ssize) == 0) {
        DeleteSema(c->sema);
        _rpc_free_packet(call);
        return -2;
    }
    WaitSema(c->sema);
    DeleteSema(c->sema);
    return 0;
}
