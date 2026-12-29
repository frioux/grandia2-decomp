#include "common.h"
#include "sd.h"

s32 sdUnused1(void) {
    return 0;
}

typedef struct {
    s32 handle;
    u32 volume;
    u32 time;
} SdVolumeRequest;

s32 sdCheckFadeParams(SdVolumeRequest *request) {
    if (request->volume >= 256) {
        return -9;
    }
    if (request->time >= 256) {
        return -9;
    }
    return 0;
}

extern s32 sndVolumeCurve[256];
extern s32 iopCommand(s32, s32, s32, s32);

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} SdControlRequest;

s32 sdControl(s32 command, SdControlRequest *request) {
    SdHandle *h;
    s32 i;

    switch (command) {
    case 1:
        h = sdFindHandle(request->unk0);
        if (h->state != 0) {
            h->doppler = request->unk4;
        }
        break;
    case 0x10:
        if (iopCommand(0x260, request->unk0, request->unk4, request->unk8) == 0) {
            return -0xB;
        }
        break;
    case 0x100:
        if (iopCommand(0x250, request->unk0, 0, 0) == 0) {
            return -0xB;
        }
        for (i = 0; i < 64; i++) {
            h = sdFindHandle(i);
            if (h != NULL && h->type == 4 && h->state != 0) {
                iopCommand(0x234, h->bank, sndVolumeCurve[((h->userVolume >> 8) - 1) ^ 0xFF], 0);
                break;
            }
        }
        break;
    }
    return 0;
}
typedef struct  {
    s32 handle;
    s32 sound;
    s32 sector;
    s32 sectors;
} SdPrepareRequest;
typedef struct  {
    s16 open;
    u8 pad[14];
} SdStreamChannel;
typedef struct  {
    u32 sound;
    u32 unk4;
    s32 count;
    u32 unkC;
} SdBankHeader;
typedef struct  {
    u8 pad0[6];
    s16 duration;
    u8 pad8[6];
    u16 volume;
} SdBankSample;
typedef struct  {
    u8 pad0[0x30];
    s8 bank[0xB0]; /* 2: loaded */
    s16 sequence;
    u8 padE2[0xE];
    u32 buffer;
} SdIopStatus;
extern SdStreamChannel sndStrmSlots[];
extern s8 sndBankLoaded[16];
extern u8 sndBankHdr[];
extern char D_003FE970[];
extern char D_003FE980[];
extern char D_003FE9A0[];
extern SdIopStatus *sndIopStatus;
extern s32 sndStrmFetchSlot;
extern char D_004018D8[];
extern s32 sdStzSector;
extern void iopUpdate(void);
extern s32 fsTransfer(s32, void *, s32);
extern void fsStartTransfer();
extern s32 fsAvailable(s32, s32);
extern s32 fsTransferDone(void);
extern void iopBusyWait(void);
extern s32 sdFindStream(s32 channel);
extern s32 sdRelease(SdHandle *h);
extern s32 sdFindStz(s32 channel, s32 key, s32 *sectors);
extern void printf(char *, ...);
extern s32 strncmp(void *, void *, s32);
extern void scePrintf(char *, ...);

s32 sdPrepare(SdPrepareRequest *request) {
    SdSound *sound;
    SdHandle *h;
    SdBankHeader *header;
    SdBankSample *sample;
    u32 *list;
    u8 *buf;
    s8 type;
    s32 other;
    s32 value;
    s32 count;
    s32 bank;
    s32 i;
    if (request->sound == -1) {
        type = 9;
    } else {
        sound = &sdSoundTable[request->sound];
        type = sound->type & 0x7F;
    }
    switch ((s8) type) {
        case 4:
            h = sdFindHandle(request->handle);
            if (h == NULL) {
                return -3;
            }
            if (sndStrmSlots[((s8) sound->bank) + 2].open != 0) {
                other = sdFindStream((s8) sound->bank);
                if (other < 0) {
                    iopCommand(0x228, (s8) sound->bank, 0, 0);
                } else {
                    sdRelease(sdFindHandle(other));
                }
            }
            sndStrmSlots[((s8) sound->bank) + 2].open = 1;
            if (h->state > 0) {
                return -2;
            }
            i = sdFindStz((s8) sound->bank, sound->u.key, &value);
            if (i == -4) {
                unknown:
                default:
                return -1;
            }
            if (((s8) sound->bank) >= 2) {
                return -2;
            }
            if (iopCommand(0x208, (s8) sound->bank, (i & 0xFFFFF) + sdStzSector, value) != 0) {
                h->state = 1;
                h->type = type;
                h->sample = 0;
                h->attr = sound->attr;
                h->bank = (s8) sound->bank;
                h->voice = i < 0;
                h->core = ((s8) sound->bank) + 2;
                h->handle = request->handle;
                h->fadeIndex = 0;
                h->duration = -1;
                h->target = 10000;
                h->gain = 10000;
            } else {
                return -0xB;
            }
            break;
        case 9:
            if (request->sectors < 2) {
                printf(D_003FE970, request->sectors);
                for (;;) {
                }
            }
            while (count = fsAvailable(request->sector, 0), (request->sectors >= 8) ? (count < 8) : (count < 2)) {
                iopBusyWait();
                iopUpdate();
            }
            fsStartTransfer(request->sector, sndBankHdr, 2);
            do {
                for (i = 0xFFF; i >= 0; i--) {
                }
            } while (fsTransferDone() != 1);
            sndStrmFetchSlot = -0x10;
            buf = sndBankHdr;
            if (fsTransfer(request->sector, buf, 1) <= 0) {
                return -0xA;
            }
            header = (SdBankHeader *) (((u32) buf) | 0x20000000);
            request->sound = header->sound;
            sound = &sdSoundTable[request->sound];
            for (i = 0x10; i < 0x1000; i += 0x10) {
                if (strncmp(&buf[i], D_004018D8, 4) == 0) {
                    goto marked;
                }
            }
            bank = sound->bank & 0xF;
            sndBankLoaded[bank] = 0;
            sound = sdSoundTable;
            while (1) {
                if (((sound->type & 0x7F) == 5) && ((sound->bank & 0xF) == bank)) {
                    sound->type &= 0x7F;
                }
                if (sound->type == -1) {
                    break;
                }
                sound++;
            }
            if (request->handle < 0) {
                iopCommand(0x20B, 0, bank, 0);
                return 0;
            }
            i = 0;
            iopCommand(0x20A, request->sector, bank, request->sectors);
            list = (u32 *) (((u32) (sndBankHdr + 0x10)) | 0x20000000);
            sample = (SdBankSample *) (((u32) (sndBankHdr + 0x800)) | 0x20000000);
            do {
                if ((*list) >= 7001) {
                    scePrintf(D_003FE9A0, *list, ((SdBankHeader *) (((u32) sndBankHdr) | 0x20000000))->sound);
                } else {
                    sdSoundTable[*list].type |= ~0x7F;
                    value = sample->duration;
                    if (value <= 0) {
                        value = 0;
                    } else {
                        value &= 0xFFFF;
                    }
                    sdSoundTable[*list].u.key = value | ((sample->volume & 0x7FFF) << 16);
                    sdSoundTable[*list].sample = i;
                    sdSoundTable[*list].bank = bank;
                }
                i++;
                list++;
                sample++;
            } while (i < header->count);
            sndBankLoaded[bank] = 1;
            if (sndIopStatus->bank[bank] != 2) {
                do {
                    iopBusyWait();
                    iopUpdate();
                } while (sndIopStatus->bank[bank] != 2);
            }
            return bank;
        case 5:
            h = sdFindHandle(request->handle);
            if (h == NULL) {
                return -7;
            }
            if (h->state != 0) {
                return -2;
            }
            if (!(sound->type & 0x80)) {
                goto unknown;
            }
            h->type = type;
            h->fadeIndex = 0;
            h->target = 10000;
            h->gain = 10000;
            h->voice = -1;
            h->sound = request->sound;
            h->handle = request->handle;
            h->state = 1;
            break;
            marked:
            scePrintf(D_003FE980, header->sound);
            return 0;
        case 10:
        case 11:
            break;
    }
    return 0;
}

#include "sd.h"
/* G: 8 */

typedef struct  {
    u32 source;
    u32 destination;
    s32 size;
    u32 mode;
} Dma;
extern s32 sndBankLoadStep;
extern s32 sndBankSeq;
extern s32 sndBankBytesLeft;
extern u32 sndBankBytesSent;
extern u16 sndBankDmaId;
extern s32 sndBankSectors;
extern u32 sndBankData;
extern s32 sndBankSlot;
extern SdBankHeader *sndBankHdrPtr;
extern Dma sndBankDmaDesc;
extern void FlushCache(s32);
extern s32 SifSetDma();
extern s32 SifDmaStat(s32);

void sdPumpBankLoad(void) {
    s32 size;
    s32 i;
    s32 low;
    u32 *ids;
    SdBankSample *note;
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
            } while (SifDmaStat((s16) sndBankDmaId) >= 0);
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
            ids = (u32 *) (((u32) (sndBankHdr + 0x10)) | 0x20000000);
            note = (SdBankSample *) (((u32) (sndBankHdr + 0x800)) | 0x20000000);
            i = 0;
            do {
                if (*ids >= 7001) {
                    scePrintf(D_003FE9A0, *ids, *(u32 *) (((u32) sndBankHdr) | 0x20000000));
                } else {
                    sdSoundTable[*ids].type |= ~0x7F;
                    low = note->duration;
                    if (low <= 0) {
                        low = 0;
                    } else {
                        low &= 0xFFFF;
                    }
                    sdSoundTable[*ids].u.key = low | ((note->volume & 0x7FFF) << 16);
                    sdSoundTable[*ids].sample = i;
                    sdSoundTable[*ids].bank = sndBankSlot;
                }
                i++;
                ids++;
                note++;
            } while (i < sndBankHdrPtr->count);
            sndBankLoadStep++;
            sndBankLoaded[sndBankSlot] = 1;
        case 4:
            if (sndIopStatus->bank[sndBankSlot] != 2) {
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
