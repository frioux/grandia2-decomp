/* score 13653 - compiling draft, structure and types not yet matched */
#include "common.h"
#include "slots.h"

extern s32 camField;
extern s32 *fldModelTable;
extern s32 *gFldRainDrops;
extern s32 gFldRainDropFlags;
extern s32 gFldRainSplashes;
extern f32 D_0023B194;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} S0023B1B8;
extern S0023B1B8 D_0023B1B8;
extern s64 D_00245288;
extern s32 D_249768;
extern s32 D_0023B190;
extern s32 gFldRainVertexCount;
extern s32 gFldRainTriCount;
extern s32 gFldRainDropCount;
extern f32 D_0023B1A8;
extern f32 D_0023B1B0;
extern f32 D_0023B1C4;
extern s32 gFldRainSplashCount;
extern f32 D_0023B1CC;
extern s32 D_0023B1D0;
extern s32 D_0023B1F0;
extern void * FieldHeapAlloc();
extern void FieldHeapFree();
extern u8 * CamGet();
extern void FldRainDropSpawn();
extern void FldRainDropKill();
extern void FldRainSplashSpawn();
extern void FldRainSplashKill();
extern void FldRainTrisGather();
extern void FldRainTrisInit();

void FldRainUpdate(void) {
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f12;
    f32 temp_f12_2;
    f32 temp_f12_3;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f20;
    f32 temp_f20_2;
    f32 temp_f21;
    f32 temp_f25;
    f32 temp_f26;
    f32 temp_f27;
    f32 temp_f28;
    f32 var_f21;
    f32 var_f22;
    f32 var_f23;
    f32 var_f24;
    s32 *temp_a0;
    s32 temp_s4;
    s32 temp_v0_10;
    s32 temp_v0_11;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v0_4;
    s32 temp_v0_5;
    s32 temp_v0_6;
    s32 var_s0;
    s32 var_s1;
    s32 var_s1_2;
    s32 var_s1_3;
    s32 var_s1_4;
    s32 var_s2;
    s32 var_s2_2;
    s8 temp_v0_7;
    s8 temp_v1;
    u8 *temp_v0;
    u8 *temp_a0_2;
    u8 *temp_a1;
    u8 *temp_s2;
    u8 *temp_s3;
    u8 *temp_v0_8;
    u8 *temp_v0_9;

    if (gFldRainDropCount > 0) {
        temp_v0 = CamGet();
        temp_f28 = (*(f32 *)((u8 *)(&camField) + 0x48)) + D_0023B1A8;
        temp_f27 = *(f32 *)0x249768 - (*(f32 *)((u8 *)(temp_v0) + 0x44));
        temp_f26 = (*(f32 *)((u8 *)(&D_249768) + 4)) - (*(f32 *)((u8 *)(temp_v0) + 0x48));
        temp_f25 = (*(f32 *)((u8 *)(&D_249768) + 8)) - (*(f32 *)((u8 *)(temp_v0) + 0x4C));
        if (D_0023B1D0 == 0) {
            var_f23 = temp_f25 * 0.2f;
            var_f24 = temp_f27 * 0.2f;
            var_f22 = temp_f26 * 0.2f;
        } else {
            var_f22 = 0.0f;
            var_f24 = 0.0f;
            var_f23 = 0.0f;
        }
        if ((*(f32 (**)())njSqrtSlot)(&D_249768, (var_f24 * var_f24) + (var_f22 * var_f22) + (var_f23 * var_f23)) > 300.0f) {
            var_f22 = 0.0f;
            var_f24 = 0.0f;
            var_f23 = 0.0f;
        }
        var_s1 = 0;
        if (gFldRainDropCount > 0) {
            temp_v0_2 = gFldRainDropFlags;
            do {
                temp_s4 = var_s1 * 8;
                if (*(u8 *)(temp_s4 + temp_v0_2) != 0) {
                    temp_s3 = gFldRainDrops + (var_s1 * 0x18);
                    temp_s2 = temp_s3 + 0xC;
                    (*(f32 *)((u8 *)(temp_s3) + 0xC)) = (f32) ((*(f32 *)((u8 *)(temp_s3) + 0xC)) + (*(f32 *)((u8 *)(&D_0023B1B8) + 0)));
                    (*(f32 *)((u8 *)(temp_s2) + 4)) = (f32) ((*(f32 *)((u8 *)(temp_s2) + 4)) + (*(f32 *)((u8 *)(&D_0023B1B8) + 4)));
                    (*(f32 *)((u8 *)(temp_s2) + 8)) = (f32) ((*(f32 *)((u8 *)(temp_s2) + 8)) + (*(f32 *)((u8 *)(&D_0023B1B8) + 8)));
                    if (D_0023B1D0 == 1) {
                        (*(f32 *)((u8 *)(temp_s3) + 0xC)) = (f32) ((*(f32 *)((u8 *)(temp_s3) + 0xC)) - temp_f27);
                        (*(f32 *)((u8 *)(temp_s2) + 4)) = (f32) ((*(f32 *)((u8 *)(temp_s2) + 4)) - temp_f26);
                        (*(f32 *)((u8 *)(temp_s2) + 8)) = (f32) ((*(f32 *)((u8 *)(temp_s2) + 8)) - temp_f25);
                    }
                    temp_f12 = (*(f32 *)((u8 *)(temp_s3) + 0xC)) - ((*(f32 *)((u8 *)(&camField) + 4)) * 0.4f);
                    temp_f0 = (*(f32 *)((u8 *)(temp_s2) + 4)) - ((*(f32 *)((u8 *)(&camField) + 8)) * 0.8f);
                    temp_f1 = (*(f32 *)((u8 *)(temp_s2) + 8)) - ((*(f32 *)((u8 *)(&camField) + 0xC)) * 0.4f);
                    temp_f0_2 = njSqrt((temp_f12 * temp_f12) + (temp_f0 * temp_f0) + (temp_f1 * temp_f1));
                    if (temp_f0_2 <= (*(f32 *)((u8 *)(&camField) + 0x50))) {
                        temp_f21 = 1.0f - (temp_f0_2 / (*(f32 *)((u8 *)(&camField) + 0x50)));
                        (*(f32 *)((u8 *)((temp_s4 + gFldRainDropFlags)) + 4)) = (f32) (temp_f21 + 1.0f);
                        var_f21 = (temp_f21 * 4.0f) + 1.0f;
                    } else {
                        var_f21 = (*(f32 *)((u8 *)(&camField) + 0x50)) / temp_f0_2;
                        (*(f32 *)((u8 *)((temp_s4 + gFldRainDropFlags)) + 4)) = var_f21;
                    }
                    temp_f20 = D_0023B1C4;
                    temp_f20_2 = temp_f20 / njSqrt(D_0023B1B8.x * D_0023B1B8.x + D_0023B1B8.y * D_0023B1B8.y + D_0023B1B8.z * D_0023B1B8.z);
                    (*(f32 *)((u8 *)(temp_s3) + 0)) = (f32) (((*(f32 *)((u8 *)(temp_s3) + 0xC)) - ((*(f32 *)((u8 *)(&D_0023B1B8) + 0)) * temp_f20_2 * var_f21)) - (var_f24 * temp_f20_2 * var_f21));
                    temp_f1_2 = ((*(f32 *)((u8 *)(temp_s2) + 4)) - ((*(f32 *)((u8 *)(&D_0023B1B8) + 4)) * temp_f20_2 * var_f21)) - (var_f22 * temp_f20_2 * var_f21);
                    (*(f32 *)((u8 *)(temp_s3) + 4)) = temp_f1_2;
                    (*(f32 *)((u8 *)(temp_s3) + 8)) = (f32) (((*(f32 *)((u8 *)(temp_s2) + 8)) - ((*(f32 *)((u8 *)(&D_0023B1B8) + 8)) * temp_f20_2 * var_f21)) - (var_f23 * temp_f20_2 * var_f21));
                    if (temp_f1_2 < temp_f28) {
                        FldRainDropKill(var_s1);
                    }
                }
                var_s1 += 1;
            } while (var_s1 < gFldRainDropCount);
        }
        temp_f12_2 = (*(f32 *)&D_0023B190) + D_0023B1B0;
        D_0023B190 = (*(s32 *)&temp_f12_2);
        if (temp_f12_2 >= 1.0f) {
            temp_f0_3 = (*(f32 (**)())floorfSlot)(temp_f12_2);
            var_s2 = (s32) temp_f0_3;
            D_0023B190 = ((s32) (((*(f32 *)&D_0023B190) - temp_f0_3)));
        } else {
            var_s2 = 0;
        }
        var_s1_2 = 0;
        if ((gFldRainDropCount > 0) && (var_s2 > 0)) {
            temp_v0_3 = gFldRainDropFlags;
loop_23:
            temp_v0_4 = gFldRainDropCount;
            if (*(u8 *)((var_s1_2 * 8) + temp_v0_3) == 0) {
                var_s2 -= 1;
                FldRainDropSpawn(var_s1_2);
            }
            var_s1_2 += 1;
            if ((var_s1_2 < temp_v0_4) && (var_s2 > 0)) {
                goto loop_23;
            }
        }
        (*(f32 *)((u8 *)(&D_249768) + -0x6898)) = (f32) (*(f32 *)((u8 *)(temp_v0) + 0x44));
        (*(f32 *)((u8 *)(&D_249768) + 4)) = (f32) (*(f32 *)((u8 *)(temp_v0) + 0x48));
        (*(f32 *)((u8 *)(&D_249768) + 8)) = (f32) (*(f32 *)((u8 *)(temp_v0) + 0x4C));
        *(f32 *)0x249774 = ((f32) (((((((double)(s32) ((*(s32 *)((u8 *)(temp_v0) + 0x58))))) * ((s32) D_00245288))) * ((s32) (0xFBC0 << 0x2E)))));
        if (D_0023B1F0 != 0) {
            var_s1_3 = 0;
            if (gFldRainSplashCount > 0) {
                temp_v0_5 = gFldRainSplashes;
                do {
                    temp_a1 = temp_v0_5 + (var_s1_3 * 0x10);
                    temp_v0_6 = gFldRainSplashCount;
                    if ((*(s8 *)((u8 *)(temp_a1) + 0)) != 0) {
                        temp_v0_7 = (*(u8 *)((u8 *)(temp_a1) + 2)) + 1;
                        (*(u8 *)((u8 *)(temp_a1) + 2)) = (u8) temp_v0_7;
                        if (temp_v0_7 >= (*(s8 *)((u8 *)(temp_a1) + 3))) {
                            (*(u8 *)((u8 *)(temp_a1) + 2)) = 0U;
                            temp_v1 = (*(u8 *)((u8 *)(temp_a1) + 1)) + 1;
                            (*(u8 *)((u8 *)(temp_a1) + 1)) = (u8) temp_v1;
                            if (temp_v1 >= 8) {
                                FldRainSplashKill(var_s1_3);
                            }
                        }
                    }
                    var_s1_3 += 1;
                } while (var_s1_3 < temp_v0_6);
            }
            temp_f12_3 = D_0023B194 + D_0023B1CC;
            D_0023B194 = temp_f12_3;
            if (temp_f12_3 >= 1.0f) {
                temp_f0_4 = (*(s32 (**)())floorfSlot)(temp_f12_3);
                var_s2_2 = (s32) temp_f0_4;
                D_0023B194 -= temp_f0_4;
            } else {
                var_s2_2 = 0;
            }
            *(void **)0x249778 = FieldHeapAlloc(0x3000);
            temp_v0_8 = FieldHeapAlloc(0x5000);
            *(void **)0x24977C = temp_v0_8;
            if (*(void **)0x249778 != 0) {
                if (temp_v0_8 != 0) {
                    gFldRainVertexCount = 0;
                    var_s0 = 0;
                    gFldRainTriCount = 0;
                    if (*fldModelTable > 0) {
                        temp_a0 = fldModelTable;
                        do {
                            temp_v0_9 = (*(void **)((u8 *)(&temp_a0[var_s0]) + 4));
                            if ((*(u16 *)((u8 *)(temp_v0_9) + 0x32)) & 1) {
                                FldRainTrisGather((*(void **)((u8 *)(temp_v0_9) + 0x2C)));
                            }
                            var_s0 += 1;
                        } while (var_s0 < *temp_a0);
                    }
                    var_s1_4 = 0;
                    FldRainTrisInit();
                    if ((gFldRainSplashCount > 0) && (var_s2_2 > 0)) {
                        temp_v0_10 = gFldRainSplashes;
loop_51:
                        temp_v0_11 = gFldRainSplashCount;
                        if (*(u8 *)((var_s1_4 * 0x10) + temp_v0_10) == 0) {
                            var_s2_2 -= 1;
                            FldRainSplashSpawn(var_s1_4);
                        }
                        var_s1_4 += 1;
                        if (var_s1_4 < temp_v0_11) {
                            if (var_s2_2 <= 0) {

                            } else {
                                goto loop_51;
                            }
                        }
                    }
                    goto block_56;
                }
            } else {
block_56:
                if ((s32) *(void **)0x24977C != 0) {
                    FieldHeapFree((s32) *(void **)0x24977C);
                }
            }
            temp_a0_2 = *(void **)0x249778;
            if (temp_a0_2 != 0) {
                FieldHeapFree((s32) temp_a0_2);
            }
        }
    }
}
