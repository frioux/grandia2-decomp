/* score 8314 - near miss, registers or instruction order differ */
#include "common.h"

extern s32 D_0023B7F8;
extern s64 D_00245470;
extern s64 D_00245478;
extern f32 D_249830;
extern s16 gMiniGameLevel;
extern s16 gMiniGameBoostTimer;
extern u32 ScriptVarRead();
extern void ScriptVarWrite();
extern void ChrObjSetMotionNumberMiniGame();
extern void ChrObjSetMotionFrameMiniGame();
extern f32 RandSpreadMiniGame();
extern void *gMiniGamePlayer[];
extern void *gMiniGameRival[];
extern f32 D_00249818[];
extern f32 gMiniGameArm[];
extern s16 D_0024982A[];
extern void *D_00249868[];
extern void *D_0024986C[];

void MiniGamePullUpdate(void) {
    f32 sp0;
    f32 sp4;
    f32 *var_a0;
    f32 *var_a1;
    f32 *var_v1;
    f32 temp_f0;
    f32 temp_f0_10;
    f32 temp_f0_11;
    f32 temp_f0_12;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f0_5;
    f32 temp_f0_6;
    f32 temp_f0_7;
    f32 temp_f0_8;
    f32 temp_f0_9;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 temp_f1_6;
    f32 temp_f1_7;
    f32 temp_f1_8;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
    f32 temp_f2_5;
    f32 temp_f2_6;
    f32 var_f0;
    f32 var_f0_2;
    f32 var_f0_3;
    f32 var_f1;
    f32 var_f1_2;
    f32 var_f20;
    f32 var_f20_2;
    f32 var_f2;
    f32 var_f2_2;
    s32 temp_a0;
    double var_v0;
    s64 var_a1_2;
    s8 temp_v0_2;
    u8 *temp_a1;
    u8 *temp_v0;
    u8 *temp_v0_3;
    u8 *temp_v1;
    temp_a1 = gMiniGamePlayer[0];
    temp_a0 = *((s32 *) (((u8 *) temp_a1) + 0x10));
    if (temp_a0 > 0) {
        *((s32 *) (((u8 *) temp_a1) + 0x10)) = (s32) (temp_a0 - 1);
        temp_f1 = (*((f32 *) (((u8 *) temp_a1) + 0))) + (*((gMiniGameLevel * 4) + (&D_0023B7F8)));
        *((f32 *) (((u8 *) temp_a1) + 0)) = temp_f1;
        if (temp_f1 > 65535.0f) {
            *((f32 *) (((u8 *) temp_a1) + 0)) = 65535.0f;
            gMiniGameBoostTimer = 0;
            *((s32 *) (((u8 *) temp_a1) + 0x10)) = 0;
        }
    }
    var_a1 = &D_249830;
    var_a0 = (&D_249830) + 0x14;
    var_v1 = (&D_249830) + 4;
    do {
        temp_f1_2 = *((f32 *) (((u8 *) var_a0) + (-0x10)));
        temp_f0 = *((f32 *) (((u8 *) var_a0) + 0));
        if (temp_f1_2 != temp_f0) {
            temp_f2 = fabsf(temp_f1_2 - temp_f0);
            if (temp_f2 < 3.0f) {
                var_f2 = 1.0f;
            } else
                if (temp_f2 < 8.0f) {
                var_f2 = 2.0f;
            } else
                if (temp_f2 < 16.0f) {
                var_f2 = 3.0f;
            } else
                if (temp_f2 < 32.0f) {
                var_f2 = 5.0f;
            } else
                if (temp_f2 < 64.0f) {
                var_f2 = 9.0f;
            } else
                if (temp_f2 < 96.0f) {
                var_f2 = 14.0f;
            } else
                if (temp_f2 < 144.0f) {
                var_f2 = 20.0f;
            } else {
                var_f2 = 30.0f;
                if (temp_f2 < 245.0f) {
                    var_f2 = 24.0f;
                }
            }
            temp_f0_2 = *((f32 *) (((u8 *) var_a0) + (-0x10)));
            temp_f1_3 = *((f32 *) (((u8 *) var_a0) + 0));
            if (!(temp_f0_2 < temp_f1_3)) {
                temp_f0_3 = temp_f0_2 - var_f2;
                *((f32 *) (((u8 *) var_v1) + 0)) = temp_f0_3;
                temp_f1_4 = *((f32 *) (((u8 *) var_a0) + 0));
                if (temp_f0_3 < temp_f1_4) {
                    *((f32 *) (((u8 *) var_v1) + 0)) = temp_f1_4;
                }
            } else {
                temp_f0_4 = temp_f0_2 + var_f2;
                *((f32 *) (((u8 *) var_a0) + (-0x10))) = temp_f0_4;
                if (temp_f1_3 < temp_f0_4) {
                    *((f32 *) (((u8 *) var_a0) + (-0x10))) = temp_f1_3;
                }
            }
        }
        temp_f2_2 = *((f32 *) (((u8 *) var_v1) + 0));
        if (temp_f2_2 >= 255.0f) {
            var_f20 = 4.0f;
        } else
            if (!(temp_f2_2 > 250.0f)) {
            if (!(temp_f2_2 > 240.0f)) {
                if (temp_f2_2 > 220.0f) {
                    var_f20 = 1.5f;
                } else
                    if (temp_f2_2 > 200.0f) {
                    var_f20 = 1.4f;
                } else {
                    if (temp_f2_2 > 160.0f) {
                        goto block_37;
                    }
                    if (temp_f2_2 > 120.0f) {
                        var_f20 = 1.2f;
                    } else {
                        if (temp_f2_2 > 100.0f) {
                            goto block_41;
                        }
                        if (temp_f2_2 > 80.0f) {
                            var_f20 = 0.9f;
                        } else
                            if (temp_f2_2 > 60.0f) {
                            var_f20 = 0.7f;
                        } else
                            if (temp_f2_2 > 40.0f) {
                            var_f20 = 0.5f;
                        } else
                            if (temp_f2_2 > 20.0f) {
                            var_f20 = 0.3f;
                        } else {
                            var_f20 = 0.0f;
                            if (temp_f2_2 > 0.0f) {
                                var_f20 = 0.1f;
                            }
                        }
                    }
                }
            } else {
                block_37:
                var_f20 = 1.3f;
            }
        } else {
            block_41:
            var_f20 = 1.0f;
        }
        temp_f2_3 = *var_a1;
        var_f0 = 0.7f;
        if ((!(temp_f2_3 < 3000.0f)) && ((var_f0 = 0.8f, !(temp_f2_3 < 6000.0f)))) {
            if (temp_f2_3 < 10000.0f) {
                var_f0 = 0.9f;
                goto block_56;
            }
        } else {
            block_56:
            var_f20 *= var_f0;
        }
        temp_f1_5 = (*((f32 *) (((u8 *) var_v1) + (-4)))) - (((*((f32 *) (((u8 *) var_v1) + 0))) * (*((f32 *) (((u8 *) var_v1) + 4)))) * var_f20);
        *((f32 *) (((u8 *) var_v1) + (-4))) = temp_f1_5;
        if (temp_f1_5 < 0.0f) {
            *((f32 *) (((u8 *) var_v1) + (-4))) = 0.0f;
        }
        var_a1 += 0x18;
        var_a0 += 0x18;
        var_v1 += 0x18;
    }
    while (((s32) var_a1) < ((s32) ((&D_249830) + 0x30)));
    temp_v0 = gMiniGamePlayer[0];
    temp_v1 = gMiniGameRival[0];
    temp_f2_4 = (*((f32 *) (((u8 *) temp_v0) + 4))) * (*((f32 *) (((u8 *) temp_v0) + 0xC)));
    sp0 = temp_f2_4;
    temp_f0_5 = (*((f32 *) (((u8 *) temp_v1) + 4))) * (*((f32 *) (((u8 *) temp_v1) + 0xC)));
    sp4 = temp_f0_5;
    if (temp_f2_4 != temp_f0_5) {
        temp_f2_5 = fabsf(temp_f2_4 - temp_f0_5);
        if (temp_f2_5 < 40.0f) {
            var_f2_2 = 0.8f;
        } else
            if (temp_f2_5 < 80.0f) {
            var_f2_2 = 0.9f;
        } else
            if (temp_f2_5 < 120.0f) {
            var_f2_2 = 1.0f;
        } else {
            var_f2_2 = 1.6f;
            if (temp_f2_5 < 160.0f) {
                var_f2_2 = 1.2f;
            }
        }
        temp_f1_6 = D_00249818[0];
        temp_f2_6 = var_f2_2 * temp_f1_6;
        if (temp_f1_6 > 1.0f) {
            temp_f0_6 = temp_f1_6 - 0.1f;
            D_00249818[0] = temp_f0_6;
            if (temp_f0_6 < 1.0f) {
                D_00249818[0] = 1.0f;
            }
        }
        temp_f0_7 = gMiniGameArm[0];
        if (sp4 < sp0) {
            var_f0_2 = temp_f0_7 + temp_f2_6;
        } else {
            var_f0_2 = temp_f0_7 - temp_f2_6;
        }
        gMiniGameArm[0] = var_f0_2;
    }
    temp_f0_8 = gMiniGameArm[0];
    var_f1 = 300.0f;
    if ((temp_f0_8 >= 300.0f) || ((var_f1 = -300.0f, temp_f0_8 <= (-300.0f)))) {
        gMiniGameArm[0] = var_f1;
    }
    if (gMiniGameLevel == 0) {
        temp_v0_2 = ScriptVarRead(0U, 0x13CU, (u32) (&D_249830));
        if (temp_v0_2 == 2) {
            if (D_0024982A[0] > 0) {
                D_0024982A[0] = ((u16) D_0024982A[0]) - 1;
            } else {
                temp_f0_9 = gMiniGameArm[0] - 10.0f;
                gMiniGameArm[0] = temp_f0_9;
                if (temp_f0_9 < (-250.0f)) {
                    ScriptVarWrite(0U, 0x13CU, 3U);
                }
            }
            temp_f0_10 = gMiniGameArm[0];
            if (temp_f0_10 >= 250.0f) {
                gMiniGameArm[0] = 250.0f;
            } else
                if (temp_f0_10 <= (-250.0f)) {
                gMiniGameArm[0] = -250.0f;
            }
        } else {
            var_f0_3 = gMiniGameArm[0];
            if (temp_v0_2 < 6) {
                var_f0_3 = RandSpreadMiniGame(10.0f);
                var_f1_2 = -250.0f;
            } else {
                var_f1_2 = 10.0f;
            }
            gMiniGameArm[0] = var_f0_3 + var_f1_2;
        }
    }
    temp_f1_7 = *((f32 *) (((u8 *) gMiniGamePlayer[0]) + 0xC));
    if (!(temp_f1_7 < 1.0f)) {
    } else {
        temp_f0_11 = temp_f1_7 + 0.0023809525f;
        *((f32 *) (((u8 *) gMiniGamePlayer[0]) + 0xC)) = temp_f0_11;
        if (temp_f0_11 > 1.0f) {
            *((f32 *) (((u8 *) gMiniGamePlayer[0]) + 0xC)) = 1.0f;
        }
    }
    temp_f1_8 = *((f32 *) (((u8 *) gMiniGameRival[0]) + 0xC));
    if (temp_f1_8 < 1.0f) {
        temp_f0_12 = temp_f1_8 + 0.0033333334f;
        *((f32 *) (((u8 *) gMiniGameRival[0]) + 0xC)) = temp_f0_12;
        if (temp_f0_12 > 1.0f) {
            *((f32 *) (((u8 *) gMiniGameRival[0]) + 0xC)) = 1.0f;
        }
    }
    temp_v0_3 = D_00249868[0];
    if (gMiniGameArm[0] >= 0.0f) {
        ChrObjSetMotionNumberMiniGame(*((u8 **) (((u8 *) temp_v0_3) + 0x24)), 0x81);
        ChrObjSetMotionNumberMiniGame(*((u8 **) (((u8 *) D_0024986C[0]) + 0xC)), 0x82);
        var_v0 = (double) gMiniGameArm[0];
        var_a1_2 = D_00245470;
    } else {
        ChrObjSetMotionNumberMiniGame(*((u8 **) (((u8 *) temp_v0_3) + 0x24)), 0x82);
        ChrObjSetMotionNumberMiniGame(*((u8 **) (((u8 *) D_0024986C[0]) + 0xC)), 0x81);
        var_v0 = (double) gMiniGameArm[0];
        var_a1_2 = D_00245478;
    }
    var_f20_2 = (f32) (var_v0 * ((s32) var_a1_2));
    if (var_f20_2 > 30.0f) {
        var_f20_2 = 30.0f;
    }
    ChrObjSetMotionFrameMiniGame(*((u8 **) (((u8 *) D_00249868[0]) + 0x24)), var_f20_2);
    ChrObjSetMotionFrameMiniGame(*((u8 **) (((u8 *) D_0024986C[0]) + 0xC)), var_f20_2);
}
