/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s32 unk8;
    s32 unkC;
} Info;

Info *sceGsGetGParam(void);

s16 func_00286C98(s16 psm, s16 w, s16 h) {
    Info *gp;
    s32 fbw;
    s32 fbh;

    gp = sceGsGetGParam();
    fbw = (w + 63) / 64;
    if (psm & 2) {
        fbh = (h + 63) / 64;
    } else {
        fbh = (h + 31) / 32;
    }
    if ((*(u64 *)gp & 0x0000FFFF0000FFFFLL) == 1) {
        return fbw * fbh;
    }
    return fbw * fbh * 2;
}
