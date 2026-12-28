/* Parked: m2c draft made to compile. */
#include "common.h"

extern s32 KeyListFind(void *, s32, s32);
extern s32 UnitHitReaction(void *, s32, s32, s32);
extern s32 __divdf3(s32, s64);
extern s32 __extendsfdf2(f32);
extern s32 __fixdfsi(s32);
extern s32 __muldf3(s32, s64);
extern s32 func_0010C1B0(void *, s32, s32);
extern s32 func_0010C748(void *);
extern s32 func_0010C988(void *, s32, s32);
extern s32 func_0011A2C8(void *, s32);
extern s32 func_0011CE28(void *, void *, s32);
extern s32 func_0012A490(void *);
extern s32 func_0012E220(void *, s32, f32);
extern s32 func_00158A78(void *, s32);
extern s32 D_00161B18;
extern s64 D_0016BFA0;
extern s64 D_0016BFA8;
extern s32 gSpecialBattle;

void func_00158D30(void *arg0, s32 arg1) {
    u8 sp[16];
    f32 temp_f0;
    f32 var_f1;
    f32 var_f1_2;
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_a1;
    s32 temp_a2;
    s32 temp_a2_2;
    s32 temp_v0_2;
    s32 temp_v1;
    s32 var_a1;
    u8 *temp_s1;
    u8 *temp_s2;
    u8 *temp_s3;
    u8 *temp_v0;
    u8 *temp_v1_2;

    var_a1 = arg1;
    temp_a2 = (*(s32 *)((u8 *)(arg0) + 0x50));
    temp_s3 = (*(void **)((u8 *)(arg0) + 0x120));
    temp_s1 = ((*(s32 *)((u8 *)(arg0) + 0x58)) * 0x254) + &D_00161B18;
    switch (temp_a2) {                              
    case 0:                                         
        temp_a2_2 = (*(s32 *)((u8 *)(arg0) + 0x54));
        switch (temp_a2_2) {                        
        case 0:                                     
            if (func_00158A78(arg0, temp_a2_2) != 0) {
                temp_v0 = (*(void **)((u8 *)(temp_s3) + 0x2C));
                temp_v1 = (*(s32 *)((u8 *)(temp_s3) + 0x54));
                (*(void **)((u8 *)(arg0) + 0x28)) = temp_v0;
                temp_a0 = (*(s32 *)((u8 *)(temp_v0) + 4));
                (*(s32 *)((u8 *)(arg0) + 0x30)) = temp_v1;
                (*(s32 *)((u8 *)(arg0) + 0x2C)) = (s32) (*(s32 *)((u8 *)(temp_s3) + 0x40));
                (*(f32 *)((u8 *)(arg0) + 0x38)) = 0.0f;
                (*(s32 *)((u8 *)(arg0) + 0x34)) = temp_v1;
                (*(f32 *)((u8 *)(arg0) + 0x40)) = 0.0f;
                if (temp_a0 >= 0) {
                    var_f1 = (f32) temp_a0;
                } else {
                    var_f1 = 2.0f * (f32) ((temp_a0 & 1) | ((u32) temp_a0 >> 1));
                }
                (*(s32 *)((u8 *)(arg0) + 0x54)) = (s32) ((*(s32 *)((u8 *)(arg0) + 0x54)) + 1);
                (*(f32 *)((u8 *)(arg0) + 0x44)) = (f32) (var_f1 - 1.0f);
            case 1:                                 
                if (func_0012A490(arg0) != 0) {
                    (*(s32 *)((u8 *)(arg0) + 0x54)) = (s32) ((*(s32 *)((u8 *)(arg0) + 0x54)) + 1);
                }
                temp_v0_2 = (*(s32 *)((u8 *)(arg0) + 0x6C)) - 1;
                (*(s32 *)((u8 *)(arg0) + 0x6C)) = temp_v0_2;
                if (temp_v0_2 <= 0) {
                    func_0012E220(arg0, 0x3C, (f32) (*(s16 *)((u8 *)((((*(s32 *)((u8 *)(arg0) + 0x74)) * 0x3C) + temp_s3)) + 0x104)) * 0.0001f);
                }
            }
            return;
        case 2:                                     
            temp_v1_2 = (*(void **)((u8 *)(temp_s3) + 0x34));
            (*(void **)((u8 *)(arg0) + 0x28)) = temp_v1_2;
            temp_a0_2 = (*(s32 *)((u8 *)(temp_s3) + 0x5C));
            (*(s32 *)((u8 *)(arg0) + 0x60)) = (s32) ((*(s32 *)((u8 *)(arg0) + 0x60)) | 1);
            var_a1 = (*(s32 *)((u8 *)(temp_v1_2) + 4));
            (*(s32 *)((u8 *)(arg0) + 0x30)) = temp_a0_2;
            (*(s32 *)((u8 *)(arg0) + 0x2C)) = (s32) (*(s32 *)((u8 *)(temp_s3) + 0x48));
            (*(f32 *)((u8 *)(arg0) + 0x38)) = 0.0f;
            (*(s32 *)((u8 *)(arg0) + 0x34)) = temp_a0_2;
            (*(f32 *)((u8 *)(arg0) + 0x40)) = 0.0f;
            if (var_a1 >= 0) {
                var_f1_2 = (f32) var_a1;
            } else {
                var_f1_2 = 2.0f * (f32) ((var_a1 & 1) | ((u32) var_a1 >> 1));
            }
            (*(s32 *)((u8 *)(arg0) + 0x54)) = (s32) (temp_a2_2 + 1);
            temp_f0 = var_f1_2 - 1.0f;
            (*(s32 *)((u8 *)(arg0) + 0x34)) = 0;
            (*(f32 *)((u8 *)(arg0) + 0x40)) = temp_f0;
            (*(f32 *)((u8 *)(arg0) + 0x44)) = temp_f0;
            
        case 3:                                     
            func_0010C1B0(arg0, var_a1, temp_a2_2);
            if (KeyListFind(arg0, 3, 0) != 0) {
                if (func_0010C748(arg0) != 0) {
                    temp_s2 = temp_s3 + (((*(s32 *)((u8 *)(arg0) + 0x74)) * 0x3C) + 0xDC);
                    temp_a1 = __fixdfsi(__divdf3(__muldf3(__extendsfdf2((*(f32 (**)())0x10190C)((*(f32 *)((u8 *)(arg0) + 0x80)) - (*(f32 *)((u8 *)(temp_s1) + 0x80)), (*(f32 *)((u8 *)(arg0) + 0x88)) - (*(f32 *)((u8 *)(temp_s1) + 0x88)))), 0x81E0 << 0x2F), D_0016BFA0));
                    if ((*(s8 *)((u8 *)(temp_s2) + 0x33)) > 0) {
                        UnitHitReaction(temp_s1, temp_a1, (((*(s8 *)((u8 *)(temp_s2) + 0x32)) + 1) << 8) | 3, 0);
                    } else {
                        UnitHitReaction(temp_s1, temp_a1, 3, 0);
                    }
                }
            }
            if (KeyListFind(arg0, 1, 0) != 0) {
                if (func_0010C748(arg0) != 0) {
                    func_0011CE28(arg0, temp_s1, __fixdfsi(__divdf3(__muldf3(__extendsfdf2((*(s32 (**)())0x10190C)((*(f32 *)((u8 *)(arg0) + 0x80)) - (*(f32 *)((u8 *)(temp_s1) + 0x80)), (*(f32 *)((u8 *)(arg0) + 0x88)) - (*(f32 *)((u8 *)(temp_s1) + 0x88)))), 0x81E0 << 0x2F), D_0016BFA8)));
                }
                (*(s32 *)((u8 *)(arg0) + 0x60)) = (s32) ((*(s32 *)((u8 *)(arg0) + 0x60)) & 0xFFFFFFFE);
                (*(s32 *)((u8 *)(arg0) + 0x50)) = (s32) ((*(s32 *)((u8 *)(arg0) + 0x50)) + 1);
                (*(s32 *)((u8 *)(arg0) + 0xC0)) = 1;
                (*(s32 *)((u8 *)(arg0) + 0x54)) = 1;
                (*(f32 *)((u8 *)(arg0) + 0xC8)) = (f32) ((f32) (*(s16 *)((u8 *)((((*(s32 *)((u8 *)(arg0) + 0x74)) * 0x3C) + temp_s3)) + 0x104)) * 0.0001f);
            }
            break;
        }
        break;
    case 1:                                         
        if (((*(s32 *)((u8 *)(arg0) + 0x54)) == 0) || ((*(f32 *)((u8 *)(arg0) + 0x38)) == (*(f32 *)((u8 *)(arg0) + 0x40)))) {
            if (gSpecialBattle < 0x65) {
                func_0010C988(sp, 1, temp_a2);
                (*(f32 *)((u8 *)(arg0) + 0x8C)) = (*(s32 *)(sp + 0x0));
                (*(f32 *)((u8 *)(arg0) + 0x94)) = (*(s32 *)(sp + 0x4));
            }
            func_0011A2C8(arg0, 0x80);
        }
        break;
    }
}
