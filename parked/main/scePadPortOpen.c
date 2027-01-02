/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
/* Parked at score 220 (2026-12-30): the copies of the port table's address and
 * the store order still differ: disc stores open, count, dmaId, iopAddr,
 * padArea, actBuf; here open, count, iopAddr, actBuf, dmaId, padArea, with
 * a1/a3/a0 swapped among the address copies and the two address adds in the
 * other order. 720 orders of the six stores, every placement of the pointer
 * assignments, pointer/flat-address forms, types and declarations scored 240
 * or worse; the permuter's `new_var = &r->port` took 240 -> 220.
 * 2027-01-01, nothing under 220: hill climbs over address forms, entry and
 * buffer pointers and store orders (best 240); an inline helper for the entry
 * (580); #pragma nosched (1590), so the file is scheduled; cc 991111 and
 * nobuiltin change nothing here; 10 min of permuter and levers, nothing. */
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
typedef struct ScePadData {
    u8 data[32];
    u32 actDirData[2];
    u32 actAlignData[2];
    u8 actData[32];
    u16 modeTable[4];
    s32 frame;
    u32 findPadRetries;
    s32 length;
    u8 modeConfig;
    u8 modeCurId;
    u8 model;
    u8 buttonDataReady;
    u8 nrOfModes;
    u8 modeCurOffs;
    u8 nrOfActuators;
    u8 numActComb;
    u8 val_c6;
    u8 mode;
    u8 lock;
    u8 actDirSize;
    u8 state;
    u8 reqState;
    u8 currentTask;
    u8 runTask;
    u8 stat70bit;
    u8 pad75[11];
} ScePadData;
typedef struct ScePadActBuf {
    s32 count;
    s32 unk4;
    s32 unk8;
    u8 data[6];
    u8 pad12[0x2E];
} ScePadActBuf;
typedef struct ScePadPort {
    ScePadData *padArea;
    ScePadActBuf *actBuf;
    u8 *iopAddr;
    s32 dmaId;
    s32 open;
    s32 unk14;
    s32 unk18;
} ScePadPort;
typedef struct ScePadVrefParam {
    u8 data[12];
} ScePadVrefParam;
typedef union ScePadRpcBuf {
    s32 command;
    struct  {
        s32 command;
        s32 port;
        s32 slot;
        s32 result;
        s32 mode;
        s32 iopAddr;
    } port;
    struct  {
        s32 command;
        s32 arg;
        s32 result;
    } cmd14;
    struct  {
        s32 command;
        s32 port;
        s32 slot;
        s32 mask;
        s32 result;
    } buttonInfo;
    struct  {
        s32 command;
        s32 port;
        s32 slot;
        s32 offs;
        s32 lock;
        s32 result;
    } mainMode;
    struct  {
        s32 command;
        s32 port;
        s32 slot;
        u8 align[6];
        u8 pad12[2];
        s32 result;
    } actAlign;
    struct  {
        s32 command;
        s32 port;
        s32 slot;
        ScePadVrefParam param;
        s32 unk18;
        s32 result;
    } vref;
    u8 raw[0x80];
} ScePadRpcBuf;
extern sceSifClientData _scePadClient[2];
extern ScePadPort _scePadPortTable[2][4];
extern ScePadRpcBuf _scePadRpcBuf;
extern ScePadActBuf D_01140880[2][4];
extern s32 _scePadDebugPrint;
extern char D_003FEB50[];
extern char D_003FEB80[];

s32 printf(const char *, ...);
void *memset(void *, s32, u32);
s32 sceSifCallRpc(void *, s32, s32, void *, s32, void *, s32, s32, s32);

s32 scePadPortOpen(s32 port, s32 slot, u8 *addr) {
    struct  {
        s32 command;
        s32 port;
        s32 slot;
        s32 result;
        s32 mode;
        s32 iopAddr;
    } *new_var;
    ScePadData *p;
    ScePadActBuf *act;
    u8 *iop;
    ScePadRpcBuf *r;
    s32 i;
    if (((u32) addr) & 0x3F) {
        if (_scePadDebugPrint != 0) {
            printf(D_003FEB50, addr);
        }
        return 0;
    }
    if (_scePadPortTable[port][slot].open == 1) {
        if (_scePadDebugPrint != 0) {
            printf(D_003FEB80, port, slot);
        }
        return 0;
    }
    p = (ScePadData *) addr;
    for (i = 0; i < 2; i++) {
        p->frame = 0;
        p->state = 5;
        p->reqState = 2;
        p->buttonDataReady = 0;
        memset(p->data, 0xFF, 0x20);
        p->length = 0;
        p++;
    }
    r = &_scePadRpcBuf;
    r->port.command = 1;
    r->port.port = port;
    r->port.slot = slot;
    r->port.mode = (s32) addr;
    new_var = &r->port;
    if (sceSifCallRpc(&_scePadClient, 1, 0, r, 0x80, r, 0x80, 0, 0) < 0) {
        return 0;
    }
    iop = (u8 *) (*new_var).iopAddr;
    act = &D_01140880[port][slot];
    _scePadPortTable[port][slot].open = 1;
    _scePadPortTable[port][slot].actBuf = act;
    *((s32 *) act) = 0;
    _scePadPortTable[port][slot].padArea = (ScePadData *) addr;
    _scePadPortTable[port][slot].dmaId = 0;
    _scePadPortTable[port][slot].iopAddr = iop;
    return (*new_var).result;
}
