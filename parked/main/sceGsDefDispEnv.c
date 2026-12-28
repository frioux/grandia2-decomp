/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
/* score 4560 */
#include "common.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s32 unk8;
    s32 unkC;
} Info;
typedef struct {
    u64 pmode;
    u64 smode2;
    u64 dispfb;
    u64 display;
    u64 bgcolor;
} DispEnv;

Info *sceGsGetGParam(void);
void printf(const char *, ...);
extern char D_003FFCD0[];

void sceGsDefDispEnv(DispEnv *disp, s16 psm, s16 w, s16 h, s16 dx, s16 dy) {
    Info *gp;
    s32 magh;

    gp = sceGsGetGParam();
    disp->pmode = 0x66;
    disp->smode2 = gp->unk0 ? (gp->unk4 ? 3 : 1) : 2;
    disp->dispfb = ((u64)(psm & 0xF) << 15) | ((u64)(((w + 63) >> 6) & 0x3F) << 9);
    if (gp->unk2 == 2) {
        if (gp->unk0 == 1) {
            magh = (w + 2559) / w;
            disp->display = (((u64)(magh - 1) << 23) | ((u64)(magh * w - 1) << 32))
                | (((dx * magh + 636) & 0xFFF) | ((u64)(gp->unk4 ? h * 2 - 1 : h - 1) << 44))
                | ((u64)((dy + 50) & 0xFFF) << 12);
        } else {
            magh = (w + 2559) / w;
            disp->display = (((u64)(magh - 1) << 23) | ((u64)(w * magh - 1) << 32))
                | (((dx * magh + 636) & 0xFFF) | ((u64)(h - 1) << 44))
                | ((u64)((dy + 25) & 0xFFF) << 12);
        }
    } else if (gp->unk2 == 3) {
        if (gp->unk0 == 1) {
            magh = (w + 2559) / w;
            disp->display = (((u64)(magh - 1) << 23) | ((u64)(magh * w - 1) << 32))
                | (((dx * magh + 656) & 0xFFF) | ((u64)(gp->unk4 ? h * 2 - 1 : h - 1) << 44))
                | ((u64)((dy + 72) & 0xFFF) << 12);
        } else {
            magh = (w + 2559) / w;
            disp->display = (((u64)(magh - 1) << 23) | ((u64)(w * magh - 1) << 32))
                | (((dx * magh + 656) & 0xFFF) | ((u64)(h - 1) << 44))
                | ((u64)((dy + 36) & 0xFFF) << 12);
        }
    } else {
        printf(D_003FFCD0);
    }
    disp->bgcolor = 0;
}
