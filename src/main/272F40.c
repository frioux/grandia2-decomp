#include "common.h"

extern void *func_00272918(void *);
extern void func_00272B68(void *, s32);
extern s32 func_00272E28(void *, s32 *);
extern void func_00273470(s32, void *);
extern void func_002739E8(void *, s32, s32 *);
extern void func_002A6A80(s32 *);
extern void *thTexMan_Entry(s32);
extern s32 thTex_fread(s32);
extern s32 D_BBB500;
extern s32 D_CBB520;

s32 func_00272F40(void *arg0) {
    s32 temp_a0;
    s32 temp_s0;
    s32 temp_v0_2;
    s32 temp_v1;
    void *temp_v0;
    void *var_a0;
    var_a0 = (void *) 0xFFFFFFFF;
    if ((*((s32 *) (((u8 *) arg0) + 4))) & 0x800000) {
        var_a0 = *((void **) (((u8 *) arg0) + 8));
    }
    temp_v0 = func_00272918(var_a0);
    *((void **) (((u8 *) arg0) + 8)) = temp_v0;
    if (temp_v0 == 0) {
  do { func_002A6A80(STR_003FE4D8); loop_4: goto loop_4; } while (0);
    }
    if ((*((s32 *) (((u8 *) temp_v0) + 0x34))) != 0) {
        temp_s0 = *((s32 *) (((u8 *) temp_v0) + 0));
        func_00272B68(temp_v0, 1);
        *((s32 *) (((u8 *) temp_v0) + 0)) = temp_s0;
    }
    temp_v1 = *((s32 *) (((u8 *) arg0) + 4));
    if (temp_v1 & 0x40000000) {
        temp_a0 = *((s32 *) (((u8 *) arg0) + 0));
        if (temp_a0 != 0) {
            func_00273470(temp_a0, temp_v0 + 0x14);
        }
        func_002739E8(temp_v0, *((s32 *) (((u8 *) temp_v0) + 0x14)), 0);
    } else
        if (temp_v1 & 0x10000000) {
        func_002A6A80(STR_003FE508);
    } else
        if (thTex_fread(*((s32 *) (((u8 *) arg0) + 0))) != 0) {
        temp_v0_2 = func_00272E28(temp_v0, &D_BBB500);
        if (temp_v0_2 != 0) {
            func_002739E8(temp_v0, temp_v0_2, &D_CBB520);
        } else {
            func_002A6A80(STR_003FE550);
        }
    }
    *((void **) (((u8 *) thTexMan_Entry(*((s32 *) (((u8 *) temp_v0) + 0)))) + 4)) = temp_v0;
    *((u16 *) (((u8 *) temp_v0) + 0x40)) = (u16) ((*((u16 *) (((u8 *) temp_v0) + 0x40))) + 1);
    return 1;
}
