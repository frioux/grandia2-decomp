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
typedef struct sceSifDmaData {
      u32 data;       
      u32 addr;       
      u32 size;
      u32 mode;
} sceSifDmaData;
u32 SifSetDma(sceSifDmaData *sdd, s32 len);
extern sceSifResetPkt D_114CB40;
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
    D_114CB40.arg = arg1;
    for (i = 0; arg0[i] != 0; i++) {
        D_114CB40.name[i] = arg0[i];
    }
    D_114CB40.dest = ((void *)0);
    D_114CB40.size = i;
    D_114CB40.fcode = 0x80000003;
    D_114CB40.dsize = 0;
    D_114CB40.psize = 0x68;
    dma.data = (u32)&D_114CB40;
    dma.addr = addr;
    dma.size = 0x68;
    dma.mode = 0x44;
    sceSifWriteBackDCache(&D_114CB40, 0x68);
    if (SifSetDma(&dma, 1) != 0) {
        SifSetReg(4, 0x10000);
        SifSetReg(4, 0x20000);
        SifSetReg(0x80000002, 0);
        SifSetReg(0x80000000, 0);
        return 1;
    }
    return 0;
}
