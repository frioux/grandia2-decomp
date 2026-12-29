/* score 10729 - compiling draft, structure and types not yet matched */
#pragma nosched
#include "common.h"

extern s32 gFldRainVertexCount;
extern s32 gFldRainTriCount;
extern f32 gFldRainSpread;
extern u8 * CamGet();

void FldRainTrisGather(u8 *arg0) {
    s32 saved_reg_s2;
    f32 temp_f1;
    f32 temp_f2;
    f32 var_f3;
    s16 *var_a3;
    s16 temp_a1;
    s16 temp_a1_2;
    s16 temp_t5;
    s16 temp_t7;
    s16 var_a1;
    s32 temp_a0_4;
    s32 temp_t2;
    s32 temp_t5_2;
    s32 temp_t7_2;
    s32 temp_v0;
    s32 temp_v1;
    s32 var_s0_2;
    s32 var_s2;
    s32 var_t0_2;
    s32 var_t1;
    s32 var_t3_2;
    s32 var_v0;
    u16 *temp_a3;
    u16 *temp_a3_2;
    u16 temp_v1_2;
    u16 var_t0;
    u16 var_t2;
    u16 var_t3;
    u32 temp_t0;
    u8 *temp_s1;
    u8 *temp_a0;
    u8 *temp_a0_2;
    u8 *temp_a0_3;
    u8 *temp_a0_5;
    u8 *temp_a2;
    u8 *temp_a2_2;
    u8 *temp_a2_3;
    u8 *temp_v0_2;
    u8 *var_a2;
    u8 *var_a2_2;
    u8 *var_s0;
    u8 *var_t1_2;

    var_s2 = saved_reg_s2;
    var_s0 = arg0;
loop_1:
    temp_s1 = CamGet();
    if ((*(s16 *)((u8 *)(var_s0) + 0)) != 0x1001) {
        temp_a0 = (*(void **)((u8 *)(var_s0) + 0x30));
        if (temp_a0 != 0) {
            FldRainTrisGather(temp_a0);
        }
        temp_a0_2 = (*(void **)((u8 *)(var_s0) + 0x34));
        if (temp_a0_2 != 0) {
            FldRainTrisGather(temp_a0_2);
        }
        if ((*(u16 *)((u8 *)(var_s0) + 0x3A)) & 1) {
            temp_a0_3 = (*(void **)((u8 *)(var_s0) + 8));
            if (temp_a0_3 != 0) {
                temp_a2 = (*(void **)((u8 *)(temp_a0_3) + 0));
                var_a3 = (*(s16 **)((u8 *)(temp_a0_3) + 4));
                if ((temp_a2 != 0) && (var_a3 != 0)) {
                    temp_t7 = (*(s16 *)((u8 *)(temp_a2) + 0));
                    temp_t5 = (*(s16 *)((u8 *)(temp_a2) + 6));
                    if ((u32) (temp_t7 - 0x29) < 2U) {
                        temp_f2 = fabsf((*(f32 *)((u8 *)(temp_a0_3) + 8)) - (*(f32 *)((u8 *)(temp_s1) + 0x44)));
                        temp_f1 = fabsf((*(f32 *)((u8 *)(temp_a0_3) + 0x10)) - (*(f32 *)((u8 *)(temp_s1) + 0x4C)));
                        if (temp_f1 < temp_f2) {
                            var_f3 = temp_f2 + (temp_f1 * 0.5f);
                        } else {
                            var_f3 = temp_f1 + (temp_f2 * 0.5f);
                        }
                        if (!(((gFldRainSpread * 0.5f) + (*(f32 *)((u8 *)(temp_a0_3) + 0x14))) < var_f3)) {
                            var_a2 = temp_a2 + 8;
                            var_t1 = 0;
                            if (temp_t5 > 0) {
                                var_t3 = (*(u16 *)((u8 *)(var_a3) + 0));
                                var_t2 = (*(u16 *)((u8 *)(var_a3) + 2));
                                var_t0 = (*(u16 *)((u8 *)(var_a3) + 4));
loop_21:
                                temp_v0 = gFldRainVertexCount * 0xC;
                                temp_a2_2 = var_a2 + 4;
                                temp_v1 = gFldRainVertexCount + 1;
                                gFldRainVertexCount = temp_v1;
                                temp_v0_2 = temp_v0 + *(s32 *)0x249778;
                                (*(f32 *)((u8 *)(temp_v0_2) + 0)) = (f32) (*(f32 *)((u8 *)(var_a2) + 0));
                                temp_a2_3 = temp_a2_2 + 4;
                                (*(f32 *)((u8 *)(temp_v0_2) + 4)) = (f32) (*(f32 *)((u8 *)(var_a2) + 4));
                                (*(f32 *)((u8 *)(temp_v0_2) + 8)) = (f32) (*(f32 *)((u8 *)(temp_a2_2) + 4));
                                if (temp_v1 < 0x400) {
                                    if (temp_t7 != 0x29) {
                                        var_a2 = temp_a2_3 + 0x14;
                                    } else {
                                        var_a2 = temp_a2_3 + 0x10;
                                    }
                                    var_t1 += 1;
                                    if (var_t1 >= temp_t5) {
                                        var_s0_2 = 0;
                                    } else {
                                        goto loop_21;
                                    }
                                } else {
                                    goto block_29;
                                }
                            } else {
                                var_t3 = (*(u16 *)((u8 *)(var_a3) + 0));
                                var_t2 = (*(u16 *)((u8 *)(var_a3) + 2));
                                var_t0 = (*(u16 *)((u8 *)(var_a3) + 4));
block_29:
                                var_s0_2 = 0;
                            }
loop_32:
                            temp_t7_2 = var_t0 & 0x3FFF;
                            temp_a0_4 = var_t3 & 0xFF;
                            temp_t0 = var_t0 >> 0xE;
                            if (temp_a0_4 != 8) {
                                if (temp_a0_4 >= 9) {
                                    var_v0 = (s16) var_t2 * 2;
                                    if (temp_a0_4 >= 0x40) {
                                        if (temp_a0_4 >= 0x43) {
                                            var_v0 = (s16) var_t2 * 2;
                                            if (temp_a0_4 != 0xFF) {
                                                goto block_59;
                                            }
                                            goto block_58;
                                        }
                                        var_a3 += 6;
                                        var_a2_2 = *(s32 *)0x24977C + (gFldRainTriCount * 0x14);
                                        if (temp_t0 != 0) {
                                            var_t0_2 = 0;
                                            if (temp_t0 != 0x4000) {

                                            } else {
                                                var_s2 = 1;
                                                goto block_47;
                                            }
                                        } else {
                                            var_s2 = 0;
block_47:
                                            var_t0_2 = 0;
                                        }
                                        if (temp_t7_2 != 0) {
                                            temp_a1 = *var_a3;
                                            var_a1 = (temp_a1 <= -1) ? -temp_a1 : temp_a1;
                                            var_a3 += 2;
                                            if (((gFldRainTriCount + var_a1) - 2) < 0x400) {
                                                temp_t2 = (((temp_a0_4 ^ 0x40) == 0) ? 0 : 2) * 2;
                                                temp_t5_2 = var_s2 * 2;
loop_51:
                                                var_t1_2 = var_a2_2;
                                                temp_a3 = var_a3 + 2 + temp_t2;
                                                (*(s16 *)((u8 *)(var_a2_2) + 0)) = (s16) (*var_a3 + gFldRainVertexCount);
                                                var_t3_2 = 3;
                                                gFldRainTriCount += 1;
                                                temp_a3_2 = temp_a3 + 2 + temp_t2;
                                                (*(s16 *)((u8 *)(var_a2_2) + 2)) = (s16) (*temp_a3 + gFldRainVertexCount);
                                                (*(s16 *)((u8 *)(var_a2_2) + 4)) = (s16) (*temp_a3_2 + gFldRainVertexCount);
                                                var_a3 = temp_a3_2 + 2 + temp_t2 + temp_t5_2;
                                                var_a2_2 += 0x14;
                                                if (var_a1 > 3) {
                                                    var_t0_2 += 1;
                                                    do {
                                                        var_t3_2 += 1;
                                                        (*(u16 *)((u8 *)(var_a2_2) + 0)) = (u16) (*(u16 *)((u8 *)(var_t1_2) + 2));
                                                        temp_v1_2 = (*(u16 *)((u8 *)(var_t1_2) + 4));
                                                        gFldRainTriCount += 1;
                                                        var_t1_2 = var_a2_2;
                                                        (*(u16 *)((u8 *)(var_a2_2) + 2)) = temp_v1_2;
                                                        (*(s16 *)((u8 *)(var_a2_2) + 4)) = (s16) (*var_a3 + gFldRainVertexCount);
                                                        var_a3 = var_a3 + 2 + temp_t2 + temp_t5_2;
                                                        var_a2_2 += 0x14;
                                                    } while (var_t3_2 < var_a1);
                                                } else {
                                                    var_t0_2 += 1;
                                                }
                                                if (var_t0_2 < temp_t7_2) {
                                                    temp_a1_2 = *var_a3;
                                                    var_a1 = (temp_a1_2 <= -1) ? -temp_a1_2 : temp_a1_2;
                                                    var_a3 += 2;
                                                    if (((gFldRainTriCount + var_a1) - 2) >= 0x400) {
                                                        goto block_58;
                                                    }
                                                    goto loop_51;
                                                }
                                            } else {
block_58:
                                                var_s0_2 = 1;
                                            }
                                        }
                                    } else {
                                        goto block_59;
                                    }
                                } else {
                                    var_v0 = (s16) var_t2 * 2;
                                    if ((temp_a0_4 < 6) && (temp_a0_4 >= 0)) {
                                        var_a3 += 2;
                                    } else {
block_59:
                                        var_a3 += var_v0 + 4;
                                    }
                                }
                            } else {
                                var_a3 += 4;
                            }
                            if (var_s0_2 == 0) {
                                var_t3 = (*(u16 *)((u8 *)(var_a3) + 0));
                                var_t2 = (*(u16 *)((u8 *)(var_a3) + 2));
                                var_t0 = (*(u16 *)((u8 *)(var_a3) + 4));
                                goto loop_32;
                            }
                        }
                    }
                }
            }
        }
    } else {
        temp_a0_5 = (*(void **)((u8 *)(var_s0) + 8));
        var_s0 = temp_a0_5;
        if (temp_a0_5 != 0) {
            goto loop_1;
        }
    }
}
