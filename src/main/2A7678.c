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

typedef struct _sif_receive_data {
    sceSifRpcData rpcd;
    void *src;
    void *dest;
    s32 size;
} sceSifReceiveData;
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
struct _sif_receive_data;
struct _sif_serve_data;
struct sceSifCmdHdr;
void _rpc_free_packet(void *);
s32 sceSifGetOtherData(struct _sif_receive_data *, s32, s32, s32, u32);
u32 sceSifSendCmd(s32, s32, s32, s32, s32, s32);
typedef struct Item {
    u8 pad0[0x10];
    s32 flags;
    struct Item *self;
    s32 id;
    void *client;
    s32 arg;
    s32 arg2;
    s32 arg3;
} Item;
Item *_rpc_get_packet(void *);
s32 CreateSema(SemaParam *);
s32 DeleteSema(s32);
s32 WaitSema(s32);
s32 sceSifGetOtherData(sceSifReceiveData *c, s32 arg1, s32 arg2, s32 arg3, u32 flags) {
    SemaParam sp;
    Item *it;

    it = _rpc_get_packet(&_sceSifRpcData);
    if (it == ((void *)0)) {
        return -1;
    }
    c->rpcd.paddr = it;
    c->rpcd.pid = it->id;
    it->arg = arg1;
    it->arg2 = arg2;
    it->arg3 = arg3;
    it->self = it;
    it->client = c;
    if (!(flags & 1)) {
        sp.maxCount = 1;
        sp.initCount = 0;
        if ((c->rpcd.tid = CreateSema(&sp)) < 0) {
            _rpc_free_packet(it);
            return -3;
        }
        if (sceSifSendCmd(0x8000000C, it, 0x40, 0, 0, 0) == 0) {
            _rpc_free_packet(it);
            DeleteSema(c->rpcd.tid);
            return -2;
        }
        WaitSema(c->rpcd.tid);
        DeleteSema(c->rpcd.tid);
        return 0;
    } else {
        c->rpcd.tid = -1;
        if (sceSifSendCmd(0x8000000C, it, 0x40, 0, 0, 0) == 0) {
            _rpc_free_packet(it);
            return -2;
        }
        return 0;
    }
}
