/* Parked: m2c draft made to compile. */
#include "common.h"

extern s32 D_00161B18;
extern s32 D_00165648;
extern s32 D_001661AC;
extern s32 func_0012A0C8();
extern s32  func_0012A5B0();
extern s32  func_0012F5B8();

void func_0014EFB0(void *arg0) {
    f32 var_f0;
    f32 var_f1;
    f32 var_f1_2;
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_a1_2;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 temp_v1_4;
    s32 temp_v1_5;
    u8 *temp_a1;
    u8 *temp_v0;
    u8 *temp_v0_2;
    u8 *temp_v1_3;

    temp_v1 = (*(s32 *)((u8 *)(arg0) + 0x50));
    temp_a1 = (*(void **)((u8 *)(arg0) + 0x120));
    switch (temp_v1) {                              
    case 0:                                         
        temp_v1_2 = (*(s32 *)((u8 *)(arg0) + 0x54));
        switch (temp_v1_2) {                        
        case 0:                                     
            if ((*(s32 *)((u8 *)(temp_a1) + 0)) == 6) {
                (*(f32 *)((u8 *)(arg0) + 0x70)) = 160.0f;
            }
            temp_v1_3 = ((*(s32 *)((u8 *)(arg0) + 0x58)) * 0x254) + &D_00161B18;
            (*(s64 *)((u8 *)(arg0) + 0x8C)) = (s64) (*(s64 *)((u8 *)(temp_v1_3) + 0x80));
            (*(s32 *)((u8 *)(arg0) + 0x94)) = (s32) (*(s32 *)((u8 *)(temp_v1_3) + 0x88));
            (*(f32 *)((u8 *)(arg0) + 0x38)) = 0.0f;
            temp_v0 = (*(void **)((u8 *)(temp_a1) + 0x3C));
            temp_v1_4 = (*(s32 *)((u8 *)(temp_a1) + 0x74));
            temp_a0 = (*(s32 *)((u8 *)(temp_v0) + 4));
            (*(s32 *)((u8 *)(arg0) + 0x30)) = temp_v1_4;
            (*(void **)((u8 *)(arg0) + 0x28)) = temp_v0;
            (*(s32 *)((u8 *)(arg0) + 0x34)) = temp_v1_4;
            (*(f32 *)((u8 *)(arg0) + 0x40)) = 0.0f;
            if (temp_a0 >= 0) {
                var_f1 = (f32) temp_a0;
            } else {
                var_f1 = 2.0f * (f32) ((temp_a0 & 1) | ((u32) temp_a0 >> 1));
            }
            (*(f32 *)((u8 *)(arg0) + 0xC)) = 1.0f;
            (*(f32 *)((u8 *)(arg0) + 0x44)) = (f32) (var_f1 - 1.0f);
            func_0012F5B8((*(s32 *)((u8 *)(arg0) + 0)));
            (*(s32 *)((u8 *)(arg0) + 0x4C)) = 0;
            (*(s32 *)((u8 *)(arg0) + 0x54)) = (s32) ((*(s32 *)((u8 *)(arg0) + 0x54)) + 1);
            
        case 1:                                     
            var_f0 = 0.01f;
            if (D_00165648 == 0xC) {
                var_f0 = (*(f32 *)((u8 *)(arg0) + 0x24C));
            }
            if ((func_0012A0C8(arg0, arg0 + 0x8C, 3, (f32) (*(s32 *)((u8 *)(arg0) + 0x15C)) * 9.6f * var_f0, 200.0f) != 0) || ((*(s32 *)((u8 *)(arg0) + 0x4C)) >= 0x81)) {
                (*(s32 *)((u8 *)(arg0) + 0x54)) = 0;
                (*(s32 *)((u8 *)(arg0) + 0x50)) = (s32) ((*(s32 *)((u8 *)(arg0) + 0x50)) + 1);
            }
            return;
        }
        break;
    case 1:                                         
        temp_a0_2 = (*(s32 *)((u8 *)(arg0) + 0x54));
        if (temp_a0_2 == 0) {
            temp_v0_2 = (*(void **)((u8 *)(temp_a1) + 0x38));
            temp_v1_5 = (*(s32 *)((u8 *)(temp_a1) + 0x70));
            temp_a1_2 = (*(s32 *)((u8 *)(temp_v0_2) + 4));
            (*(s32 *)((u8 *)(arg0) + 0x30)) = temp_v1_5;
            (*(f32 *)((u8 *)(arg0) + 0x38)) = 0.0f;
            (*(void **)((u8 *)(arg0) + 0x28)) = temp_v0_2;
            (*(s32 *)((u8 *)(arg0) + 0x34)) = temp_v1_5;
            (*(f32 *)((u8 *)(arg0) + 0x40)) = 0.0f;
            if (temp_a1_2 >= 0) {
                var_f1_2 = (f32) temp_a1_2;
            } else {
                var_f1_2 = 2.0f * (f32) ((temp_a1_2 & 1) | ((u32) temp_a1_2 >> 1));
            }
            (*(s32 *)((u8 *)(arg0) + 0x54)) = (s32) (temp_a0_2 + 1);
            (*(f32 *)((u8 *)(arg0) + 0x44)) = (f32) (var_f1_2 - 1.0f);
            (*(s32 *)((u8 *)(arg0) + 0xA8)) = (s32) ((D_001661AC + 0x6000) & 0xFFFF);
            
            func_0012A5B0(arg0, 0, 3, 0.0f);
            return;
        }
        if (temp_a0_2 != temp_v1) {
            return;
        }
        func_0012A5B0(arg0, 0, 3, 0.0f);
        return;
    }
}
