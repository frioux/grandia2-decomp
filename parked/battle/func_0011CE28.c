/* Parked: score 13400. m2c's draft made to compile; not worked over yet. */
#include "common.h"
#include "slots.h"

extern s32 D_00161B00;
extern s32 D_00165640;
extern s32 btlActingUnit;
extern s32 D_00165E78;
extern s32 D_00165EA8;
extern s32 D_00165ED8;
extern s32 D_00165FC8;
extern s32 D_00166138;
extern s32 D_00167660;
extern char D_001656D0[];
extern char D_001660B8[];
extern s32 SePlay();
extern void * UnitPartPosition();
extern void func_0011A2C8();
extern void func_0011BD68();
extern s32 func_0011C588();
extern void func_0011C9A8();
extern void func_0011CB08();
extern void func_0011CD30();
extern void func_0011E488();
extern void func_0011F6F0();
extern void func_00137438();
extern void BtlHudDamageNumSpawn();
extern void func_001387B0();

void func_0011CE28(void *arg0, void *arg1, s32 arg2) {
    u8 sp[80];
    f32 temp_f1;
    f32 temp_f1_10;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_5;
    f32 temp_f1_9;
    f32 temp_f20;
    f32 temp_f2;
    f32 var_f1;
    f32 var_f20;
    s32 temp_a0;
    s32 temp_a0_10;
    s32 temp_a0_2;
    s32 temp_a0_3;
    s32 temp_a0_4;
    s32 temp_a0_8;
    s32 temp_a0_9;
    s32 temp_a1_2;
    s32 temp_a1_3;
    s32 temp_a2;
    s32 temp_f0;
    s32 temp_f1_4;
    s32 temp_f1_6;
    s32 temp_f1_7;
    s32 temp_f1_8;
    s32 temp_s1;
    s32 temp_s1_2;
    s32 temp_s1_3;
    s32 temp_s1_4;
    s32 temp_s1_5;
    s32 temp_v0;
    s32 temp_v0_10;
    s32 temp_v0_11;
    s32 temp_v0_12;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v0_4;
    s32 temp_v0_5;
    s32 temp_v0_6;
    s32 temp_v0_7;
    s32 temp_v0_8;
    s32 temp_v0_9;
    s32 temp_v1;
    s32 temp_v1_10;
    s32 temp_v1_11;
    s32 temp_v1_12;
    s32 temp_v1_13;
    s32 temp_v1_14;
    s32 temp_v1_15;
    s32 temp_v1_16;
    s32 temp_v1_17;
    s32 temp_v1_18;
    s32 temp_v1_19;
    s32 temp_v1_20;
    s32 temp_v1_21;
    s32 temp_v1_22;
    s32 temp_v1_2;
    s32 temp_v1_3;
    s32 temp_v1_4;
    s32 temp_v1_5;
    s32 temp_v1_6;
    s32 temp_v1_7;
    s32 temp_v1_8;
    s32 temp_v1_9;
    s32 var_a0;
    s32 var_a1_2;
    s32 var_a1_3;
    s32 var_a2;
    s32 var_s3;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v0_3;
    s32 var_v0_4;
    s32 var_v0_5;
    s32 var_v0_7;
    s32 var_v1;
    s8 *var_a0_2;
    u32 temp_a0_5;
    u32 temp_a0_6;
    u32 temp_a0_7;
    u32 temp_a1;
    u32 temp_a1_4;
    u32 temp_a3;
    u8 var_v0_6;
    void *temp_s0;
    void *var_a1;

    temp_s0 = arg1 + 0x124;
    if (D_00165640 == 0x80) {
        func_0011E488(sp, arg1,  arg0,  arg1,  arg2);
        if ((*(s32 *)((u8 *)(temp_s0) + 0x10)) <= 0) {
            if ((*(s32 *)(sp + 0x38)) & 0x80) {
                temp_a0 = (*(s32 *)(sp + 0x20)) & 0xF;
                if (temp_a0 >= 5) {
                    if (temp_a0 == 8) {
                        goto block_6;
                    }
                } else {
                    goto block_6;
                }
            }
        } else {
block_6:
            if ((*(s32 *)(sp + 0x44)) == 0xE) {
                func_0011CD30(arg0, arg1);
            } else {
                temp_a0_2 = (*(s32 *)(sp + 0x20)) & 0xF;
                if ((temp_a0_2 >= 5) && (temp_a0_2 != 8)) {
                    if (arg0 != arg1) {
                        temp_v1 = (*(s32 *)((u8 *)(arg1) + 4));
                        temp_a1 = (*(u32 *)((u8 *)(arg0) + 0));
                        if (temp_v1 != 0) {
                            if ((temp_v1 != temp_a1) && (temp_v1 != (*(s32 *)((u8 *)(arg0) + 4)))) {
                                goto block_16;
                            }
                        } else {
block_16:
                            (*(u32 *)((u8 *)(arg1) + 0x5C)) = temp_a1;
                            if (btlActingUnit == 0xC) {
                                temp_v1_2 = (*(s32 *)((u8 *)(arg1) + 0x48));
                                if (temp_v1_2 != 0x44) {
                                    if (temp_v1_2 == 0x80) {
                                        if ((*(s32 *)((u8 *)(arg1) + 0x60)) & 0x10) {
                                            var_f1 = (f32) (*(s32 *)((u8 *)(temp_s0) + 0xD8));
                                        } else {
                                            var_f1 = (f32) (*(s32 *)((u8 *)(temp_s0) + 0xD4));
                                        }
                                        temp_f20 = var_f1 * 0.01f;
                                        if (temp_f20 > 0.0f) {
                                            temp_v0 = (*(s32 *)((u8 *)(temp_s0) + 0xF0));
                                            if (temp_v0 <= 0) {
                                                var_f20 = temp_f20 * ((f32) (temp_v0 + 5) * 0.2f);
                                            } else {
                                                var_f20 = temp_f20 + ((1.0f - temp_f20) * ((f32) temp_v0 * 0.2f));
                                            }
                                            if (((f32) (*(s32 (**)())syRandSlot)((*(s32 *)(sp + 0x38)), temp_a1) * 0.000030517578f) < var_f20) {
                                                (*(s32 *)((u8 *)(arg1) + 0xDC)) = (s32) (*(s32 *)((u8 *)(arg1) + 0x48));
                                                (*(s32 *)((u8 *)(arg1) + 0xE0)) = (s32) (*(s32 *)((u8 *)(arg1) + 0x50));
                                                func_0011A2C8(arg1, 0x44);
                                            } else {
                                                goto block_30;
                                            }
                                        } else {
                                            goto block_31;
                                        }
                                    } else {
                                        goto block_30;
                                    }
                                }
                            } else {
                                goto block_30;
                            }
                        }
                    }
                } else {
block_30:
block_31:
                    if ((*(s32 *)(sp + 0x38)) != 0) {
                        temp_a1_2 = (*(s32 *)(sp + 0x38)) & 0xFF;
                        temp_v1_3 = (*(s32 *)(sp + 0x20)) & 0xF;
                        (*(s32 *)(sp + 0x38)) = temp_a1_2;
                        if (((temp_v1_3 < 5) || (temp_v1_3 == 8)) && (temp_v0_2 = temp_a1_2 + 0x10000, (*(s32 *)(sp + 0x38)) = temp_v0_2, ((*(s32 *)(sp + 0x44)) != 0xD))) {
                            if ((temp_v0_2 & 0x80) && !((*(s32 *)((u8 *)(temp_s0) + 0x9C)) & 0x80)) {
                                (*(s32 *)(sp + 0x44)) = 0;
                                (*(s32 *)(sp + 0x30)) = 0;
                                (*(s32 *)(sp + 0x2C)) = 0;
                                (*(s32 *)(sp + 0x28)) = 0;
                                (*(s32 *)(sp + 0x24)) = 0;
                            }
                        }
                        temp_v0_3 = func_0011C588(arg1, (*(s32 *)(sp + 0x38)));
                        (*(s32 *)(sp + 0x38)) = temp_v0_3;
                        if (temp_v0_3 & 8) {
                            temp_a0_3 = (*(s32 *)(sp + 0x20)) & 0xF;
                            if ((temp_a0_3 >= 5) && (temp_a0_3 != 8)) {
                                (*(s32 *)(sp + 0x18)) = 0;
                            }
                        }
                    }
                    if (!((*(s32 *)((u8 *)(temp_s0) + 0x9C)) & 0x80)) {
                        var_s3 = 0;
                        temp_a0_4 = (*(s32 *)((u8 *)(temp_s0) + 0xF0));
                        temp_s1 = (*(s32 *)((u8 *)(temp_s0) + 0xE4)) + (*(s32 *)((u8 *)(temp_s0) + 0xE8)) + (*(s32 *)((u8 *)(temp_s0) + 0xEC)) + temp_a0_4;
                        if ((*(s32 *)(sp + 0x44)) == 0x17) {
                            temp_f2 = (f32) (*(s32 (**)())syRandSlot)(temp_a0_4, 0x17U, (*(s32 *)(sp + 0x44))) * 0.000030517578f;
                            if (temp_f2 < 0.25f) {
                                (*(s32 *)(sp + 0x24)) -= 1;
                            } else if (temp_f2 < 0.5f) {
                                (*(s32 *)(sp + 0x28)) -= 1;
                            } else if (temp_f2 < 0.75f) {
                                (*(s32 *)(sp + 0x2C)) -= 1;
                            } else {
                                (*(s32 *)(sp + 0x30)) -= 1;
                            }
                        }
                        if (((*(s32 *)(sp + 0x24)) != 0) && !((*(s32 *)((u8 *)(temp_s0) + 0xE0)) & 1)) {
                            temp_v1_4 = (*(s32 *)((u8 *)(temp_s0) + 0xE4)) + (*(s32 *)(sp + 0x24));
                            (*(s32 *)((u8 *)(temp_s0) + 0xE4)) = temp_v1_4;
                            if (temp_v1_4 < -5) {
                                var_v0 = -5;
                                goto block_58;
                            }
                            var_s3 = 1;
                            if (temp_v1_4 >= 6) {
                                var_v0 = 5;
block_58:
                                (*(s32 *)((u8 *)(temp_s0) + 0xE4)) = var_v0;
                                var_s3 = 1;
                            }
                        }
                        if (((*(s32 *)(sp + 0x28)) != 0) && !((*(s32 *)((u8 *)(temp_s0) + 0xE0)) & 2)) {
                            temp_v1_5 = (*(s32 *)((u8 *)(temp_s0) + 0xE8)) + (*(s32 *)(sp + 0x28));
                            (*(s32 *)((u8 *)(temp_s0) + 0xE8)) = temp_v1_5;
                            if (temp_v1_5 < -5) {
                                var_v0_2 = -5;
                                goto block_65;
                            }
                            if (temp_v1_5 >= 6) {
                                var_v0_2 = 5;
block_65:
                                (*(s32 *)((u8 *)(temp_s0) + 0xE8)) = var_v0_2;
                            }
                            var_s3 |= 2;
                        }
                        if (((*(s32 *)(sp + 0x2C)) != 0) && !((*(s32 *)((u8 *)(temp_s0) + 0xE0)) & 4)) {
                            temp_v1_6 = (*(s32 *)((u8 *)(temp_s0) + 0xEC)) + (*(s32 *)(sp + 0x2C));
                            (*(s32 *)((u8 *)(temp_s0) + 0xEC)) = temp_v1_6;
                            if (temp_v1_6 < -5) {
                                var_v0_3 = -5;
                                goto block_73;
                            }
                            if (temp_v1_6 >= 6) {
                                var_v0_3 = 5;
block_73:
                                (*(s32 *)((u8 *)(temp_s0) + 0xEC)) = var_v0_3;
                            }
                            var_s3 |= 4;
                        }
                        if (((*(s32 *)(sp + 0x30)) != 0) && !((*(s32 *)((u8 *)(temp_s0) + 0xE0)) & 8)) {
                            temp_v1_7 = (*(s32 *)((u8 *)(temp_s0) + 0xF0)) + (*(s32 *)(sp + 0x30));
                            (*(s32 *)((u8 *)(temp_s0) + 0xF0)) = temp_v1_7;
                            if (temp_v1_7 < -5) {
                                var_v0_4 = -5;
                                goto block_81;
                            }
                            if (temp_v1_7 >= 6) {
                                var_v0_4 = 5;
block_81:
                                (*(s32 *)((u8 *)(temp_s0) + 0xF0)) = var_v0_4;
                            }
                            var_s3 |= 8;
                        }
                        if ((*(s32 *)(sp + 0x44)) == 0xD) {
                            if ((*(s32 *)((u8 *)(temp_s0) + 0xE4)) < 0) {
                                (*(s32 *)((u8 *)(temp_s0) + 0xE4)) = 0;
                                var_s3 |= 1;
                            }
                            if ((*(s32 *)((u8 *)(temp_s0) + 0xE8)) < 0) {
                                (*(s32 *)((u8 *)(temp_s0) + 0xE8)) = 0;
                                var_s3 |= 2;
                            }
                            if ((*(s32 *)((u8 *)(temp_s0) + 0xEC)) < 0) {
                                (*(s32 *)((u8 *)(temp_s0) + 0xEC)) = 0;
                                var_s3 |= 4;
                            }
                            if ((*(s32 *)((u8 *)(temp_s0) + 0xF0)) < 0) {
                                (*(s32 *)((u8 *)(temp_s0) + 0xF0)) = 0;
                                var_s3 |= 8;
                            }
                        }
                        if ((*(s32 *)(sp + 0x44)) == 0x16) {
                            (*(s32 *)((u8 *)(temp_s0) + 0xF0)) = 0;
                            var_s3 = 0xF;
                            (*(s32 *)((u8 *)(temp_s0) + 0xEC)) = 0;
                            (*(s32 *)((u8 *)(temp_s0) + 0xE8)) = 0;
                            (*(s32 *)((u8 *)(temp_s0) + 0xE4)) = 0;
                        }
                        if (var_s3 > 0) {
                            if (var_s3 & 8) {
                                (*(f32 *)((u8 *)(temp_s0) + 0x128)) = (f32) *((((*(s32 *)((u8 *)(temp_s0) + 0xF0)) + 5) * 4) + &D_00167660);
                            }
                            func_001387B0((s32 *) arg1, (void *) var_s3);
                            if (((((temp_s1 - (*(s32 *)((u8 *)(temp_s0) + 0xE4))) - (*(s32 *)((u8 *)(temp_s0) + 0xE8))) - (*(s32 *)((u8 *)(temp_s0) + 0xEC))) - (*(s32 *)((u8 *)(temp_s0) + 0xF0))) < 0) {
                                SePlay(0x1F, 0);
                            } else {
                                SePlay(0x20, 0);
                            }
                        }
                        temp_v1_8 = (*(s32 *)(sp + 0x20)) & 0xF;
                        if (temp_v1_8 < 4) {
                            switch (temp_v1_8) {    
                            case 1:                 
                                func_00137438(-1, arg1);
                                temp_v0_4 = (*(s32 *)((u8 *)(temp_s0) + 0x10)) + (*(s32 *)(sp + 0xC));
                                (*(s32 *)((u8 *)(temp_s0) + 0x10)) = temp_v0_4;
                                if (temp_v0_4 < 0) {
                                    (*(s32 *)((u8 *)(temp_s0) + 0x10)) = 0;
                                } else {
                                    temp_v1_9 = (*(s32 *)((u8 *)(temp_s0) + 0xC));
                                    if (temp_v1_9 < temp_v0_4) {
                                        (*(s32 *)((u8 *)(temp_s0) + 0x10)) = temp_v1_9;
                                    }
                                }
                                temp_a0_5 = (*(u32 *)((u8 *)(arg1) + 0));
                                if ((*(s32 *)(sp + 0xC)) >= 0x3E8) {
                                    func_0011F6F0(2, (s32) (*(u32 *)((u8 *)(arg1) + 0)), UnitPartPosition(temp_a0_5, 1), (arg2 - 0x8000) & 0xFFFF);
                                } else {
                                    func_0011F6F0(4, (s32) (*(u32 *)((u8 *)(arg1) + 0)), UnitPartPosition(temp_a0_5, 1), (arg2 - 0x8000) & 0xFFFF);
                                }
                                break;
                            case 2:                 
                                temp_v0_5 = (*(s32 *)((u8 *)(temp_s0) + 0x18)) + (*(s32 *)(sp + 0xC));
                                (*(s32 *)((u8 *)(temp_s0) + 0x18)) = temp_v0_5;
                                if (temp_v0_5 < 0) {
                                    (*(s32 *)((u8 *)(temp_s0) + 0x18)) = 0;
                                } else {
                                    temp_v1_10 = (*(s32 *)((u8 *)(temp_s0) + 0x14));
                                    if (temp_v1_10 < temp_v0_5) {
                                        (*(s32 *)((u8 *)(temp_s0) + 0x18)) = temp_v1_10;
                                    }
                                }
                                temp_a0_6 = (*(u32 *)((u8 *)(arg1) + 0));
                                if ((*(s32 *)(sp + 0xC)) >= 0x64) {
                                    func_0011F6F0(5, (s32) (*(u32 *)((u8 *)(arg1) + 0)), UnitPartPosition(temp_a0_6, 1), (arg2 - 0x8000) & 0xFFFF);
                                } else {
                                    func_0011F6F0(6, (s32) (*(u32 *)((u8 *)(arg1) + 0)), UnitPartPosition(temp_a0_6, 1), (arg2 - 0x8000) & 0xFFFF);
                                }
                                break;
                            case 3:                 
                                temp_v0_6 = (*(s32 *)((u8 *)(temp_s0) + 0x20)) + (*(s32 *)(sp + 0xC));
                                (*(s32 *)((u8 *)(temp_s0) + 0x20)) = temp_v0_6;
                                if (temp_v0_6 < 0) {
                                    (*(s32 *)((u8 *)(temp_s0) + 0x20)) = 0;
                                } else {
                                    temp_v1_11 = (*(s32 *)((u8 *)(temp_s0) + 0x1C));
                                    if (temp_v1_11 < temp_v0_6) {
                                        (*(s32 *)((u8 *)(temp_s0) + 0x20)) = temp_v1_11;
                                    }
                                }
                                temp_a0_7 = (*(u32 *)((u8 *)(arg1) + 0));
                                if ((*(s32 *)(sp + 0xC)) >= 0x64) {
                                    func_0011F6F0(7, (s32) (*(u32 *)((u8 *)(arg1) + 0)), UnitPartPosition(temp_a0_7, 1), (arg2 - 0x8000) & 0xFFFF);
                                } else {
                                    func_0011F6F0(8, (s32) (*(u32 *)((u8 *)(arg1) + 0)), UnitPartPosition(temp_a0_7, 1), (arg2 - 0x8000) & 0xFFFF);
                                }
                                break;
                            }
                            var_a1 = UnitPartPosition((*(u32 *)((u8 *)(arg1) + 0)), 1);
                            var_a0 = (*(s32 *)(sp + 0xC));
                            var_a2 = (*(s32 *)(sp + 0x20)) & 0xF;
                            goto block_218;
                        }
                        var_v1 = (*(s32 *)(sp + 0x20)) & 0xF;
                        if ((*(s32 *)(sp + 0x44)) == 0x15) {
                            temp_f1 = (*(f32 *)((u8 *)(arg1) + 0xC8)) - ((f32) (*(s32 *)(sp + 0xC)) / 10000.0f);
                            (*(f32 *)((u8 *)(arg1) + 0xC8)) = temp_f1;
                            if (temp_f1 < 0.0f) {
                                (*(f32 *)((u8 *)(arg1) + 0xC8)) = 0.0f;
                                var_v1 = (*(s32 *)(sp + 0x20)) & 0xF;
                            }
                        }
                        if ((var_v1 != 4) && (var_v1 != 7) && (var_v1 != 8)) {
                            var_v0_5 = (*(s32 *)(sp + 0x20)) | 0x4000;
                            if ((u32) ((*(s32 *)(sp + 0x44)) - 0x29) >= 0xAU) {
                                if (((*(s32 *)(sp + 0x18)) > 0) && ((*(s32 *)((u8 *)(arg1) + 0xC0)) == 2)) {
                                    var_v0_5 = (*(s32 *)(sp + 0x20)) | 0x800;
                                    if ((*(s32 *)((u8 *)(temp_s0) + 0xE0)) & 0x10) {
                                        goto block_141;
                                    }
                                    (*(s32 *)(sp + 0x20)) |= 0x100;
                                } else {
                                    (*(s32 *)(sp + 0x18)) = 0;
                                }
                            } else {
block_141:
                                (*(s32 *)(sp + 0x18)) = 0;
                                (*(s32 *)(sp + 0x20)) = var_v0_5;
                            }
                            goto block_144;
                        }
                    } else {
block_144:
                        var_a1_2 = (*(s32 *)(sp + 0xC));
                        if (*(((*(u32 *)((u8 *)(arg1) + 0)) * 4) + &D_00165FC8) >= var_a1_2) {
                            (*(s32 *)(sp + 0xC)) = 0;
                            var_a1_2 = 0;
                        }
                        if ((var_a1_2 <= 0) && (((*(s32 *)(sp + 0x20)) & 0xF) != 0xF) && ((*(s32 *)(sp + 0x10)) != 0x43)) {
                            (*(s32 *)(sp + 0x10)) = 0x45;
                        }
                        if ((*(s32 *)((u8 *)(arg1) + 0x64)) & 0x400) {
                            if ((*(s32 *)(sp + 0x10)) != 0x43) {
                                (*(s32 *)(sp + 0x10)) = 0x45;
                            }
                            (*(s32 *)(sp + 0x14)) = 0;
                        }
                        func_0011CB08(sp);
                        if (!((*(s32 *)(sp + 0x38)) & 6) || (temp_a0_8 = (*(s32 *)(sp + 0x20)) & 0xF, ((temp_a0_8 < 5) != 0)) || (temp_a0_8 == 8)) {
                            (*(s32 *)((u8 *)(temp_s0) + 0x9C)) = (s32) ((*(s32 *)((u8 *)(temp_s0) + 0x9C)) & ~2);
                            if ((*(s32 *)(sp + 0x18)) > 0) {
                                if ((s32) (*(u32 *)((u8 *)(arg1) + 0)) >= 4) {
                                    (*(s32 *)((u8 *)(arg1) + 0x74)) = 5;
                                }
                            }
                            func_0011C9A8(arg1, arg2, (*(s32 *)(sp + 0x10)), (*(s32 *)(sp + 0x1C)));
                        }
                        temp_a3 = (*(u32 *)((u8 *)(arg1) + 0));
                        if ((s32) temp_a3 < 4) {
                            temp_f1_2 = *((temp_a3 * 4) + &D_00166138);
                            if ((temp_f1_2 > 0.0f) && (((*(s32 *)(sp + 0x20)) & 0xF) == 6)) {
                                temp_f0 = (s32) ((f32) (*(s32 *)((u8 *)(temp_s0) + 0x18)) + (*(f32 (**)())ceilf_3Slot)((f32) (*(s32 *)(sp + 0xC)) * temp_f1_2));
                                (*(s32 *)((u8 *)(temp_s0) + 0x18)) = temp_f0;
                                if (temp_f0 < 0) {
                                    (*(s32 *)((u8 *)(temp_s0) + 0x18)) = 0;
                                } else {
                                    temp_v1_12 = (*(s32 *)((u8 *)(temp_s0) + 0x14));
                                    if (temp_v1_12 < temp_f0) {
                                        (*(s32 *)((u8 *)(temp_s0) + 0x18)) = temp_v1_12;
                                    }
                                }
                            }
                            temp_a2 = (*(s32 *)((u8 *)(arg1) + 0x48));
                            temp_a1_3 = *(*(s32 **)((u8 *)(arg1) + 0x120)) - 1;
                            if (temp_a2 != 0x42) {
                                if (temp_a2 != 0x43) {
                                    var_a1_3 = *(((*(u32 *)((u8 *)(arg1) + 0)) * 4) + &D_00165E78);
                                    var_v0_6 = (*(u8 *)((u8 *)(((temp_a1_3 * 0x50) + D_00161B00)) + 0x2D));
                                } else {
                                    var_a1_3 = *(((*(u32 *)((u8 *)(arg1) + 0)) * 4) + &D_00165E78);
                                    var_v0_6 = (*(u8 *)((u8 *)(((temp_a1_3 * 0x50) + D_00161B00)) + 0x2E));
                                }
                                var_v0_7 = (*(s32 *)((u8 *)(temp_s0) + 0x20)) + (var_v0_6 + var_a1_3);
                                (*(s32 *)((u8 *)(temp_s0) + 0x20)) = var_v0_7;
                                if (var_v0_7 < 0) {
                                    goto block_174;
                                }
                                goto block_178;
                            }
                            var_v0_7 = (*(s32 *)((u8 *)(temp_s0) + 0x20)) + ((*(u8 *)((u8 *)(((temp_a1_3 * 0x50) + D_00161B00)) + 0x2C)) + *(((*(u32 *)((u8 *)(arg1) + 0)) * 4) + &D_00165E78));
                            (*(s32 *)((u8 *)(temp_s0) + 0x20)) = var_v0_7;
                            if (var_v0_7 >= 0) {
block_178:
                                temp_v1_13 = (*(s32 *)((u8 *)(temp_s0) + 0x1C));
                                if (temp_v1_13 < var_v0_7) {
                                    (*(s32 *)((u8 *)(temp_s0) + 0x20)) = temp_v1_13;
                                }
                            } else {
block_174:
                                (*(s32 *)((u8 *)(temp_s0) + 0x20)) = 0;
                            }
                        }
                        var_a0_2 = (s8 *)0xC;
                        if ((btlActingUnit == 0xC) && (((*(s32 *)(sp + 0x20)) & 0xF) == 5)) {
                            temp_a1_4 = (*(u32 *)((u8 *)(arg0) + 0));
                            temp_f1_3 = *((temp_a1_4 * 4) + &D_00165EA8);
                            if (temp_f1_3 > 0.0f) {
                                temp_f1_4 = (s32) (*(s32 (**)())ceilf_3Slot)(1.7e-44f, temp_a1_4, (f32) (*(s32 *)(sp + 0xC)) * temp_f1_3);
                                temp_v1_14 = (*(s32 *)((u8 *)(temp_s0) + 0x10));
                                temp_s1_2 = (temp_v1_14 < temp_f1_4) ? temp_v1_14 : temp_f1_4;
                                temp_a0_9 = (*(s32 *)((u8 *)(arg0) + 0x134)) + temp_s1_2;
                                (*(s32 *)((u8 *)(arg0) + 0x134)) = temp_a0_9;
                                if (temp_a0_9 < 0) {
                                    (*(s32 *)((u8 *)(arg0) + 0x134)) = 0;
                                } else {
                                    temp_v1_15 = (*(s32 *)((u8 *)(arg0) + 0x130));
                                    if (temp_v1_15 < temp_a0_9) {
                                        (*(s32 *)((u8 *)(arg0) + 0x134)) = temp_v1_15;
                                    }
                                }
                                BtlHudDamageNumSpawn(temp_s1_2, UnitPartPosition((*(u32 *)((u8 *)(arg0) + 0)), 1), 1);
                                SePlay(0xA, arg1 + 0x80);
                            }
                            temp_f1_5 = *(((*(u32 *)((u8 *)(arg0) + 0)) * 4) + &D_00165ED8);
                            if (temp_f1_5 > 0.0f) {
                                temp_f1_6 = (s32) (*(s32 (**)())ceilf_3Slot)((f32) (*(s32 *)(sp + 0xC)) * temp_f1_5);
                                temp_v0_7 = (*(s32 *)((u8 *)(temp_s0) + 0x18));
                                temp_s1_3 = (temp_v0_7 < temp_f1_6) ? temp_v0_7 : temp_f1_6;
                                temp_v0_8 = temp_v0_7 - temp_s1_3;
                                (*(s32 *)((u8 *)(temp_s0) + 0x18)) = temp_v0_8;
                                if (temp_v0_8 < 0) {
                                    (*(s32 *)((u8 *)(temp_s0) + 0x18)) = 0;
                                } else {
                                    temp_v1_16 = (*(s32 *)((u8 *)(temp_s0) + 0x14));
                                    if (temp_v1_16 < temp_v0_8) {
                                        (*(s32 *)((u8 *)(temp_s0) + 0x18)) = temp_v1_16;
                                    }
                                }
                                temp_v0_9 = (*(s32 *)((u8 *)(arg0) + 0x13C)) + temp_s1_3;
                                (*(s32 *)((u8 *)(arg0) + 0x13C)) = temp_v0_9;
                                if (temp_v0_9 < 0) {
                                    (*(s32 *)((u8 *)(arg0) + 0x13C)) = 0;
                                } else {
                                    temp_v1_17 = (*(s32 *)((u8 *)(arg0) + 0x138));
                                    if (temp_v1_17 < temp_v0_9) {
                                        (*(s32 *)((u8 *)(arg0) + 0x13C)) = temp_v1_17;
                                    }
                                }
                                BtlHudDamageNumSpawn(temp_s1_3, UnitPartPosition((*(u32 *)((u8 *)(arg0) + 0)), 1), 2);
                                SePlay(0xA, arg1 + 0x80);
                            }
                            var_a0_2 = (s8 *)3;
                            if (((s32) (*(u32 *)((u8 *)(arg0) + 0)) >= 4) || (*(*(s32 **)((u8 *)(arg0) + 0x120)) != 3)) {
                                var_a0_2 = D_001660B8;
                                *(((*(u32 *)((u8 *)(arg1) + 0)) * 4) + D_001660B8) = ((*(s32 *)(sp + 0xC)) & 0xFFFF) + ((s32) (*(u32 *)((u8 *)(arg0) + 0)) << 0x10);
                            }
                        }
                        if ((*(s32 *)(sp + 0x44)) >= 0x1F) {
                            if ((*(s32 *)(sp + 0x44)) < 0x29) {
                                temp_f1_7 = (s32) (*(s32 (**)())ceilf_3Slot)((*(f32 *)&var_a0_2), (u32) (*(s32 *)(sp + 0xC)), (f32) (*(s32 *)(sp + 0xC)) * ((f32) ((*(s32 *)(sp + 0x44)) - 0x1E) * 0.1f));
                                temp_v1_18 = (*(s32 *)((u8 *)(temp_s0) + 0x10));
                                temp_s1_4 = (temp_v1_18 < temp_f1_7) ? temp_v1_18 : temp_f1_7;
                                temp_a0_10 = (*(s32 *)((u8 *)(arg0) + 0x134)) + temp_s1_4;
                                (*(s32 *)((u8 *)(arg0) + 0x134)) = temp_a0_10;
                                if (temp_a0_10 < 0) {
                                    (*(s32 *)((u8 *)(arg0) + 0x134)) = 0;
                                } else {
                                    temp_v1_19 = (*(s32 *)((u8 *)(arg0) + 0x130));
                                    if (temp_v1_19 < temp_a0_10) {
                                        (*(s32 *)((u8 *)(arg0) + 0x134)) = temp_v1_19;
                                    }
                                }
                                BtlHudDamageNumSpawn(temp_s1_4, UnitPartPosition((*(u32 *)((u8 *)(arg0) + 0)), 1), 1);
                                SePlay(0xA, arg1 + 0x80);
                                goto block_219;
                            }
                            if ((*(s32 *)(sp + 0x44)) < 0x33) {
                                temp_f1_8 = (s32) (*(s32 (**)())ceilf_3Slot)((*(f32 *)&var_a0_2), (u32) (*(s32 *)(sp + 0xC)), (f32) (*(s32 *)(sp + 0xC)) * ((f32) ((*(s32 *)(sp + 0x44)) - 0x28) * 0.1f));
                                temp_v0_10 = (*(s32 *)((u8 *)(temp_s0) + 0x18));
                                temp_s1_5 = (temp_v0_10 < temp_f1_8) ? temp_v0_10 : temp_f1_8;
                                temp_v0_11 = temp_v0_10 - temp_s1_5;
                                (*(s32 *)((u8 *)(temp_s0) + 0x18)) = temp_v0_11;
                                if (temp_v0_11 < 0) {
                                    (*(s32 *)((u8 *)(temp_s0) + 0x18)) = 0;
                                } else {
                                    temp_v1_20 = (*(s32 *)((u8 *)(temp_s0) + 0x14));
                                    if (temp_v1_20 < temp_v0_11) {
                                        (*(s32 *)((u8 *)(temp_s0) + 0x18)) = temp_v1_20;
                                    }
                                }
                                temp_v0_12 = (*(s32 *)((u8 *)(arg0) + 0x13C)) + temp_s1_5;
                                (*(s32 *)((u8 *)(arg0) + 0x13C)) = temp_v0_12;
                                if (temp_v0_12 < 0) {
                                    (*(s32 *)((u8 *)(arg0) + 0x13C)) = 0;
                                } else {
                                    temp_v1_21 = (*(s32 *)((u8 *)(arg0) + 0x138));
                                    if (temp_v1_21 < temp_v0_12) {
                                        (*(s32 *)((u8 *)(arg0) + 0x13C)) = temp_v1_21;
                                    }
                                }
                                var_a0 = temp_s1_5;
                                var_a1 = UnitPartPosition((*(u32 *)((u8 *)(arg0) + 0)), 1);
                                var_a2 = 2;
block_218:
                                BtlHudDamageNumSpawn(var_a0, var_a1, var_a2);
                                SePlay(0xA, arg1 + 0x80);
                            } else {
block_219:
                                goto block_220;
                            }
                        } else {
block_220:
                            func_0011BD68((s32 *) arg1, (*(s32 *)(sp + 0xC)), (*(s32 *)(sp + 0x14)), (*(s32 *)(sp + 0x18)));
                            if ((s32) (*(u32 *)((u8 *)(arg1) + 0)) < 4) {
                                if (*(*(s32 **)((u8 *)(arg1) + 0x120)) == 3) {
                                    temp_v1_22 = (*(s32 *)((u8 *)(arg1) + 0x48));
                                    switch (temp_v1_22) { 
                                    case 0x41:      
                                        temp_f1_9 = (*(f32 *)((u8 *)(D_001656D0) + 0)) + (((f32) (*(s32 (**)())syRandSlot)(3) * 0.000030517578f * 3.0f) + 2.0f);
                                        (*(f32 *)((u8 *)(D_001656D0) + 0)) = temp_f1_9;
                                        if (temp_f1_9 >= 100.0f) {
                                            (*(f32 *)((u8 *)(D_001656D0) + 4)) = 0.33f;
                                        }
                                        break;
                                    case 0x42:      
                                        temp_f1_10 = (*(f32 *)((u8 *)(D_001656D0) + 0)) + (((f32) (*(s32 (**)())syRandSlot)(3) * 0.000030517578f * 4.0f) + 3.0f);
                                        (*(f32 *)((u8 *)(D_001656D0) + 0)) = temp_f1_10;
                                        if (temp_f1_10 >= 100.0f) {
                                            (*(f32 *)((u8 *)(D_001656D0) + 4)) = 0.5f;
                                        }
                                        break;
                                    case 0x43:      
                                        (*(f32 *)((u8 *)(D_001656D0) + 0)) = (f32) ((*(f32 *)((u8 *)(D_001656D0) + 0)) + (((f32) (*(s32 (**)())syRandSlot)(3) * 0.000030517578f * 4.0f) + 3.0f));
                                        break;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}
