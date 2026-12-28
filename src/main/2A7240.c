/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"
/* volatile in delay slots */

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
extern volatile s32 _sceSifRpcInitDone;
extern u8 D_114A040[];
extern u8 D_114A840[];
extern u8 D_114B040[];

void _request_end(void *);
void _request_bind(void *, s32);
void _request_call(void *, s32);
void _request_rdata(void *, s32);
void sceSifInitCmd(void);
s32 sceSifGetSreg(s32);
void sceSifAddCmdHandler(u32, void *, void *);
u32 sceSifSendCmd(u32, void *, s32, void *, void *, s32);
s32 SifGetReg(u32);
void SifSetReg(u32, s32);

static inline void disable(void) {
    u32 status;
    do {
        __asm__ volatile("di");
        __asm__ volatile("sync.p");
        __asm__ volatile("mfc0 %0, $12" : "=r"(status));
    } while (status & 0x10000);
}

void sceSifInitRpc(s32 mode) {
    u8 *table;
    disable();
    if (_sceSifRpcInitDone != 0) {
        __asm__ volatile("ei");
        return;
    }
    _sceSifRpcInitDone = 1;
    __asm__ volatile("ei");
    sceSifInitCmd();
    disable();
    table = D_114A040;
    _sceSifRpcData.pkt_table = (void *) (((u32) table) | 0x20000000);
    _sceSifRpcData.pkt_table_len = 0x20;
    _sceSifRpcData.unused1 = 0;
    _sceSifRpcData.unused2 = 0;
    _sceSifRpcData.rdata_table = (void *) (((u32) D_114A840) | 0x20000000);
    _sceSifRpcData.rdata_table_len = 0x20;
    _sceSifRpcData.client_table = (void *) (((u32) D_114B040) | 0x20000000);
    _sceSifRpcData.client_table_len = 0x20;
    _sceSifRpcData.rdata_table_idx = 0;
    _sceSifRpcData.pid = 1;
    sceSifAddCmdHandler(0x80000008, _request_end, &_sceSifRpcData);
    sceSifAddCmdHandler(0x80000009, _request_bind, &_sceSifRpcData);
    sceSifAddCmdHandler(0x8000000A, _request_call, &_sceSifRpcData);
    sceSifAddCmdHandler(0x8000000C, _request_rdata, &_sceSifRpcData);
    __asm__ volatile("ei");
    if (SifGetReg(0x80000002) != 0) {
        return;
    }
    {
        sceSifCmdHdr *cmd = (sceSifCmdHdr *) (table + 0x40);
        cmd->opt = 1;
        sceSifSendCmd(0x80000002, cmd, 0x10, 0, 0, 0);
    }
    while (sceSifGetSreg(0) == 0) {
    }
    SifSetReg(0x80000002, 1);
}
