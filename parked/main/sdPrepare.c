/* PARKED: score 1440, 1456 bytes against the disc's 1424; most differences are
 * register choice. Seen earlier and worth checking: store order after command
 * 0x208, the order of the marked/sample cases tail, the busy test of the disc
 * read (bnez form), and the uncached pointers built from sndBankHdrIds. */
#include "common.h"
/* G: 8 */

typedef struct  {
    s32 handle;
    s8 state;
    s8 type;
    u8 attr;
    s8 sample;
    s16 voice;
    s16 bank;
    s16 volume;
    s16 unkE;
    s16 pan;
    s16 unk12;
    s16 left;
    s16 right;
    s32 base;
    s32 fadeIndex;
    s32 sound;
    s32 gain;
    s32 target;
    s32 duration;
    s32 position;
    s32 pitch;
    s32 doppler;
    u8 unk3C[0x24];
    s32 core;
    s32 userVolume;
} SdHandle;
typedef struct  {
    s8 type;
    u8 attr;
    s8 bank;
    u8 sample;
    union  {
        u32 key;
        struct  {
            u16 duration;
            s16 volume;
        } s;
    } u;
} SdSound;
typedef struct  {
    s8 state;
    s8 type;
    u8 unk2;
    u8 result;
    s32 unk4;
    s32 unk8;
    s32 position;
} SdStatus;
extern SdSound *sdSoundTable;
extern SdHandle *sdFindHandle(s32 handle);
extern SdSound *sdSoundTable;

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
    s8 bank[16];
} SdIopStatus;
extern SdStreamChannel sndStrmSlots[];
extern s8 sndBankLoaded[16];
extern u8 sndBankHdr[];
extern u32 sndBankHdrIds[];
extern char D_003FE970[];
extern char D_003FE980[];
extern char D_003FE9A0[];
extern SdIopStatus *sndIopStatus;
extern s32 sndStrmFetchSlot;
extern char D_004018D8[];
extern s32 D_004018EC;
extern s32 iopCommand(s32, s32, s32, s32);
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
    SdSound *s;
    SdHandle *h;
    SdBankHeader *header;
    SdBankSample *sample;
    u32 *list;
    s8 type;
    s32 other;
    s32 value;
    s32 entry;
    s32 count;
    s32 bank;
    s32 i;
    if (request->sound == (-1)) {
        type = 9;
    } else {
        sound = &sdSoundTable[request->sound];
        type = sound->type & 0x7F;
    }
    switch ((s8) type) {
        case 4:
            h = sdFindHandle(request->handle);
            if (h == ((void *) 0)) {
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
            entry = sdFindStz((s8) sound->bank, sound->u.key, &value);
            if (entry == (-4)) {
            unknown:
            default:
                return -1;
        }
            if (((s8) sound->bank) >= 2) {
            return -2;
        }
            if (iopCommand(0x208, (s8) sound->bank, (entry & 0xFFFFF) + D_004018EC, value) != 0) {
            h->state = 1;
            h->type = type;
            h->sample = 0;
            h->attr = sound->attr;
            h->bank = (s8) sound->bank;
            h->voice = entry < 0;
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
            for (;;) {
            count = fsAvailable(request->sector, 0);
            if (!((request->sectors >= 8) ? (count < 8) : (count < 2))) {
                break;
            }
            iopBusyWait();
            iopUpdate();
        }
            fsStartTransfer(request->sector, sndBankHdr);
            do {
        }
        while (0);
            do {
            for (i = 0xFFF; i >= 0; i--) {
            }
        }
        while (fsTransferDone() != 1);
            sndStrmFetchSlot = -0x10;
            if (fsTransfer(request->sector, sndBankHdr, 1) <= 0) {
            return -0xA;
        }
            header = (SdBankHeader *) (((u32) sndBankHdr) | 0x20000000);
            sound = &sdSoundTable[header->sound];
            do {
        }
        while (0);
            request->sound = header->sound;
            for (i = 0x10; i < 0x1000; i += 0x10) {
            if (strncmp(&sndBankHdr[i], D_004018D8, 4) == 0) {
                goto marked;
            }
        }
            bank = sound->bank & 0xF;
            sndBankLoaded[bank] = 0;
            s = sdSoundTable;
            while (1) {
            if (((s->type & 0x7F) == 5) && ((s->bank & 0xF) == bank)) {
                s->type &= 0x7F;
            }
            if (((s8) s->type) == (-1)) {
                break;
            }
            s++;
        }
            if (request->handle < 0) {
            iopCommand(0x20B, 0, bank, 0);
            return 0;
        }
            i = 0;
            iopCommand(0x20A, request->sector, bank, request->sectors);
            list = (u32 *) (((u32) sndBankHdrIds) | 0x20000000);
            sample = (SdBankSample *) (((u32) (&sndBankHdrIds[0x7F0 / 4])) | 0x20000000);
            do {
            if ((*list) >= 7001) {
                scePrintf(D_003FE9A0, *list, ((SdBankHeader *) (((u32) (&sndBankHdrIds[-4])) | 0x20000000))->sound);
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
        }
        while (i < header->count);
            sndBankLoaded[bank] = 1;
            if (sndIopStatus->bank[bank] != 2) {
            do {
                iopBusyWait();
                iopUpdate();
            }
            while (sndIopStatus->bank[bank] != 2);
        }
            return bank;
        case 5:
            h = sdFindHandle(request->handle);
            if (h == ((void *) 0)) {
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
            break;
        case 10:
        case 11:
            break;
    }
    return 0;
}
