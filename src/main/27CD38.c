/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"
#include "sce_sif.h"
#include "sce_pad.h"

u32 SifSetDma(sceSifDmaData *sdd, s32 len);
s32 SifDmaStat(u32 id);

extern s32 _scePadDebugPrint;
extern ScePadPort _scePadPortTable[2][4];
struct ScePadData;
void _scePadSendActDirect(s32, s32);
s32 printf(const char *, ...);
void InvalidDCache(void *, void *);
void _scePadSendActDirect(s32 port, s32 slot) {
    sceSifDmaData dma[16];
    s32 *buf;
    s32 id;
    u8 *dst;

    buf = &_scePadPortTable[port][slot].actBuf->count;
    if (SifDmaStat(_scePadPortTable[port][slot].dmaId) >= 0) {
        if (_scePadDebugPrint != 0) {
            printf(STR_003FEAB8);
        }
        return;
    }
    (*buf)++;
    dst = _scePadPortTable[port][slot].iopAddr + ((*buf & 1) << 5);
    InvalidDCache(buf, (u8 *)buf + 0x20);
    dma[0].data = (u32)buf;
    dma[0].addr = (u32)dst;
    dma[0].size = 0x20;
    dma[0].mode = 0;
    id = SifSetDma(dma, 1);
    if (id == 0) {
        if (_scePadDebugPrint != 0) {
            printf(STR_003FEAB8);
        }
    }
    _scePadPortTable[port][slot].dmaId = id;
}
