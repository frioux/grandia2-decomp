/* Parked: score 9816. m2c's draft made to compile; not worked over yet. */
#include "common.h"
#include "slots.h"

extern s32 ptclBtlDustGroups;
extern void * func_0010F410(s32);
extern void * PtclBtlDustAlloc(void);
extern s32 PtclBtlDustGroupFindFree(void);

void PtclBtlDustSpawn(s32 arg0, void *arg1, f32 fparg0, f32 fparg1) {
    f32 (*temp_a1)();
    f32 temp_a0_2;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f0_5;
    f32 temp_f0_6;
    f32 temp_f20;
    f32 temp_f20_2;
    f32 var_f0;
    s32 *var_v1;
    s32 *var_v1_2;
    s32 temp_v0;
    s32 temp_v0_5;
    s32 var_s0;
    s32 var_s2;
    s32 var_s3;
    s32 var_s6;
    void *temp_a0;
    void *temp_a0_3;
    void *temp_v0_2;
    void *temp_v0_3;
    void *temp_v0_4;
    void *temp_v0_6;
    void *temp_v0_7;
    void *var_s1;

    switch (arg0) {                                 
    case 0x1:
        var_s1 = PtclBtlDustAlloc();
        if (var_s1 != 0) {
            (*(s32 *)((u8 *)(var_s1) + 8)) = arg0;
            (*(s32 *)((u8 *)(var_s1) + 0xC)) = 0;
            (*(f32 *)((u8 *)(var_s1) + 4)) = 40.0f;
            (*(f32 *)((u8 *)(var_s1) + 0)) = 1.0f;
            temp_f0 = (f32) ((s32 (*)())*(s32 *)syRandSlot)();
            (*(f32 *)((u8 *)(var_s1) + 0x14)) = 40.0f;
            (*(f32 *)((u8 *)(var_s1) + 0x10)) = (f32) (fparg0 + (((temp_f0 * 0.000030517578f) - 0.5f) * 20.0f));
            temp_f0_2 = (f32) (*(s32 (**)())syRandSlot)();
            (*(s32 *)((u8 *)(var_s1) + 0x1C)) = 0;
            var_f0 = ((temp_f0_2 * 0.000030517578f) - 0.5f) * 20.0f;
block_11:
            (*(f32 *)((u8 *)(var_s1) + 0x18)) = (f32) (fparg1 + var_f0);
        }
        return;
    case 0x2:
        var_s1 = PtclBtlDustAlloc();
        if (var_s1 != 0) {
            (*(s32 *)((u8 *)(var_s1) + 8)) = arg0;
            (*(s32 *)((u8 *)(var_s1) + 0xC)) = 0;
            (*(f32 *)((u8 *)(var_s1) + 0)) = 1.0f;
            (*(f32 *)((u8 *)(var_s1) + 4)) = 100.0f;
            temp_f0_3 = (f32) ((s32 (*)())*(s32 *)syRandSlot)() * 0.000030517578f;
            (*(f32 *)((u8 *)(var_s1) + 0x14)) = 80.0f;
            (*(f32 *)((u8 *)(var_s1) + 0x10)) = (f32) (fparg0 + ((temp_f0_3 - 0.5f) * 20.0f));
            temp_f0_4 = (f32) (*(s32 (**)())syRandSlot)();
            (*(s32 *)((u8 *)(var_s1) + 0x1C)) = 0;
            var_f0 = ((temp_f0_4 * 0.000030517578f) - 0.5f) * 20.0f;
            goto block_11;
        }
        break;
    case 0x80:
        temp_v0 = PtclBtlDustGroupFindFree();
        if (temp_v0 < 0x20) {
            temp_v0_2 = func_0010F410(0x74);
            (*(s32 *)((u8 *)(temp_v0_2) + 0)) = arg0;
            (*(s32 *)((u8 *)(temp_v0_2) + 4)) = 0;
            (&ptclBtlDustGroups)[temp_v0] = (s32) temp_v0_2;
            temp_f0_5 = (f32) (*(s32 (**)())syRandSlot)() * 0.000030517578f;
            (*(f32 *)((u8 *)(temp_v0_2) + 0xC)) = 40.0f;
            var_s0 = 0;
            var_s2 = 0;
            (*(f32 *)((u8 *)(temp_v0_2) + 8)) = (f32) (fparg0 + ((temp_f0_5 - 0.5f) * 20.0f));
            (*(f32 *)((u8 *)(temp_v0_2) + 0x10)) = (f32) (fparg1 + ((((f32) (*(s32 (**)())syRandSlot)() * 0.000030517578f) - 0.5f) * 20.0f));
loop_16:
            if (var_s0 < 8) {
                temp_v0_3 = PtclBtlDustAlloc();
                temp_a0 = temp_v0_2 + 0x54;
                *(s32 *)(temp_a0 + var_s2) = temp_v0_3;
                if (temp_v0_3 == 0) {
                    var_v1 = (var_s0 * 4) + temp_a0;
                    do {
                        *var_v1 = 0;
                        var_s0 += 1;
                        var_v1 += 4;
                    } while (var_s0 < 8);
                } else {
                    (*(s32 *)((u8 *)(temp_v0_3) + 8)) = 0;
                    (*(s32 *)((u8 *)(temp_v0_3) + 0x1C)) = 0;
                    (*(f32 *)((u8 *)(temp_v0_3) + 4)) = 40.0f;
                    (*(f32 *)((u8 *)(temp_v0_3) + 0)) = 1.0f;
                    temp_a0_2 = (*(f32 *)((u8 *)(temp_v0_2) + 0x10));
                    (*(s64 *)((u8 *)(temp_v0_3) + 0x10)) = ((s64) ((*(f32 *)((u8 *)(temp_v0_2) + 8))));
                    (*(f32 *)((u8 *)(temp_v0_3) + 0x18)) = temp_a0_2;
                    var_s0 += 1;
                    (*(f32 *)((u8 *)((temp_v0_2 + var_s2)) + 0x14)) = (f32) ((*(s32 (**)())njSinSlot)((s32) ((f32) (*(s32 (**)())syRandSlot)(temp_a0_2) * 0.000030517578f * 65536.0f)) * 128.0f);
                    temp_v0_4 = temp_v0_2 + var_s2;
                    var_s2 += 4;
                    (*(f32 *)((u8 *)(temp_v0_4) + 0x34)) = (f32) ((*(s32 (**)())njCosSlot)((s32) ((f32) (*(s32 (**)())syRandSlot)() * 0.000030517578f * 65536.0f)) * 128.0f);
                    goto loop_16;
                }
            }
        }
        break;
    case 0x81:
        temp_v0_5 = PtclBtlDustGroupFindFree();
        if (temp_v0_5 < 0x20) {
            temp_v0_6 = func_0010F410(0x34);
            (*(s32 *)((u8 *)(temp_v0_6) + 0)) = arg0;
            (*(s32 *)((u8 *)(temp_v0_6) + 4)) = 0;
            temp_a1 = *(f32 (**)())njSinSlot;
            (&ptclBtlDustGroups)[temp_v0_5] = (s32) temp_v0_6;
            temp_f20 = temp_a1((*(s32 *)((u8 *)(arg1) + 0xA8)), temp_a1);
            var_s3 = 0;
            temp_f0_6 = (f32) (*(s32 (**)())syRandSlot)() * 0.000030517578f;
            (*(f32 *)((u8 *)(temp_v0_6) + 0xC)) = 40.0f;
            var_s6 = 0;
            (*(f32 *)((u8 *)(temp_v0_6) + 8)) = (f32) (fparg0 + (temp_f20 * 50.0f) + ((temp_f0_6 - 0.5f) * 20.0f));
            temp_f20_2 = (*(f32 (**)())njCosSlot)((*(s32 *)((u8 *)(arg1) + 0xA8)));
            (*(f32 *)((u8 *)(temp_v0_6) + 0x10)) = (f32) (fparg1 + (temp_f20_2 * 50.0f) + ((((f32) (*(s32 (**)())syRandSlot)() * 0.000030517578f) - 0.5f) * 20.0f));
            (*(f32 *)((u8 *)(temp_v0_6) + 0x14)) = (f32) ((*(f32 (**)())njSinSlot)((*(s32 *)((u8 *)(arg1) + 0xA8)) - 0x6000) * 128.0f);
            (*(f32 *)((u8 *)(temp_v0_6) + 0x1C)) = (f32) ((*(f32 (**)())njCosSlot)((*(s32 *)((u8 *)(arg1) + 0xA8)) - 0x6000) * 128.0f);
            (*(f32 *)((u8 *)(temp_v0_6) + 0x18)) = (f32) ((*(f32 (**)())njSinSlot)((*(s32 *)((u8 *)(arg1) + 0xA8)) + 0x6000) * 128.0f);
            (*(f32 *)((u8 *)(temp_v0_6) + 0x20)) = (f32) ((*(f32 (**)())njCosSlot)((*(s32 *)((u8 *)(arg1) + 0xA8)) + 0x6000) * 128.0f);
loop_27:
            if (var_s3 < 4) {
                temp_v0_7 = PtclBtlDustAlloc();
                temp_a0_3 = temp_v0_6 + 0x24;
                *(s32 *)(temp_a0_3 + var_s6) = temp_v0_7;
                if (temp_v0_7 == 0) {
                    var_v1_2 = (var_s3 * 4) + temp_a0_3;
                    do {
                        *var_v1_2 = 0;
                        var_s3 += 1;
                        var_v1_2 += 4;
                    } while (var_s3 < 4);
                } else {
                    (*(f32 *)((u8 *)(temp_v0_7) + 0)) = 1.0f;
                    if (var_s3 & 1) {
                        (*(f32 *)((u8 *)(temp_v0_7) + 4)) = 60.0f;
                    } else {
                        (*(f32 *)((u8 *)(temp_v0_7) + 4)) = 40.0f;
                    }
                    (*(s32 *)((u8 *)(temp_v0_7) + 0x1C)) = 0;
                    var_s6 += 4;
                    (*(s32 *)((u8 *)(temp_v0_7) + 8)) = 0;
                    var_s3 += 1;
                    (*(s64 *)((u8 *)(temp_v0_7) + 0x10)) = ((s64) ((*(f32 *)((u8 *)(temp_v0_6) + 8))));
                    (*(f32 *)((u8 *)(temp_v0_7) + 0x18)) = (f32) (*(f32 *)((u8 *)(temp_v0_6) + 0x10));
                    goto loop_27;
                }
            }
        }
        break;
    }
}
