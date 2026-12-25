#include "common.h"

extern s32 func_001217A0(s32);
extern void func_00121848(s32);
extern void func_00121A68(s32, f32, f32, f32);
extern void func_00121AB0(s32, f32);
extern void func_00121B18(s32, f32, f32, f32, f32);
extern void func_00121B68(s32, f32, f32);

void func_00120180(void *arg0) {
    f32 temp_f1;
    s32 temp_v0;
    s32 temp_v1;
    s32 temp_v1_2;
    temp_v1 = (*(s32 *)((u8 *)(arg0) + 4));
    switch (temp_v1) {
    case 0:
        (*(s32 *)((u8 *)(arg0) + 8)) = 0;
        temp_v0 = func_001217A0(0x10000);
        (*(s32 *)((u8 *)(arg0) + 0xC)) = temp_v0;
        func_00121A68(temp_v0, (*(f32 *)((u8 *)(arg0) + 0x20)), (*(f32 *)((u8 *)(arg0) + 0x24)), (*(f32 *)((u8 *)(arg0) + 0x28)));
        func_00121B18((*(s32 *)((u8 *)(arg0) + 0xC)), 1.0f, 0.2f, 1.5f, 2.0f);
        func_00121B68((*(s32 *)((u8 *)(arg0) + 0xC)), 128.0f, 256.0f);
        (*(s32 *)((u8 *)(arg0) + 4)) = (s32) ((*(s32 *)((u8 *)(arg0) + 4)) + 1);
    case 1:
        temp_v1_2 = (*(s32 *)((u8 *)(arg0) + 8)) + 1;
        (*(s32 *)((u8 *)(arg0) + 8)) = temp_v1_2;
        if (temp_v1_2 < 0x34) {
            temp_f1 = 1.0f - ((f32) temp_v1_2 / 52.0f);
            (*(f32 *)((u8 *)(arg0) + 0x14)) = temp_f1;
            func_00121AB0((*(s32 *)((u8 *)(arg0) + 0xC)), temp_f1);
            return;
        }
        func_00121848((*(s32 *)((u8 *)(arg0) + 0xC)));
        (*(s32 *)((u8 *)(arg0) + 0)) = 0;
        return;
    }
}
