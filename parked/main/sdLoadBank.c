/* score 120: the entry flags and their low seven bits swap registers. */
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
extern s32 D_004018E0;
extern u8 *D_00401A4C;
extern s32 D_00401A48;
extern s32 D_00401A50;
extern s32 *D_00401A54;
extern s32 D_004017BC;
extern char D_004018D8[];
extern Sound *sdSoundTable;
extern u8 D_003F4E98[];
extern u8 D_003F4F80[];
extern char D_003FE980[];
extern IopStatus *D_004017A0;
extern void FlushCache(s32);
extern void *memcpy(void *, const void *, u32);
extern s32 func_0029C9D0(const u8 *, const char *, s32);
extern void scePrintf(char *, ...);
extern void iopUpdate(void);
extern void iopCommand(s32, s32, s32, s32);
extern void func_0027B068(void);
extern void func_00279E00(void);

s32 sdLoadBank(Request *request) {
    s32 offset;
    Sound *sound;
    u8 flags;
    while (D_004018E0 != 0) {
        iopUpdate();
        func_0027B068();
        func_00279E00();
    }
    FlushCache(0);
    D_00401A4C = request->data;
    D_00401A48 = ((*((s32 *) (request->data + 0xC))) + 0x7FF) / 2048;
    memcpy(D_003F4F80, D_00401A4C, 0x1000);
    D_004017BC = -0x10;
    D_00401A54 = (s32 *) D_003F4F80;
    for (offset = 0x10; offset < 0x1000; offset += 0x10) {
        if (func_0029C9D0(D_00401A4C + offset, D_004018D8, 4) == 0) {
            scePrintf(D_003FE980, *D_00401A54);
            return 0;
        }
    }
    request->bank = *D_00401A54;
    sound = &sdSoundTable[request->bank];
    D_00401A50 = sound->bank & 0xF;
    D_003F4E98[D_00401A50] = 0;
    sound = sdSoundTable;
    do {
        u8 v = sound->flags;
        s32 low = v & 0x7F;

        if (low == 5 && (sound->bank & 0xF) == D_00401A50) {
            do {
            } while (0);
            sound->flags = low;
            v = low;
        }
        sound++;
        flags = v;
    } while ((s8)flags != -1);
    if (request->id < 0) {
        iopCommand(0x20B, 0, D_00401A50, 0);
        return -2;
    }
    iopCommand(0x2D0, D_00401A50, D_00401A48, 0);
    while (iopUpdate(), D_004017A0->sequence != 10) {
        func_00279E00();
    }
    D_004018E0 = 1;
    return 0;
}
