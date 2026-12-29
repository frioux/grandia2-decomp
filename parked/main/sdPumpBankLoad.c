/* score 1280: register allocation of the DMA setup and the constants of the fill loop differ. */
#include "common.h"
/* G: 8 */

typedef struct  {
    u32 source;
    u32 destination;
    s32 size;
    u32 mode;
} Dma;
typedef struct  {
    u8 pad0[0x30];
    s8 loaded[0xB0];
    s16 sequence;
    u8 padE2[0xE];
    u32 buffer;
} IopStatus;
typedef struct  {
    s8 flags;
    u8 pad1;
    u8 bank;
    u8 index;
    u32 info;
} Sound;
typedef struct  {
    u8 pad0[8];
    s32 count;
} Bank;
typedef struct  {
    u8 pad0[6];
    s16 low;
    u8 pad8[6];
    u16 high;
} Note;
extern s32 sndBankLoadStep;
extern s32 sndBankSeq;
extern s32 sndBankBytesLeft;
extern u32 sndBankBytesSent;
extern u16 sndBankDmaId;
extern s32 sndBankSectors;
extern u32 sndBankData;
extern s32 sndBankSlot;
extern Bank *sndBankHdrPtr[];
extern IopStatus *sndIopStatus;
extern Dma sndBankDmaDesc;
extern Sound *sdSoundTable;
extern u8 sndBankLoaded[];
extern u8 sndBankHdrIds[];
extern char D_003FE9A0[];
extern void FlushCache(s32);
extern s32 SifSetDma();
extern s32 SifDmaStat(s32);
extern void iopCommand(s32, s32, s32, s32);
extern void iopUpdate(void);
extern void iopBusyWait(void);
extern void scePrintf(char *, ...);

void sdPumpBankLoad(void) {
    s32 size;
    s32 i;
    switch (sndBankLoadStep) {
        case 0:
            break;
        case 1:
            FlushCache(0);
            sndBankLoadStep++;
            sndBankSeq = 10;
            sndBankBytesLeft = sndBankSectors << 11;
            sndBankBytesSent = 0;
        case 2:
            sndBankDmaDesc.source = sndBankData;
            size = sndBankBytesLeft;
            if (size > 0x40000) {
            size = 0x40000;
        }
            sndBankDmaDesc.destination = sndIopStatus->buffer;
            sndBankDmaDesc.size = size;
            sndBankDmaDesc.mode = 0;
            sndBankDmaId = SifSetDma(&sndBankDmaDesc, 1);
            do {
            for (i = 9999; i >= 0; i--) {
            }
        }
        while (SifDmaStat((s16) sndBankDmaId) >= 0);
            iopCommand(0x2D2, size, 0, 0);
            iopUpdate();
            sndBankLoadStep++;
            break;
        case 3:
            iopUpdate();
            if (sndIopStatus->sequence == sndBankSeq) {
            iopBusyWait();
            return;
        }
            sndBankBytesLeft -= 0x40000;
            sndBankBytesSent += 0x40000;
            sndBankSeq = sndIopStatus->sequence;
            sndBankData += 0x40000;
            if (sndBankBytesLeft > 0) {
            sndBankLoadStep = 2;
            break;
        }
        {
            u32 *ids = (u32 *) (((u32) sndBankHdrIds) | 0x20000000);
            u32 *totals = (u32 *) (((u32) (sndBankHdrIds - 0x10)) | 0x20000000);
            Note *note = (Note *) (((u32) (sndBankHdrIds + 0x7F0)) | 0x20000000);
            for (i = 0; i < sndBankHdrPtr[0]->count; i++) {
                u32 id = *ids;
                do {
                    if (id >= 0x1B59) {
                        scePrintf(D_003FE9A0, id, *totals);
                    } else {
                        s32 low;
                        sdSoundTable[id].flags |= 0x80;
                        low = note->low;
                        if (low <= 0) {
                            low = 0;
                        } else {
                            low = (u16) low;
                        }
                        sdSoundTable[*ids].info = low | ((note->high & 0x7FFF) << 16);
                        sdSoundTable[*ids].index = i;
                        sdSoundTable[*ids].bank = sndBankSlot;
                    }
                }
                while (0);
                ids++;
                note++;
            }
        }
            sndBankLoadStep++;
            sndBankLoaded[sndBankSlot] = 1;
        case 4:
            if (sndIopStatus->loaded[sndBankSlot] != 2) {
            return;
        }
            iopCommand(0x2D4, 0, 0, 0);
            iopUpdate();
            sndBankLoadStep++;
        case 5:
            if (sndIopStatus->sequence == 0) {
            sndBankLoadStep = 0;
        }
            break;
    }
}
