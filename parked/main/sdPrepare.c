/* PARKED: 68.7% by the diff score, same size; most differences are register choice. Real ones: store order after command 0x208, the order of the marked/sample cases tail, the busy test of the disc read (bnez form), and the uncached pointers built from D_003F4F90. */
/* G: 8 */
#include "common.h"
#include "field_msg.h"

#undef sdGetStatus
#undef sdPlay
#undef sdStop

/* One of the sound driver's 64 handles (0x3F6F80). */
typedef struct {
    s32 handle;
    s8 state;      /* 0 free, 1 loading, 2 ready, 3 playing, -1 ended */
    s8 type;       /* sound type: 4 stream, 5 sample, 10 */
    u8 attr;       /* byte 1 of the sound table record */
    s8 sample;     /* sample: number in its bank; stream: start when ready */
    s16 voice;     /* sample: voice (-1 none) */
    s16 bank;      /* sample: bank; stream: stream channel */
    s16 volume;
    s16 unkE;
    s16 pan;
    s16 unk12;
    s16 left;
    s16 right;
    s32 base;      /* sample volume, 0..10000 */
    s32 fadeIndex;
    s32 sound;     /* sound number */
    s32 gain;      /* fade: current gain, 0..10000 */
    s32 target;    /* fade: gain to reach */
    s32 duration;  /* ticks after which the handle is freed; <= 0: none */
    s32 position;  /* ticks spent playing */
    s32 pitch;    /* sample: playback rate, 0x10000 = as recorded */
    s32 doppler;  /* rate change per step of distance volume */
    u8 unk3C[0x24];
    s32 core;      /* stream: channel + 2 */
    s32 userVolume; /* (volume + 1) << 8 */
} SdHandle;

/* One 8-byte record of the sound table, GR2.IDX. */
typedef struct {
    s8 type;   /* low 7 bits: 4 stream, 5 sample, 9 bank, 10; 0x80: loaded */
    u8 attr;
    s8 bank;   /* stream: channel (0 or 1); sample and bank: bank, low 4 bits */
    u8 sample; /* number in the bank */
    union {
        u32 key; /* stream: the key in STZ.IDX */
        struct {
            u16 duration; /* ticks */
            s16 volume;   /* 0..10000 */
        } s;
    } u;
} SdSound;

extern SdSound *D_004018E8; /* GR2.IDX */
extern SdHandle *sdFindHandle(s32 handle);

typedef struct {
    s32 handle;
    s32 sound;
    s32 sector; /* bank: where its header is on the disc */
    s32 sectors;
} SdPrepareRequest;

typedef struct {
    s16 open;
    u8 pad[14];
} SdStreamChannel;

/* The head of a bank's header: its own sound number, then the count of the
 * sound numbers listed at +0x10. */
typedef struct {
    u32 sound;
    u32 unk4;
    s32 count;
    u32 unkC;
} SdBankHeader;

typedef struct {
    u8 pad0[6];
    s16 duration;
    u8 pad8[6];
    u16 volume;
} SdBankSample;

typedef struct {
    u8 pad0[0x30];
    s8 bank[16]; /* 2: loaded */
} SdIopStatus;

extern SdStreamChannel D_003F2BD0[];
extern s8 D_003F4E98[16];
extern u8 D_003F4F80[];
extern u32 D_003F4F90[]; /* the sound numbers: D_003F4F80 + 0x10 */
extern char D_003FE970[];
extern char D_003FE980[];
extern char D_003FE9A0[];
extern SdIopStatus *D_004017A0;
extern s32 D_004017BC;
extern char D_004018D8[];
extern s32 D_004018EC; /* first sector of GR2.STZ */
extern s32 func_00274FD0(s32, s32, s32, s32);
extern void func_00274E10(void);
extern s32 func_00275A10(s32, void *, s32);
extern void func_00275A98(s32, void *, s32);
extern s32 func_00275BE0(s32, s32);
extern s32 func_002764A8(void);
extern void func_00279E00(void);
extern s32 func_0027BB50(s32 channel);
extern s32 func_0027BD40(SdHandle *h);
extern s32 func_0027BE70(s32 channel, s32 key, s32 *sectors);
extern void func_0029AFB0(char *, ...);
extern s32 func_0029C9D0(void *, void *, s32);
extern void func_002A6A80(char *, ...);

/* Prepares a sound according to its type in the sound table. */
s32 sdPrepare(SdPrepareRequest *request) {
    SdSound *sound;
    SdSound *s;
    SdHandle *h;
    SdBankHeader *header;
    SdBankSample *sample;
    u32 *list;
    s32 type;
    s32 other;
    s32 value;
    s32 entry;
    s32 count;
    s32 bank;
    s32 i;

    if (request->sound == -1) {
        type = 9;
    } else {
        sound = &D_004018E8[request->sound];
        type = sound->type & 0x7F;
    }
    switch ((s8)type) {
    case 4:
        h = sdFindHandle(request->handle);
        if (h == NULL) {
            return -3;
        }
        if (D_003F2BD0[(s8)sound->bank + 2].open != 0) {
            other = func_0027BB50((s8)sound->bank);
            if (other < 0) {
                func_00274FD0(0x228, (s8)sound->bank, 0, 0);
            } else {
                func_0027BD40(sdFindHandle(other));
            }
        }
        D_003F2BD0[(s8)sound->bank + 2].open = 1;
        if (h->state > 0) {
            return -2;
        }
        entry = func_0027BE70((s8)sound->bank, sound->u.key, &value);
        if (entry == -4) {
    unknown:
    default:
            return -1;
        }
        if ((s8)sound->bank >= 2) {
            return -2;
        }
        if (func_00274FD0(0x208, (s8)sound->bank, (entry & 0xFFFFF) + D_004018EC, value) != 0) {
        h->state = 1;
        h->type = type;
        h->sample = 0;
        h->attr = sound->attr;
        h->voice = (u32)entry >> 31;
        h->bank = (s8)sound->bank;
        h->core = (s8)sound->bank + 2;
        h->gain = 10000;
        h->handle = request->handle;
        h->duration = -1;
        h->fadeIndex = 0;
        h->target = 10000;
        } else {
            return -0xB;
        }
        break;
    case 9:
        if (request->sectors < 2) {
            func_0029AFB0(D_003FE970, request->sectors);
            for (;;) {
            }
        }
        for (;;) {
            count = func_00275BE0(request->sector, 0);
            if (!(request->sectors < 8 ? count < 2 : count < 8)) {
                break;
            }
            func_00279E00();
            func_00274E10();
        }
        func_00275A98(request->sector, D_003F4F80, 2);
        do {
            for (i = 0xFFF; i >= 0; i--) {
            }
        } while (func_002764A8() != 1);
        D_004017BC = -0x10;
        if (func_00275A10(request->sector, D_003F4F80, 1) <= 0) {
            return -0xA;
        }
        header = (SdBankHeader *)((u32)D_003F4F80 | 0x20000000);
        request->sound = header->sound;
        sound = &D_004018E8[header->sound];
        for (i = 0x10; i < 0x1000; i += 0x10) {
            if (func_0029C9D0(&D_003F4F80[i], D_004018D8, 4) == 0) {
                goto marked;
            }
        }
        bank = sound->bank & 0xF;
        D_003F4E98[bank] = 0;
        s = D_004018E8;
        do {
            if ((s->type & 0x7F) == 5 && (s->bank & 0xF) == bank) {
                s->type &= 0x7F;
            }
        } while ((s8)(s++)->type != -1);
        if (request->handle < 0) {
            func_00274FD0(0x20B, 0, bank, 0);
            return 0;
        }
        func_00274FD0(0x20A, request->sector, bank, request->sectors);
        sample = (SdBankSample *)((u32)&D_003F4F90[0x7F0 / 4] | 0x20000000);
        list = (u32 *)((u32)D_003F4F90 | 0x20000000);
        i = 0;
        do {
            if (*list >= 7001) {
                func_002A6A80(D_003FE9A0, *list, ((SdBankHeader *)((u32)&D_003F4F90[-4] | 0x20000000))->sound);
            } else {
                D_004018E8[*list].type |= ~0x7F;
                value = sample->duration;
                if (value <= 0) {
                    value = 0;
                } else {
                    value &= 0xFFFF;
                }
                D_004018E8[*list].u.key = value | ((sample->volume & 0x7FFF) << 16);
                D_004018E8[*list].sample = i;
                D_004018E8[*list].bank = bank;
            }
            i++;
            list++;
            sample++;
        } while (i < header->count);
        D_003F4E98[bank] = 1;
        if (D_004017A0->bank[bank] != 2) {
            do {
                func_00279E00();
                func_00274E10();
            } while (D_004017A0->bank[bank] != 2);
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
        h->state = 1;
        h->handle = request->handle;
        break;
    marked:
        func_002A6A80(D_003FE980, header->sound);
        break;
    case 10:
    case 11:
        break;
    }
    return 0;
}
