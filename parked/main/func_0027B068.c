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
extern s32 D_004018E0;
extern s32 D_00401A34;
extern s32 D_00401A38;
extern u32 D_00401A3C;
extern u16 D_00401A40;
extern s32 D_00401A48;
extern u32 D_00401A4C;
extern s32 D_00401A50;
extern Bank *D_00401A54[];
extern IopStatus *sndIopStatus;
extern Dma D_01140700;
extern Sound *sdSoundTable;
extern u8 D_003F4E98[];
extern u8 D_003F4F90[];
extern char D_003FE9A0[];
extern void FlushCache(s32);
extern s32 SifSetDma();
extern s32 SifDmaStat(s32);
extern void iopCommand(s32, s32, s32, s32);
extern void iopUpdate(void);
extern void func_00279E00(void);
extern void scePrintf(char *, ...);

void func_0027B068(void) {
    s32 size;
    s32 i;
    switch (D_004018E0) {
        case 0:
            break;
        case 1:
            FlushCache(0);
            D_004018E0++;
            D_00401A34 = 10;
            D_00401A38 = D_00401A48 << 11;
            D_00401A3C = 0;
        case 2:
            D_01140700.source = D_00401A4C;
            size = D_00401A38;
            if (size > 0x40000) {
            size = 0x40000;
        }
            D_01140700.destination = sndIopStatus->buffer;
            D_01140700.size = size;
            D_01140700.mode = 0;
            D_00401A40 = SifSetDma(&D_01140700, 1);
            do {
            for (i = 9999; i >= 0; i--) {
            }
        }
        while (SifDmaStat((s16) D_00401A40) >= 0);
            iopCommand(0x2D2, size, 0, 0);
            iopUpdate();
            D_004018E0++;
            break;
        case 3:
            iopUpdate();
            if (sndIopStatus->sequence == D_00401A34) {
            func_00279E00();
            return;
        }
            D_00401A38 -= 0x40000;
            D_00401A3C += 0x40000;
            D_00401A34 = sndIopStatus->sequence;
            D_00401A4C += 0x40000;
            if (D_00401A38 > 0) {
            D_004018E0 = 2;
            break;
        }
        {
            u32 *ids = (u32 *) (((u32) D_003F4F90) | 0x20000000);
            u32 *totals = (u32 *) (((u32) (D_003F4F90 - 0x10)) | 0x20000000);
            Note *note = (Note *) (((u32) (D_003F4F90 + 0x7F0)) | 0x20000000);
            for (i = 0; i < D_00401A54[0]->count; i++) {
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
                        sdSoundTable[*ids].bank = D_00401A50;
                    }
                }
                while (0);
                ids++;
                note++;
            }
        }
            D_004018E0++;
            D_003F4E98[D_00401A50] = 1;
        case 4:
            if (sndIopStatus->loaded[D_00401A50] != 2) {
            return;
        }
            iopCommand(0x2D4, 0, 0, 0);
            iopUpdate();
            D_004018E0++;
        case 5:
            if (sndIopStatus->sequence == 0) {
            D_004018E0 = 0;
        }
            break;
    }
}
