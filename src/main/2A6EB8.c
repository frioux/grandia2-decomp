/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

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
u32 iSifSetDma(sceSifDmaData *sdd, s32 len);
extern u32 _sceSifCmdDataIopBuf;
void sceSifWriteBackDCache(void *, s32);
u32 _sceSifSendCmd(s32 cid, s32 mode, sceSifCmdHdr *pkt, s32 pktsize, void *src, u32 dest, s32 size) {
    sceSifDmaData dma[2];
    s32 n;

    if ((u32)(pktsize - 0x10) > 0x60) {
        return 0;
    }
    n = 0;
    if (size > 0) {
        dma[0].data = (u32)src;
        dma[0].addr = dest;
        dma[0].size = size;
        dma[0].mode = 0;
        pkt->dsize = size;
        pkt->dest = dest;
        n = 1;
        if (mode & 4) {
            sceSifWriteBackDCache(src, size);
        }
    } else {
        pkt->dsize = 0;
        pkt->dest = 0;
    }
    dma[n].data = (u32)pkt;
    dma[n].addr = _sceSifCmdDataIopBuf;
    dma[n].size = pktsize;
    pkt->fcode = cid;
    pkt->psize = pktsize;
    dma[n].mode = 0x44;
    n++;
    sceSifWriteBackDCache(pkt, pktsize);
    if (mode & 1) {
        return iSifSetDma(dma, n);
    }
    return SifSetDma(dma, n);
}
