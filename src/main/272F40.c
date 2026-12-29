#include "common.h"

extern void *thTexMemListGet(void *);
extern void thTexRelease(void *, s32);
extern s32 thTexReadHeader(void *, s32 *);
extern void thTexInfoCopy(s32, void *);
extern void thTexLoadPixels(void *, s32, s32 *);
extern void scePrintf(s32 *);
extern void *thTexMan_Entry(s32);
extern s32 thTex_fread(s32);
extern s32 thTexWorkBuffer;
extern s32 thTexConvBuffer;

s32 thTex_Load_TEXNAME(void *arg0) {
    s32 temp_a0;
    s32 temp_s0;
    s32 temp_v0_2;
    s32 temp_v1;
    void *temp_v0;
    void *var_a0;
    var_a0 = (void *) 0xFFFFFFFF;
    if ((*((s32 *) (((u8 *) arg0) + 4))) & 0x800000) {
        var_a0 = *((void **) (((u8 *) arg0) + 8));
    }
    temp_v0 = thTexMemListGet(var_a0);
    *((void **) (((u8 *) arg0) + 8)) = temp_v0;
    if (temp_v0 == 0) {
        scePrintf(STR_003FE4D8);
        while (1) {
        }
    }
    if ((*((s32 *) (((u8 *) temp_v0) + 0x34))) != 0) {
        temp_s0 = *((s32 *) (((u8 *) temp_v0) + 0));
        thTexRelease(temp_v0, 1);
        *((s32 *) (((u8 *) temp_v0) + 0)) = temp_s0;
    }
    temp_v1 = *((s32 *) (((u8 *) arg0) + 4));
    if (temp_v1 & 0x40000000) {
        temp_a0 = *((s32 *) (((u8 *) arg0) + 0));
        if (temp_a0 != 0) {
            thTexInfoCopy(temp_a0, temp_v0 + 0x14);
        }
        thTexLoadPixels(temp_v0, *((s32 *) (((u8 *) temp_v0) + 0x14)), 0);
    } else
        if (temp_v1 & 0x10000000) {
        scePrintf(STR_003FE508);
    } else
        if (thTex_fread(*((s32 *) (((u8 *) arg0) + 0))) != 0) {
        temp_v0_2 = thTexReadHeader(temp_v0, &thTexWorkBuffer);
        if (temp_v0_2 != 0) {
            thTexLoadPixels(temp_v0, temp_v0_2, &thTexConvBuffer);
        } else {
            scePrintf(STR_003FE550);
        }
    }
    *((void **) (((u8 *) thTexMan_Entry(*((s32 *) (((u8 *) temp_v0) + 0)))) + 4)) = temp_v0;
    *((u16 *) (((u8 *) temp_v0) + 0x40)) = (u16) ((*((u16 *) (((u8 *) temp_v0) + 0x40))) + 1);
    return 1;
}
