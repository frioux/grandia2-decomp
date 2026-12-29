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

extern sceSifLoadBuf _sceSifLoadBuf;
extern sceSifClientData _sceSifLoadClient;
struct _sif_queue_data;
struct _sif_serve_data;
s32 _sceSifLoadFileInit(void);
s32 sceSifIopSetVal(s32, void *, s32);
s32 sceSifCallRpc(void *, s32, s32, void *, s32, void *, s32, s32, s32);
s32 sceSifIopSetVal(s32 arg0, void *arg1, s32 arg2) {
    s32 r;

    if (_sceSifLoadFileInit() < 0) {
        return 0xFFFF0000;
    }
    _sceSifLoadBuf.val.addr = arg0;
    _sceSifLoadBuf.val.type = arg2;
    if (arg2 == 0) {
        _sceSifLoadBuf.val.value.b = *(u8 *)arg1;
    } else if (arg2 == 1) {
        _sceSifLoadBuf.val.value.h = *(u16 *)arg1;
    } else if (arg2 == 2) {
        _sceSifLoadBuf.val.value.w = *(u32 *)arg1;
    } else {
        return 0xFFFEFFFE;
    }
    r = sceSifCallRpc(&_sceSifLoadClient, 2, 0, &_sceSifLoadBuf, 0x20, &_sceSifLoadBuf, 0x10, 0, 0);
    if (r < 0) return 0xFFFEFFFF; return 0;
}

typedef struct sceSifResetPkt {
      u64 psize : 8;
      u64 dsize : 24;
      void *dest;
      s32 fcode;
      u32 opt;
      s32 size;
      s32 arg;
      char name[0x50];
} sceSifResetPkt;
u32 SifSetDma(sceSifDmaData *sdd, s32 len);
extern sceSifResetPkt _sceSifResetCmd;
void sceSifStopDma(void);
s32 SifGetReg(u32);
void sceSifWriteBackDCache(void *, s32);
s32 SifSetReg(s32, s32);
s32 sceSifResetIop(char *arg0, s32 arg1) {
    sceSifDmaData dma;
    s32 addr;
    s32 i;
    sceSifStopDma();
    addr = SifGetReg(0x80000000);
    _sceSifResetCmd.arg = arg1;
    for (i = 0; arg0[i] != 0; i++) {
        _sceSifResetCmd.name[i] = arg0[i];
    }
    _sceSifResetCmd.dest = ((void *)0);
    _sceSifResetCmd.size = i;
    _sceSifResetCmd.fcode = 0x80000003;
    _sceSifResetCmd.dsize = 0;
    _sceSifResetCmd.psize = 0x68;
    dma.data = (u32)&_sceSifResetCmd;
    dma.addr = addr;
    dma.size = 0x68;
    dma.mode = 0x44;
    sceSifWriteBackDCache(&_sceSifResetCmd, 0x68);
    if (SifSetDma(&dma, 1) != 0) {
        SifSetReg(4, 0x10000);
        SifSetReg(4, 0x20000);
        SifSetReg(0x80000002, 0);
        SifSetReg(0x80000000, 0);
        return 1;
    }
    return 0;
}
