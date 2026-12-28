/* Parked: score 6570. m2c's draft made to compile; not worked over yet. */
#include "common.h"
#include "slots.h"

extern s32 D_00164AC8;
extern s32 D_00165640;
extern s32 btlActingUnit;
extern f32 btlAverageSpeed;
extern s32 D_00165C50;
extern s32 D_00165FF8;
extern s32 D_001660E8;
extern s32 D_001675C0;
extern s32 D_00167660;
extern char D_00164AF8[];
extern s32 D_001656D8;
extern s32 SePlay(s32, void *);
extern void UnitHitReaction(void *, s32, s32, f32);
extern void * UnitPartPosition(u32, s32);
extern s32 func_0011A558(void *, s32);
extern s32 func_0011C588(void *, s32);
extern void func_0011E278(void *, s32, s32);
extern void func_0012EB70(void *);
extern void func_0012EDF0(void *);
extern void BtlHudDamageNumSpawn(s32, void *, s32);
extern void func_001387B0(s32 *, void *);

void func_0011AA18(void *arg0) {
    f32 saved_reg_f21;
    s32 (*temp_v0_7)(void *);
    s32 (*temp_v0_8)(void *);
    s32 (*temp_v1_10)(void *);
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f1;
    f32 temp_f20;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f6;
    f32 var_f0;
    f32 var_f0_2;
    f32 var_f0_3;
    f32 var_f0_4;
    f32 var_f1;
    f32 var_f21;
    f32 var_f2;
    f32 var_f3;
    s32 *temp_v1;
    s32 temp_a1;
    s32 temp_a1_2;
    s32 temp_a1_3;
    s32 temp_s0;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v0_4;
    s32 temp_v0_5;
    s32 temp_v0_6;
    s32 temp_v1_2;
    s32 temp_v1_3;
    s32 temp_v1_4;
    s32 temp_v1_5;
    s32 temp_v1_6;
    s32 temp_v1_7;
    s32 temp_v1_8;
    s32 temp_v1_9;
    s32 var_a0;
    s32 var_a1;
    s32 var_a1_2;
    s32 var_a1_3;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v0_3;
    s32 var_v0_4;
    s32 var_v0_5;
    u32 temp_a0;
    void *var_s0;

    var_f21 = saved_reg_f21;
    var_a0 = D_00165640;
    if (var_a0 == 0x80) {
        if (btlActingUnit == 0xC) {
            temp_v1 = ((*(u32 *)((u8 *)(arg0) + 0)) * 4) + &D_00165C50;
            temp_v0 = *temp_v1;
            if (temp_v0 > 0) {
                *temp_v1 = temp_v0 - 1;
                goto block_22;
            }
            temp_v0_2 = (*(s32 *)((u8 *)(arg0) + 0xD8));
            if (temp_v0_2 > 0) {
                (*(s32 *)((u8 *)(arg0) + 0xD8)) = (s32) (temp_v0_2 - 1);
                goto block_22;
            }
            temp_f6 = (*(f32 *)((u8 *)(arg0) + 0xD0));
            if (temp_f6 > 0.0f) {
                temp_f0 = temp_f6 - (((f32) (*(s32 *)((u8 *)(arg0) + 0x158)) / btlAverageSpeed) / (((f32) D_00164AC8 * 60.0f) + 240.0f));
                (*(f32 *)((u8 *)(arg0) + 0xD0)) = temp_f0;
                if (temp_f0 < 0.0f) {
                    (*(f32 *)((u8 *)(arg0) + 0xD0)) = 0.0f;
                }
                goto block_22;
            }
            if ((*(s32 *)((u8 *)(arg0) + 0xC0)) == 2) {
                (*(f32 *)((u8 *)(arg0) + 0xC8)) = (f32) ((*(f32 *)((u8 *)(arg0) + 0xC8)) - (*(f32 *)((u8 *)(arg0) + 0xCC)));
            } else {
                var_f3 = 1.0f;
                var_a0 = 3;
                if ((D_001656D8 > 0) && (*(s32 *)(*(s32 **)((u8 *)(arg0) + 0x120)) == 3)) {
                    var_f3 = 2.0f;
                }
                temp_v1_2 = (*(s32 *)((u8 *)(arg0) + 0x1C0));
                if (temp_v1_2 & 0x10) {
                    var_f0 = 0.5f;
                    goto block_18;
                }
                if (temp_v1_2 & 9) {
                    var_f0 = 0.75f;
block_18:
                    var_f3 *= var_f0;
                }
                (*(f32 *)((u8 *)(arg0) + 0xC8)) = (f32) ((*(f32 *)((u8 *)(arg0) + 0xC8)) - ((*(f32 *)((u8 *)(arg0) + 0xCC)) * *(s32 *)((((*(s32 *)((u8 *)(arg0) + 0x210)) + 5) * 4) + &D_001675C0) * var_f3));
            }
            var_s0 = arg0 + 0x124;
            if ((*(f32 *)((u8 *)(arg0) + 0xC8)) <= 0.0f) {
                (*(f32 *)((u8 *)(arg0) + 0xC8)) = 0.0f;
                (*(f32 *)((u8 *)(arg0) + 0xD4)) = 1.0f;
block_22:
                var_s0 = arg0 + 0x124;
            }
            temp_v1_3 = (*(s32 *)((u8 *)(var_s0) + 0x9C));
            var_v0 = temp_v1_3 & 8;
            if ((temp_v1_3 & 0x11) && (((*(s32 *)((u8 *)(arg0) + 0x48)) >= 0x80) || (var_v0 = temp_v1_3 & 8, ((temp_v1_3 & 6) != 0)))) {
                temp_v0_3 = (*(s32 *)((u8 *)(var_s0) + 0xFC)) - 1;
                (*(s32 *)((u8 *)(var_s0) + 0xFC)) = temp_v0_3;
                if (temp_v0_3 <= 0) {
                    (*(s32 *)((u8 *)(var_s0) + 0xFC)) = (s32) (*(s32 *)((u8 *)(var_s0) + 0x114));
                    if (temp_v1_3 & 0x10) {
                        temp_f20 = (f32) (*(s32 (**)(s32))syRandSlot)(var_a0) * 0.000030517578f;
                        if (!((*(s32 *)((u8 *)(var_s0) + 0x9C)) & 6)) {
                            UnitHitReaction(arg0, (*(s32 *)((u8 *)(arg0) + 0xA8)), 0, 0.0f);
                        }
                        if (temp_f20 < 0.2f) {
                            var_a1 = 1;
                            if (!(temp_f20 < 0.05f)) {
                                var_a1 = 2;
                                if (!(temp_f20 < 0.1f)) {
                                    var_a1 = 8;
                                    if (temp_f20 < 0.15f) {
                                        var_a1 = 4;
                                    }
                                }
                            }
                            temp_a1 = var_a1 & ~(*(s32 *)((u8 *)(var_s0) + 0xE0));
                            switch (temp_a1) {      
                            case 1:                 
                                temp_v1_4 = (*(s32 *)((u8 *)(var_s0) + 0xE4)) - 1;
                                (*(s32 *)((u8 *)(var_s0) + 0xE4)) = temp_v1_4;
                                if (temp_v1_4 < -5) {
                                    var_v0_2 = -5;
                                    goto block_49;
                                }
                                var_v0_2 = 5;
                                if (temp_v1_4 >= 6) {
block_49:
                                    (*(s32 *)((u8 *)(var_s0) + 0xE4)) = var_v0_2;
                                }
                                func_001387B0((s32 *) arg0, (void *) temp_a1);
                                break;
                            case 8:                 
                                temp_v1_5 = (*(s32 *)((u8 *)(var_s0) + 0xF0)) - 1;
                                (*(s32 *)((u8 *)(var_s0) + 0xF0)) = temp_v1_5;
                                if (temp_v1_5 < -5) {
                                    var_v0_3 = -5;
                                    goto block_65;
                                }
                                if (temp_v1_5 >= 6) {
                                    var_v0_3 = 5;
block_65:
                                    (*(s32 *)((u8 *)(var_s0) + 0xF0)) = var_v0_3;
                                }
                                (*(f32 *)((u8 *)(var_s0) + 0x128)) = (f32) *((((*(s32 *)((u8 *)(var_s0) + 0xF0)) + 5) * 4) + &D_00167660);
                                func_001387B0((s32 *) arg0, (void *) temp_a1);
                                break;
                            case 2:                 
                                temp_v1_6 = (*(s32 *)((u8 *)(var_s0) + 0xE8)) - 1;
                                (*(s32 *)((u8 *)(var_s0) + 0xE8)) = temp_v1_6;
                                if (temp_v1_6 < -5) {
                                    var_v0_4 = -5;
                                    goto block_54;
                                }
                                var_v0_4 = 5;
                                if (temp_v1_6 >= 6) {
block_54:
                                    (*(s32 *)((u8 *)(var_s0) + 0xE8)) = var_v0_4;
                                }
                                func_001387B0((s32 *) arg0, (void *) temp_a1);
                                break;
                            case 4:                 
                                temp_v1_7 = (*(s32 *)((u8 *)(var_s0) + 0xEC)) - 1;
                                (*(s32 *)((u8 *)(var_s0) + 0xEC)) = temp_v1_7;
                                if (temp_v1_7 < -5) {
                                    var_v0_5 = -5;
                                    goto block_59;
                                }
                                var_v0_5 = 5;
                                if (temp_v1_7 >= 6) {
block_59:
                                    (*(s32 *)((u8 *)(var_s0) + 0xEC)) = var_v0_5;
                                }
                                func_001387B0((s32 *) arg0, (void *) temp_a1);
                                break;
                            default:                
                                var_f0_2 = (f32) (*(s32 *)((u8 *)(var_s0) + 0xC));
                                var_f1 = 0.05f;
                                goto block_82;
                            }
                        } else {
                            var_a1_2 = 0;
                            if (temp_f20 < 0.25f) {
                                var_a1_2 = 2;
                            } else if (temp_f20 < 0.3f) {
                                var_a1_2 = 4;
                            } else if (temp_f20 < 0.35f) {
                                var_a1_2 = 8;
                            } else if (temp_f20 < 0.4f) {
                                var_a1_2 = 0x20;
                            } else if (temp_f20 < 0.45f) {
                                var_a1_2 = 0x40;
                            }
                            temp_a1_2 = var_a1_2 & ~(*(s32 *)((u8 *)(var_s0) + 0x98));
                            if (temp_a1_2 == 0) {
                                var_f0_2 = (f32) (*(s32 *)((u8 *)(var_s0) + 0xC));
                                var_f1 = 0.05f;
                                goto block_82;
                            }
                            func_0011C588(arg0, temp_a1_2);
                        }
                    } else {
                        var_f0_2 = (f32) (*(s32 *)((u8 *)(var_s0) + 0xC));
                        var_f1 = 0.01f;
block_82:
                        func_0011E278(arg0, (s32) (var_f0_2 * var_f1), 1);
                    }
                }
                var_v0 = (*(s32 *)((u8 *)(var_s0) + 0x9C)) & 8;
            }
            if (var_v0 != 0) {
                temp_v0_4 = (*(s32 *)((u8 *)(var_s0) + 0xF8)) - 1;
                (*(s32 *)((u8 *)(var_s0) + 0xF8)) = temp_v0_4;
                if (temp_v0_4 <= 0) {
                    (*(s32 *)((u8 *)(var_s0) + 0x9C)) = (s32) ((*(s32 *)((u8 *)(var_s0) + 0x9C)) & ~8);
                }
            }
            if (*(s32 *)(((*(u32 *)((u8 *)(arg0) + 0)) * 4) + &D_00165FF8) > 0.0f) {
                temp_v0_5 = (*(s32 *)((u8 *)(var_s0) + 0x108)) - 1;
                (*(s32 *)((u8 *)(var_s0) + 0x108)) = temp_v0_5;
                if (temp_v0_5 <= 0) {
                    (*(s32 *)((u8 *)(var_s0) + 0x108)) = (s32) (*(s32 *)((u8 *)(var_s0) + 0x11C));
                    func_0011E278(arg0, (s32) ((f32) -(*(s32 *)((u8 *)(var_s0) + 0xC)) * *(s32 *)(((*(u32 *)((u8 *)(arg0) + 0)) * 4) + &D_00165FF8)), 1);
                }
            }
            if (*(s32 *)(((*(u32 *)((u8 *)(arg0) + 0)) * 4) + &D_001660E8) > 0.0f) {
                temp_v0_6 = (*(s32 *)((u8 *)(var_s0) + 0x10C)) - 1;
                (*(s32 *)((u8 *)(var_s0) + 0x10C)) = temp_v0_6;
                if (temp_v0_6 <= 0) {
                    temp_a1_3 = (*(s32 *)((u8 *)(var_s0) + 0x14));
                    (*(s32 *)((u8 *)(var_s0) + 0x10C)) = (s32) (*(s32 *)((u8 *)(var_s0) + 0x118));
                    temp_v1_8 = (*(s32 *)((u8 *)(var_s0) + 0x18)) + (s32) ((f32) temp_a1_3 * *(s32 *)(((*(u32 *)((u8 *)(arg0) + 0)) * 4) + &D_001660E8));
                    (*(s32 *)((u8 *)(var_s0) + 0x18)) = temp_v1_8;
                    if (temp_v1_8 < 0) {
                        (*(s32 *)((u8 *)(var_s0) + 0x18)) = 0;
                    } else if (temp_a1_3 < temp_v1_8) {
                        (*(s32 *)((u8 *)(var_s0) + 0x18)) = temp_a1_3;
                    }
                    temp_a0 = (*(u32 *)((u8 *)(arg0) + 0));
                    temp_s0 = (s32) ((f32) temp_a1_3 * *(s32 *)((temp_a0 * 4) + &D_001660E8));
                    BtlHudDamageNumSpawn(temp_s0, UnitPartPosition(temp_a0, 1), 2);
                    SePlay(0xA, arg0 + 0x80);
                }
            }
        }
    }
    temp_v1_9 = (*(s32 *)((u8 *)(arg0) + 0xC0));
    switch (temp_v1_9) {                            
    case 1:                                         
        temp_f2 = (*(f32 *)((u8 *)(arg0) + 0xC4));
        if (temp_f2 < 0.0f) {
            temp_f0_2 = temp_f2 + 4.0f;
            (*(f32 *)((u8 *)(arg0) + 0xC4)) = temp_f0_2;
            if (temp_f0_2 >= 0.0f) {
                (*(s32 *)((u8 *)(arg0) + 0xC0)) = 0;
            }
        } else {
            temp_f2_2 = temp_f2 + 4.0f;
            (*(f32 *)((u8 *)(arg0) + 0xC4)) = temp_f2_2;
            if (temp_f2_2 >= 364.0f) {
                var_f0_3 = temp_f2_2 - 428.0f;
block_121:
                (*(f32 *)((u8 *)(arg0) + 0xC4)) = var_f0_3;
            }
        }
        break;
    case 2:                                         
        var_f2 = 300.0f - ((*(f32 *)((u8 *)(arg0) + 0xC8)) * 100.0f);
        var_f0_4 = (*(f32 *)((u8 *)(arg0) + 0xD0)) * 200.0f;
block_114:
        var_f21 = var_f2 - var_f0_4;
    default:                                        
        temp_f1 = (*(f32 *)((u8 *)(arg0) + 0xC4));
        temp_f2_3 = var_f21 - temp_f1;
        if (temp_f2_3 > 4.0f) {
            var_f0_3 = temp_f1 + 4.0f;
            goto block_121;
        }
        if (!(temp_f2_3 < -4.0f)) {
            (*(f32 *)((u8 *)(arg0) + 0xC4)) = var_f21;
        } else {
            var_f0_3 = temp_f1 - 4.0f;
            goto block_121;
        }
        break;
    case 0:                                         
        var_f2 = 200.0f;
        var_f0_4 = ((*(f32 *)((u8 *)(arg0) + 0xC8)) + (*(f32 *)((u8 *)(arg0) + 0xD0))) * 200.0f;
        goto block_114;
    }
    if ((btlActingUnit == 0xC) || ((*(s32 *)((u8 *)(arg0) + 0x60)) & 8)) {
        temp_v0_7 = (*(s32 (**)(void *))((u8 *)(arg0) + 0xF0));
        if (temp_v0_7 != 0) {
            temp_v0_7(arg0);
        }
        var_a1_3 = 0;
        temp_f0_3 = (*(f32 *)((u8 *)(arg0) + 0x38)) + (*(f32 *)((u8 *)(arg0) + 0x3C));
        (*(f32 *)((u8 *)(arg0) + 0x38)) = temp_f0_3;
        if ((*(f32 *)((u8 *)(arg0) + 0x44)) < temp_f0_3) {
            var_a1_3 = func_0011A558(arg0, 0);
            (*(f32 *)((u8 *)(arg0) + 0x38)) = (f32) (*(f32 *)((u8 *)(arg0) + 0x40));
            (*(s32 *)((u8 *)(arg0) + 0x30)) = (s32) (*(s32 *)((u8 *)(arg0) + 0x34));
        }
        func_0011A558(arg0, var_a1_3);
        (*(void (**)(void *))((u8 *)(arg0) + 0xE8))(arg0);
        (*(s32 *)((u8 *)(arg0) + 0x4C)) = (s32) ((*(s32 *)((u8 *)(arg0) + 0x4C)) + 1);
        if ((*(s32 *)((u8 *)(arg0) + 8)) & 2) {
            func_0012EDF0(arg0);
        }
        temp_v0_8 = (*(s32 (**)(void *))((u8 *)(arg0) + 0xF4));
        if (temp_v0_8 != 0) {
            temp_v0_8(arg0);
        }
    }
    temp_v1_10 = *(s32 *)(((*(u32 *)((u8 *)(arg0) + 0)) * 4) + D_00164AF8);
    if (temp_v1_10 != 0) {
        temp_v1_10(arg0);
    }
    func_0012EB70(arg0);
}
