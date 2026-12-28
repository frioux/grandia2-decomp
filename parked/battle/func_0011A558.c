/* Parked: score 13394. m2c's draft made to compile; not worked over yet. */
#include "common.h"

extern void SePlay();
extern void func_0011BA80();
extern void PtclBtlDustSpawn();
extern void func_0012F400();
extern void func_0012F5B8();
extern void func_0012FE20();
extern void func_0012FEA8();
extern s32 D_00165640;
extern s32 btlActingUnit;
extern s32 D_00165650;
extern s32 gItems;
extern s32 gPartyMoves;
extern s32 gSpecialBattle;

void func_0011A558(void *arg0, s32 arg1) {
    u8 sp[32];
    s16 *var_s0_2;
    s16 temp_a0;
    s16 temp_v0;
    s16 temp_v1;
    s16 temp_v1_2;
    s32 temp_a0_2;
    s32 temp_a3;
    s32 temp_v1_3;
    s32 temp_v1_4;
    s32 var_s2;
    s32 var_s3;
    s32 var_s4;
    s8 var_a2;
    void *temp_a0_3;
    void *temp_s0;
    void *temp_s6;
    void *temp_v0_2;
    void *temp_v0_3;
    void *var_s0;
    void *var_v0;

    var_s2 = arg1;
    var_s0 = (*(void **)((u8 *)(arg0) + 0x30));
    temp_s6 = var_s0;
    var_s3 = var_s2 * 4;
    var_s4 = var_s2 < 4;
loop_87:
    if (var_s4 != 0) {
        var_v0 = (*(void **)((u8 *)(arg0) + 0x30));
        if (var_v0 != 0) {
            temp_v1 = (*(s16 *)((u8 *)(var_s0) + 0));
            if (temp_v1 < 0) {
                (*(void **)((u8 *)(arg0) + 0x30)) = 0;
                var_v0 = 0;
            }
            if (var_v0 != 0) {
                temp_s0 = var_s0 + 2;
                if ((f32) temp_v1 <= (*(f32 *)((u8 *)(arg0) + 0x38))) {
                    temp_a0 = (*(s16 *)((u8 *)(var_s0) + 2));
                    if (temp_a0 >= 0x400) {
                        if (temp_a0 != 0x403) {
                            if (temp_a0 < 0x404) {
                                if (temp_a0 != 0x401) {
                                    if (temp_a0 < 0x402) {
                                        if (temp_a0 == 0x400) {
                                            func_0011BA80(arg0, (*(s16 *)((u8 *)(temp_s0) + 6)), (*(s16 *)((u8 *)(temp_s0) + 4)));
                                            var_s0_2 = temp_s0 + 2;
                                        } else {
                                            var_s0_2 = temp_s0 + 2;
                                        }
                                    } else {
                                        PtclBtlDustSpawn(0x80, 0, (*(f32 *)((u8 *)(arg0) + 0x80)), (*(f32 *)((u8 *)(arg0) + 0x88)));
                                        var_s0_2 = temp_s0 + 2;
                                    }
                                } else {
                                    temp_v0 = (*(s16 *)((u8 *)(temp_s0) + -2));
                                    if ((*(s16 *)((u8 *)(temp_s0) + 4)) == 0) {
                                        (*(void **)((u8 *)(arg0) + 0x34)) = temp_s6;
                                        (*(f32 *)((u8 *)(arg0) + 0x40)) = (f32) temp_v0;
                                    } else {
                                        (*(f32 *)((u8 *)(arg0) + 0x44)) = (f32) temp_v0;
                                    }
                                    goto block_84;
                                }
                            } else if (temp_a0 != 0x405) {
                                if (temp_a0 < 0x405) {
                                    temp_v1_2 = (*(s16 *)((u8 *)(temp_s0) + 4));
                                    switch (temp_v1_2) { 
                                    case 1:         
                                        if ((btlActingUnit == 0xC) && (D_00165640 == 0x80)) {
                                            if (gSpecialBattle < 0x65) {
                                                func_0012F400(arg0, (*(s16 *)((u8 *)(temp_s0) + 6)), sp, 8);
                                            } else {
                                                goto block_42;
                                            }
                                        } else {
block_42:
                                            func_0012F400(arg0, (*(s16 *)((u8 *)(temp_s0) + 6)), sp, 8, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
                                        }
                                        temp_a3 = (*(s32 *)((u8 *)(arg0) + 0));
                                        temp_v1_3 = (*(s32 *)((u8 *)(arg0) + 0x48));
                                        if (temp_a3 < 4) {
                                            if ((u32) (temp_v1_3 - 0x85) < 2U) {
                                                temp_a0_2 = (*(s32 *)((u8 *)(arg0) + 0x160));
                                                if (temp_a0_2 > 0) {
                                                    temp_a0_3 = gItems + (*(s32 *)((u8 *)(((temp_a0_2 * 0x50) + gItems)) + 0x44));
                                                    if ((*(s8 *)((u8 *)(temp_a0_3) + 0xB)) == 0) {
                                                        if ((*(s8 *)((u8 *)(temp_a0_3) + 0xC)) == 0) {
                                                            if ((*(s8 *)((u8 *)(temp_a0_3) + 0xD)) == 0) {
                                                                if ((*(s8 *)((u8 *)(temp_a0_3) + 0xE)) == 0) {
                                                                    if ((*(s8 *)((u8 *)(temp_a0_3) + 0xF)) != 0) {
                                                                        func_0012FE20(temp_a3, (*(s16 *)((u8 *)(temp_s0) + 6)), 5, temp_a3);
                                                                        var_s0_2 = temp_s0 + 2;
                                                                    } else {
                                                                        goto block_84;
                                                                    }
                                                                } else {
                                                                    func_0012FE20(temp_a3, (*(s16 *)((u8 *)(temp_s0) + 6)), 4, temp_a3);
                                                                    var_s0_2 = temp_s0 + 2;
                                                                }
                                                            } else {
                                                                func_0012FE20(temp_a3, (*(s16 *)((u8 *)(temp_s0) + 6)), 3, temp_a3);
                                                                var_s0_2 = temp_s0 + 2;
                                                            }
                                                        } else {
                                                            func_0012FE20(temp_a3, (*(s16 *)((u8 *)(temp_s0) + 6)), 2, temp_a3);
                                                            var_s0_2 = temp_s0 + 2;
                                                        }
                                                    } else {
                                                        func_0012FE20(temp_a3, (*(s16 *)((u8 *)(temp_s0) + 6)), 1, temp_a3);
                                                        var_s0_2 = temp_s0 + 2;
                                                    }
                                                } else {
                                                    goto block_84;
                                                }
                                            } else if (temp_v1_3 != 0xA2) {
                                                var_s0_2 = temp_s0 + 2;
                                            } else {
                                                temp_v0_2 = gPartyMoves + ((*(s32 *)((u8 *)(arg0) + 0x78)) * 0x6C);
                                                if ((*(s8 *)((u8 *)(temp_v0_2) + 0x2F)) <= 0) {
                                                    var_s0_2 = temp_s0 + 2;
                                                } else {
                                                    var_a2 = (*(s8 *)((u8 *)(temp_v0_2) + 0x2E));
                                                    goto block_80;
                                                }
                                            }
                                        } else if (temp_v1_3 != 0xA5) {
                                            var_s0_2 = temp_s0 + 2;
                                        } else {
                                            temp_v1_4 = (*(s32 *)((u8 *)(arg0) + 0x74));
                                            if (temp_v1_4 < 5) {
                                                temp_v0_3 = (*(s32 *)((u8 *)(arg0) + 0x120)) + ((temp_v1_4 * 0x3C) + 0xDC);
                                                if ((*(s8 *)((u8 *)(temp_v0_3) + 0x33)) <= 0) {
                                                    var_s0_2 = temp_s0 + 2;
                                                } else {
                                                    var_a2 = (*(s8 *)((u8 *)(temp_v0_3) + 0x32));
block_80:
                                                    func_0012FE20(temp_a3, (*(s16 *)((u8 *)(temp_s0) + 6)), var_a2 + 1, temp_a3);
                                                    var_s0_2 = temp_s0 + 2;
                                                }
                                            } else {
                                                goto block_84;
                                            }
                                        }
                                        break;
                                    default:        
                                        var_s0_2 = temp_s0 + 2;
                                        break;
                                    case 0:         
                                        func_0012F5B8((*(s32 *)((u8 *)(arg0) + 0)));
                                        var_s0_2 = temp_s0 + 2;
                                        break;
                                    }
                                } else {
                                    switch (temp_a0) { 
                                    case 0x7FFF:    
                                        SePlay((*(s16 *)((u8 *)(temp_s0) + 4)), arg0 + 0x80);
                                        goto block_84;
                                    default:        
                                        var_s0_2 = temp_s0 + 2;
                                        break;
                                    case 0x406:     
                                        func_0012FE20((*(s32 *)((u8 *)(arg0) + 0)), (*(s16 *)((u8 *)(temp_s0) + 4)), (*(s16 *)((u8 *)(temp_s0) + 6)));
                                        var_s0_2 = temp_s0 + 2;
                                        break;
                                    }
                                }
                            } else {
                                func_0012FEA8((*(s32 *)((u8 *)(arg0) + 0)), sp, (f32) (*(s16 *)((u8 *)(temp_s0) + 6)) * 0.1f, (f32) (*(s16 *)((u8 *)(temp_s0) + 0xA)) * 0.1f, (f32) (*(s16 *)((u8 *)(temp_s0) + 8)) * -0.1f, (s32) (*(s16 *)((u8 *)(temp_s0) + 4)));
                                var_s0_2 = temp_s0 + 2;
                            }
                        } else {
                            if ((*(s16 *)((u8 *)(temp_s0) + 4)) != 1) {
                                (*(s32 *)((u8 *)(arg0) + 0x60)) = (s32) ((*(s32 *)((u8 *)(arg0) + 0x60)) & 0xFFFFFFFD);
                            } else {
                                (*(s32 *)((u8 *)(arg0) + 0x60)) = (s32) ((*(s32 *)((u8 *)(arg0) + 0x60)) | 2);
                            }
block_84:
                            var_s0_2 = temp_s0 + 2;
                        }
                    } else {
                        var_s0_2 = temp_s0 + 2;
                        var_s2 += 1;
                        (*(s16 **)((u8 *)((&D_00165650 + var_s3)) + 0x14)) = var_s0_2;
                        *(var_s3 + &D_00165650) = (s32) temp_a0;
                        var_s3 = var_s2 * 4;
                        var_s4 = var_s2 < 4;
                    }
                    var_s0 = var_s0_2 + ((*var_s0_2 * 2) + 2);
                    (*(void **)((u8 *)(arg0) + 0x30)) = var_s0;
                    goto loop_87;
                }
            }
        }
    }
    *(var_s3 + &D_00165650) = 0;
    return var_s2;
}
