/* score 11985 - compiling draft, structure and types not yet matched */
#include "common.h"
#include "slots.h"

extern u32 FieldHeapAlloc();
extern void FieldHeapFree();
extern void func_001F5AF0();
extern s32 func_00206A58();
extern s32 func_00206AE0();
extern s32 func_00206B60();
extern s32 func_00206C08();
extern s8 *func_00206C70();
extern s32 FieldGdFsRead();
extern s32 FieldGdFsOpen();
extern s32 D_002396D0;
extern s32 D_002396D4;
extern s8 D_002396D8;
extern u8 D_002396DC;
extern u8 D_002396E0;
extern u8 D_002396E4;
extern u8 D_002396E8;
extern u8 D_002396EC;
extern s8 D_002396F0;
extern s8 D_002396F1;
extern s8 gDebugEnabled;
extern s8 D_00239800;
extern s8 gPerfShow;
extern s32 D_0023A348;
extern s32 D_00244B60;
extern s32 D_00244B68;
extern s32 D_2473F0;

void func_00206CA8(void) {
    s32 saved_reg_s7;
    u8 sp[16];
    s32 sp4;
    u8 sp8;
    s8 *spC;
    s32 temp_a1;
    s32 temp_s0;
    s32 temp_s1;
    s32 temp_s1_2;
    s32 temp_s1_3;
    s32 temp_s1_4;
    s32 temp_s1_5;
    s32 temp_s1_6;
    s32 temp_v0;
    s32 var_a0_2;
    s32 var_a0_3;
    s32 var_s7;
    s32 var_v0;
    s8 temp_v0_2;
    s8 temp_v0_3;
    s8 var_a0;
    u32 temp_s6;
    u8 *var_s1;
    u32 var_s5;
    u8 *var_a1;
    u8 var_v1;
    u8 *var_s1_2;

    var_s7 = saved_reg_s7;
    var_s5 = 0;
    temp_a1 = D_0023A348;
loop_1:
    temp_v0 = FieldGdFsOpen(STR_00244B08, temp_a1);
    if (temp_v0 != 0) {
        (*(s32 (**)())gdFsGetFileSizeSlot)(temp_v0, sp);
        (*(s32 (**)())gdFsGetFileSctSizeSlot)(temp_v0, &sp4);
        if (var_s5 == 0) {
            var_s5 = FieldHeapAlloc(sp4 << 0xB, sp4);
        }
        temp_s0 = FieldGdFsRead(temp_v0, sp4, var_s5);
        (*(s32 (**)())gdFsCloseSlot)(temp_v0);
        if (temp_s0 == 0) {
            temp_s6 = var_s5 + (*(s32 *)(sp + 0x0));
            var_s1 = var_s5;
            if (var_s5 < temp_s6) {
                var_a0 = *var_s1;
loop_7:
                var_v1 = (*(u8 *)((u8 *)(var_s1) + 0));
                switch (var_a0) {                   
                case 0x20:
                case 0x9:
                    var_s1 += 1;
                    break;
                case 0xD:
                    var_s1 = (((*(s8 *)((u8 *)(var_s1) + 1)) ^ 0xA) == 0) ? (var_s1 + 2) : var_s1;
                    break;
                case 0x5B:
                    if ((*(s32 (**)())strncmpSlot)(var_s1, STR_00244B18, 0xE) == 0) {
                        var_s1 += 0xF;
                    } else {
                        do {
                            temp_v0_2 = *var_s1;
                            var_s1 += 1;
                        } while (temp_v0_2 != 0xA);
                    }
                    break;
                case 0x23:
loop_24:
                    var_s1 += 1;
                    if ((s8) var_v1 != 0xA) {
                        var_v1 = *var_s1;
                        goto loop_24;
                    }
                    break;
                default:
                    if ((*(s32 (**)())strncmpSlot)(var_s1, STR_00244B28, 6) == 0) {
                        var_s1_2 = var_s1 + 6;
                        if ((*(s32 (**)())isdigitSlot)((*(s8 *)((u8 *)(var_s1) + 6)), STR_00244B30) != 0) {
                            var_s1_2 += 1;
                            var_s7 = (*(s8 *)((u8 *)(var_s1) + 6)) - 0x30;
                        }
                        var_a0_2 = func_00206AE0(func_00206A58(var_s1_2), &sp8);
                        *(var_s7 + &D_2473F0) = sp8;
                        goto block_84;
                    }
                    if ((*(s32 (**)())strncmpSlot)(var_s1, STR_00244B30, 9) == 0) {
                        D_002396D0 = 0;
                        var_v0 = func_00206B60(func_00206A58(var_s1 + 9, STR_00244B40), &D_002396D0);
                        goto block_83;
                    }
                    if ((*(s32 (**)())strncmpSlot)(var_s1, STR_00244B40, 0xB) == 0) {
                        D_002396D4 = 0;
                        var_v0 = func_00206B60(func_00206A58(var_s1 + 0xB, STR_00244B50), &D_002396D4);
                        goto block_83;
                    }
                    if ((*(s32 (**)())strncmpSlot)(var_s1, STR_00244B50, 0xF) == 0) {
                        temp_s1 = func_00206C08(func_00206A58(var_s1 + 0xF, STR_00244B70), &spC);
                        if ((*(s32 (**)())strncmpSlot)((u32) spC, &D_00244B60, 2) == 0) {
                            D_002396D8 = 1;
                        }
                        var_a0_2 = temp_s1;
                        if ((*(s32 (**)())strncmpSlot)((u32) spC, &D_00244B68, 3) == 0) {
                            D_002396D8 = 0;
                        }
                        goto block_84;
                    }
                    if ((*(s32 (**)())strncmpSlot)(var_s1, STR_00244B70, 0xA) == 0) {
                        temp_s1_2 = func_00206C08(func_00206A58(var_s1 + 0xA, STR_00244B80), &spC);
                        if ((*(s32 (**)())strncmpSlot)((u32) spC, &D_00244B60, 2) == 0) {
                            D_00239800 = 1;
                        }
                        var_a0_2 = temp_s1_2;
                        if ((*(s32 (**)())strncmpSlot)((u32) spC, &D_00244B68, 3) == 0) {
                            D_00239800 = 0;
                        }
                        goto block_84;
                    }
                    if ((*(s32 (**)())strncmpSlot)(var_s1, STR_00244B80, 5) == 0) {
                        temp_s1_3 = func_00206C08(func_00206A58(var_s1 + 5, STR_00244B88), &spC);
                        if ((*(s32 (**)())strncmpSlot)((u32) spC, &D_00244B60, 2) == 0) {
                            gDebugEnabled = 1;
                        }
                        var_a0_2 = temp_s1_3;
                        if ((*(s32 (**)())strncmpSlot)((u32) spC, &D_00244B68, 3) == 0) {
                            gDebugEnabled = 0;
                        }
                        goto block_84;
                    }
                    if ((*(s32 (**)())strncmpSlot)(var_s1, STR_00244B88, 9) == 0) {
                        temp_s1_4 = func_00206C08(func_00206A58(var_s1 + 9, STR_00244B98), &spC);
                        if ((*(s32 (**)())strncmpSlot)((u32) spC, &D_00244B60, 2) == 0) {
                            gPerfShow = 1;
                        }
                        var_a0_2 = temp_s1_4;
                        if ((*(s32 (**)())strncmpSlot)((u32) spC, &D_00244B68, 3) == 0) {
                            gPerfShow = 0;
                        }
                        goto block_84;
                    }
                    if ((*(s32 (**)())strncmpSlot)(var_s1, STR_00244B98, 7) == 0) {
                        temp_s1_5 = func_00206C08(func_00206A58(var_s1 + 7, STR_00244BA0), &spC);
                        func_001F5AF0(1);
                        if ((*(s32 (**)())strncmpSlot)((u32) spC, &D_00244B60, 2) == 0) {
                            D_002396F1 = 1;
                        }
                        var_a0_2 = temp_s1_5;
                        if ((*(s32 (**)())strncmpSlot)((u32) spC, &D_00244B68, 3) == 0) {
                            D_002396F1 = 0;
                        }
                        goto block_84;
                    }
                    if ((*(s32 (**)())strncmpSlot)(var_s1, STR_00244BA0, 4) == 0) {
                        temp_s1_6 = func_00206C08(func_00206A58(var_s1 + 4, STR_00244BA8), &spC);
                        if ((*(s32 (**)())strncmpSlot)((u32) spC, &D_00244B60, 2) == 0) {
                            D_002396F0 = 1;
                        }
                        var_a0_2 = temp_s1_6;
                        if ((*(s32 (**)())strncmpSlot)((u32) spC, &D_00244B68, 3) == 0) {
                            D_002396F0 = 0;
                        }
                        goto block_84;
                    }
                    if ((*(s32 (**)())strncmpSlot)(var_s1, STR_00244BA8, 9) != 0) {
                        if ((*(s32 (**)())strncmpSlot)(var_s1, STR_00244BB8, 3) != 0) {
                            if ((*(s32 (**)())strncmpSlot)(var_s1, STR_00244BC0, 4) != 0) {
                                if ((*(s32 (**)())strncmpSlot)(var_s1, STR_00244BC8, 2) != 0) {
                                    if ((*(s32 (**)())strncmpSlot)(var_s1, STR_00244BD0, 2) == 0) {
                                        var_a0_3 = func_00206A58(var_s1 + 2);
                                        var_a1 = &D_002396EC;
                                        goto block_82;
                                    }
                                    do {
                                        temp_v0_3 = *var_s1;
                                        var_s1 += 1;
                                    } while (temp_v0_3 != 0xA);
                                } else {
                                    var_a0_3 = func_00206A58(var_s1 + 2);
                                    var_a1 = &D_002396E8;
                                    goto block_82;
                                }
                            } else {
                                var_a0_3 = func_00206A58(var_s1 + 4);
                                var_a1 = &D_002396E4;
                                goto block_82;
                            }
                        } else {
                            var_a0_3 = func_00206A58(var_s1 + 3);
                            var_a1 = &D_002396E0;
                            goto block_82;
                        }
                    } else {
                        var_a0_3 = func_00206A58(var_s1 + 9);
                        var_a1 = &D_002396DC;
block_82:
                        var_v0 = func_00206AE0(var_a0_3, var_a1);
block_83:
                        var_a0_2 = var_v0;
block_84:
                        var_s1 = func_00206C70(var_a0_2);
                    }
                    break;
                }
                if (var_s1 < temp_s6) {
                    var_a0 = *var_s1;
                    goto loop_7;
                }
            }
            FieldHeapFree(var_s5);
        } else {
            goto loop_1;
        }
    }
}
