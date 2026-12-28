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
typedef struct Item {
    u8 pad0[0x10];
    s32 flags;
    struct Item *self;
    s32 id;
    void *client;
    s32 arg;
} Item;
typedef struct {
    Item *item;
    s32 id;
    s32 sema;
    s32 xC;
    s32 x10;
    u8 pad14[0x10];
    s32 x24;
} Client;
Item *_rpc_get_packet(void *);
s32 CreateSema(SemaParam *);
s32 DeleteSema(s32);
s32 WaitSema(s32);
s32 sceSifBindRpc(Client *c, s32 arg1, u32 flags) {
    SemaParam sp;
    Item *it;

    c->x10 = 0;
    c->x24 = 0;
    it = _rpc_get_packet(&_sceSifRpcData);
    if (it == ((void *)0)) {
        return -1;
    }
    c->item = it;
    c->id = it->id;
    it->arg = arg1;
    it->self = it;
    it->client = c;
    if (!(flags & 1)) {
        sp.maxCount = 1;
        sp.initCount = 0;
        if ((c->sema = CreateSema(&sp)) < 0) {
            _rpc_free_packet(it);
            return -3;
        }
        if (sceSifSendCmd(0x80000009, it, 0x40, 0, 0, 0) == 0) {
            _rpc_free_packet(it);
            DeleteSema(c->sema);
            return -2;
        }
        WaitSema(c->sema);
        DeleteSema(c->sema);
        return 0;
    } else {
        c->sema = -1;
        if (sceSifSendCmd(0x80000009, it, 0x40, 0, 0, 0) == 0) {
            _rpc_free_packet(it);
            return -2;
        }
        return 0;
    }
}
