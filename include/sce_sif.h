/* Sony's SIF RPC structures (libkernel and sifrpc). */
#ifndef SCE_SIF_H
#define SCE_SIF_H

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

typedef struct sceSifDmaData {
    u32 data;
    u32 addr;
    u32 size;
    u32 mode;
} sceSifDmaData;

typedef void (*sceSifCmdHandler)(void *pkt, void *data);

typedef struct sceSifCmdHandlerData {
      sceSifCmdHandler handler;
      void *harg;
} sceSifCmdHandlerData;

#endif
