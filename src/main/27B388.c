#include "common.h"
/* G: 8 */

typedef struct  {
    s32 id;
    s32 bank;
    u8 *data;
} Request;
typedef struct  {
    u8 flags;
    u8 pad1;
    u8 bank;
    u8 index;
    u32 info;
} Sound;
typedef struct  {
    u8 pad0[0xE0];
    s16 sequence;
} IopStatus;
extern s32 sndBankLoadStep;
extern u8 *sndBankData;
extern s32 sndBankSectors;
extern s32 sndBankSlot;
extern s32 *sndBankHdrPtr;
extern s32 sndStrmFetchSlot;
extern char D_004018D8[];
extern Sound *sdSoundTable;
extern u8 sndBankLoaded[];
extern u8 sndBankHdr[];
extern char D_003FE980[];
extern IopStatus *sndIopStatus;
extern void FlushCache(s32);
extern void *memcpy(void *, const void *, u32);
extern s32 strncmp(const u8 *, const char *, s32);
extern void scePrintf(char *, ...);
extern void iopUpdate(void);
extern void iopCommand(s32, s32, s32, s32);
extern void sdPumpBankLoad(void);
extern void iopBusyWait(void);

s32 sdLoadBank(Request *request) {
    s32 offset;
    Sound *sound;
    u8 flags;
    while (sndBankLoadStep != 0) {
        iopUpdate();
        sdPumpBankLoad();
        iopBusyWait();
    }
    FlushCache(0);
    sndBankData = request->data;
    sndBankSectors = ((*((s32 *) (request->data + 0xC))) + 0x7FF) / 2048;
    memcpy(sndBankHdr, sndBankData, 0x1000);
    sndStrmFetchSlot = -0x10;
    sndBankHdrPtr = (s32 *) sndBankHdr;
    for (offset = 0x10; offset < 0x1000; offset += 0x10) {
        if (strncmp(sndBankData + offset, D_004018D8, 4) == 0) {
            scePrintf(D_003FE980, *sndBankHdrPtr);
            return 0;
        }
    }
    request->bank = *sndBankHdrPtr;
    sound = &sdSoundTable[request->bank];
    sndBankSlot = sound->bank & 0xF;
    sndBankLoaded[sndBankSlot] = 0;
    sound = sdSoundTable;
    do {
        u8 v = sound->flags;
        u8 low = v & 0x7F;

        if (low == 5 && (sound->bank & 0xF) == sndBankSlot) {
            do {
            } while (0);
            sound->flags = low;
            v = low;
        }
        sound++;
        flags = v;
    } while ((s8)flags != -1);
    if (request->id < 0) {
        iopCommand(0x20B, 0, sndBankSlot, 0);
        return -2;
    }
    iopCommand(0x2D0, sndBankSlot, sndBankSectors, 0);
    while (iopUpdate(), sndIopStatus->sequence != 10) {
        iopBusyWait();
    }
    sndBankLoadStep = 1;
    return 0;
}
