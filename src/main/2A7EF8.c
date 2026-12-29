/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

static inline void disable(void) {
    u32 status;

    do {
        __asm__ volatile("di");
        __asm__ volatile("sync.p");
        __asm__ volatile("mfc0 %0, $12" : "=r"(status));
    } while (status & 0x10000);
}

typedef struct sceSifCmdHdr {
    u32 psize : 8;
    u32 dsize : 24;
    u32 dest;
    s32 fcode;
    u32 opt;
} sceSifCmdHdr;
typedef struct sceSifDmaData {
    u32 data;
    u32 addr;
    u32 size;
    u32 mode;
} sceSifDmaData;
u32 SifSetDma(sceSifDmaData *sdd, s32 len);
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

u32 sceSifSendCmd(s32, s32, s32, s32, s32, s32);
typedef struct {
    u8 pad0[0x10];
    s32 rpc_id;
    s32 pad14;
    s32 rec_id;
    void *client;
    s32 cid;
} Rend;
void sceSifWriteBackDCache(void *, s32);
Rend *_rpc_get_fpacket2(void *, s32);
Rend *_rpc_get_fpacket(void *);

sceSifServeData *sceSifGetNextRequest(sceSifQueueData *queue) {
    sceSifServeData *p;

    disable();
    p = queue->start;
    if (p == 0) {
        queue->active = 0;
    } else {
        queue->active = 1;
        queue->start = p->next;
    }
    __asm__ volatile("ei");
    return p;
}

void sceSifExecRequest(sceSifServeData *sd) {
    sceSifDmaData dmat[2];
    Rend *rend;
    void *rec;
    s32 len;
    s32 count;
    s32 id;
    s32 i;

    len = 0;
    rec = sd->func(sd->fno, sd->buff, sd->size);
    if (rec != 0) {
        len = sd->rsize;
    }
    if (sd->size > 0) {
        sceSifWriteBackDCache(sd->buff, sd->size);
    }
    if (len > 0) {
        sceSifWriteBackDCache(rec, len);
    }
    disable();
    if (sd->rid & 4) {
        rend = _rpc_get_fpacket2(&_sceSifRpcData, sd->rid >> 16);
    } else {
        rend = _rpc_get_fpacket(&_sceSifRpcData);
    }
    __asm__ volatile("ei");
    rend->cid = 0x8000000A;
    rend->client = sd->client;
    if (sd->rmode != 0) {
        while (sceSifSendCmd(0x80000008, rend, 0x40, rec, (s32) sd->receive, len) == 0) {
        }
        return;
    }
    rend->rec_id = 0;
    rend->rpc_id = 0;
    count = 0;
    if (len > 0) {
        count = 1;
        dmat[0].data = (u32) rec;
        dmat[0].addr = (u32) sd->receive;
        dmat[0].size = len;
        dmat[0].mode = 0;
    }
    dmat[count].data = (u32) rend;
    dmat[count].addr = (u32) sd->paddr;
    dmat[count].size = 0x40;
    dmat[count].mode = 0;
    count++;
    do {
        id = SifSetDma(dmat, count);
        if (id == 0) {
            for (i = 0x100000; i != -1; i--) {
            }
        }
    } while (id == 0);
}
