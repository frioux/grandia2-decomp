/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

typedef struct sceSifDmaData {
    u32 data;
    u32 addr;
    u32 size;
    u32 mode;
} sceSifDmaData;
u32 SifSetDma(sceSifDmaData *sdd, s32 len);
s32 SifDmaStat(u32 id);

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
    u8 pad12[0xE];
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
