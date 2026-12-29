/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"
#include "sce_sif.h"
/* volatile in delay slots */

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
extern sceSifRpcCtrl _sceSifRpcData;
extern volatile s32 _sceSifRpcInitDone;
extern u8 _sceSifRpcPktTable[];
extern u8 _sceSifRpcRdataTable[];
extern u8 _sceSifRpcClientTable[];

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
    table = _sceSifRpcPktTable;
    _sceSifRpcData.pkt_table = (void *) (((u32) table) | 0x20000000);
    _sceSifRpcData.pkt_table_len = 0x20;
    _sceSifRpcData.unused1 = 0;
    _sceSifRpcData.unused2 = 0;
    _sceSifRpcData.rdata_table = (void *) (((u32) _sceSifRpcRdataTable) | 0x20000000);
    _sceSifRpcData.rdata_table_len = 0x20;
    _sceSifRpcData.client_table = (void *) (((u32) _sceSifRpcClientTable) | 0x20000000);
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
