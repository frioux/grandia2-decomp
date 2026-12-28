/* Parked: score 7408. m2c's draft made to compile; not worked over yet. */
#include "common.h"
#include "slots.h"

extern s32 D_00165D08;
extern s32 D_16D938;
extern s32 D_16D940;
extern char btlCameraShot[];
extern f32 D_00165CE8[];
extern void UtilWorldToScreen(void *, void *, f32 *);
extern void func_00118B08(void *, void *, f32, f32, f32);

void func_0012BD50(void) {
    s32 saved_reg_s0;
    s32 saved_reg_s2;
    s32 sp0;
    s32 sp14;
    s32 sp28;
    s32 sp2C;
    s32 sp4;
    u8 sp[64];
    s32 *temp_a0;
    f32 temp_f1;
    f32 temp_f20;
    f32 temp_f20_2;
    f32 temp_f20_3;
    f32 temp_f21;
    f32 temp_f5;
    s32 temp_a2;
    s32 temp_s2;
    void *temp_v1;

    temp_f1 = (*(f32 *)((u8 *)(btlCameraShot) + 0x14)) + ((*(f32 (**)())njSinSlot)((*(s32 *)((u8 *)(btlCameraShot) + 0x30))) * 8192.0f);
    sp14 = 0;
    (*(f32 *)(sp + 0x10)) = temp_f1;
    (*(f32 *)(sp + 0x18)) = (*(f32 *)((u8 *)(btlCameraShot) + 0x1C)) + ((*(f32 (**)())njCosSlot)((*(s32 *)((u8 *)(btlCameraShot) + 0x30))) * 8192.0f);
    UtilWorldToScreen(0, (sp + 0x10), sp);
    if ((*(s32 *)((u8 *)(&D_16D938) + -0x26C8)) != 0) {
        (*(s32 (**)())njSetTextureSlot)(&D_16D938);
        (*(void (**)())njQuadTextureStartSlot)(0);
        (*(s32 (**)())njSetQuadTextureSlot)(0, ((((((saved_reg_s0 | 0xFF000000) & 0xFF00FFFF) | (((s32) ((*(f32 *)((u8 *)(&D_16D940) + 4)) * 255.0f * (*(f32 *)((u8 *)(&D_16D940) + -0x26C0))) & 0xFF) << 0x10)) & 0xFFFF00FF) | (((s32) ((*(f32 *)((u8 *)(&D_16D940) + 8)) * 255.0f * (*(f32 *)((u8 *)(&D_16D940) + -0x26C0))) & 0xFF) << 8)) & ~0xFF) | ((s32) ((*(f32 *)((u8 *)(&D_16D940) + 0xC)) * 255.0f * (*(f32 *)((u8 *)(&D_16D940) + -0x26C0))) & 0xFF), 0xFFFF00FF, -0x100);
    }
    sp2C = 0;
    sp28 = (*(s32 *)((u8 *)(btlCameraShot) + 0x34));
    temp_f20 = (f32) (u16) (*(s32 *)((u8 *)(btlCameraShot) + 0x30)) * 0.000015258789f * 3840.0f;
    (*(f32 *)(sp + 0x24)) = 1.0f;
    (*(f32 *)(sp + 0x20)) = 1.0f;
    temp_f20_2 = (temp_f20 - ((*(f32 (**)())floorfSlot)(temp_f20 / 768.0f) * 768.0f)) - 1472.0f;
    temp_f21 = sp0 + (temp_f20_2 * (*(s32 (**)())njCosSlot)(-sp28));
    temp_f20_3 = sp4 + (temp_f20_2 * (*(s32 (**)())njSinSlot)(-sp28));
    if ((*(s32 *)((u8 *)(&D_16D938) + -0x26C8)) != 0) {
        func_00118B08((sp + 0x20), &D_00165D08, temp_f21, temp_f20_3, 0.000015260186f);
        func_00118B08((sp + 0x20), &D_00165D08 + 0x20, temp_f21, temp_f20_3, 0.00001525972f);
        sp28 = 0;
        func_00118B08((sp + 0x20), &D_00165D08 - 0x20, 0.0f, 0.0f, 0.000015259255f);
        (*(s32 (**)())njQuadTextureEndSlot)();
    }
    temp_a0 = *(s32 **)0x16D950;
    if (temp_a0 != 0) {
        (*(s32 (**)())njSetTextureSlot)(temp_a0);
        temp_v1 = *(void **)0x16D954;
        if (temp_v1 != 0) {
            temp_f5 = (*(f32 *)((u8 *)(temp_v1) + 0));
            temp_a2 = saved_reg_s2 & 0xFFFFFF & 0xFFFF;
            temp_s2 = ((((temp_a2 | ((s32) (temp_f5 * 255.0f) << 0x18) | (((s32) ((*(f32 *)((u8 *)(temp_v1) + 4)) * 255.0f) & 0xFF) << 0x10)) & 0xFFFF00FF) | (((s32) ((*(f32 *)((u8 *)(temp_v1) + 8)) * 255.0f) & 0xFF) << 8)) & ~0xFF) | ((s32) ((*(f32 *)((u8 *)(temp_v1) + 0xC)) * 255.0f) & 0xFF);
            if (temp_f5 < 1.0f) {
                (*(s32 (**)())njQuadTextureStartSlot)(1, 0xFFFF00FF, temp_a2, -0x100);
            } else {
                (*(s32 (**)())njQuadTextureStartSlot)(0, 0xFFFF00FF, temp_a2, -0x100);
            }
            (*(s32 (**)())njSetQuadTextureSlot)(0, temp_s2);
        } else {
            (*(s32 (**)())njQuadTextureStartSlot)(0);
            (*(s32 (**)())njSetQuadTextureSlot)(0, 0xFFFFFFFF);
        }
        func_00118B08((sp + 0x20), D_00165CE8, 0.0f, 0.0f, 0.000015259255f);
        sp28 = (*(s32 *)((u8 *)(btlCameraShot) + 0x34));
        func_00118B08((sp + 0x20), D_00165CE8 + 0x20, temp_f21, temp_f20_3, 0.000015260186f);
        func_00118B08((sp + 0x20), D_00165CE8 + 0x40, temp_f21, temp_f20_3, 0.00001525972f);
        (*(s32 (**)())njQuadTextureEndSlot)();
    }
}
