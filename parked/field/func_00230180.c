/* score 11445 - compiling draft, structure and types not yet matched */
#include "common.h"

extern s16 D_0023BA78;
extern void *gFieldPad;
extern void func_0022F750();
extern s32 func_00231588();

void func_00230180(void) {
    f32 var_f0;
    s16 temp_v1;
    s16 var_a0;
    s16 var_v0;
    s16 var_v0_2;
    s32 temp_v1_2;
    s32 temp_v1_3;
    u8 *var_v1;
    u8 *temp_v0;

    if (*(s16 *)0x2498B0 > 0) {
        if (D_0023BA78 >= 0) {
            D_0023BA78 = -1;
            var_v1 = (*(u8 **)((u8 *)(*(void **)0x2498A4) + 0x24));
            var_f0 = (*(f32 *)((u8 *)(var_v1) + 0x10)) + 2.0f;
        } else {
            D_0023BA78 = 1;
            var_v1 = (*(u8 **)((u8 *)(*(void **)0x2498A4) + 0x24));
            var_f0 = (*(f32 *)((u8 *)(var_v1) + 0x10)) - 2.0f;
        }
        (*(f32 *)((u8 *)(var_v1) + 0x10)) = var_f0;
        temp_v0 = *(void **)0x2498A4;
        (*(s32 *)((u8 *)(temp_v0) + 0x20)) = -0x4000;
        func_0022F750((*(u8 **)((u8 *)(temp_v0) + 0x24)), 1);
        return;
    }
    if (D_0023BA78 == 0) {
        *(f32 *)0x249880 = (*(f32 *)((u8 *)((*(u8 **)((u8 *)(*(s32 *)0x2498A4) + 0x24))) + 0x10));
    } else {
        D_0023BA78 = 0;
        (*(f32 *)((u8 *)((*(u8 **)((u8 *)(*(s32 *)0x2498A4) + 0x24))) + 0x10)) = (f32) *(s32 *)0x249880;
    }
    if (*(s16 *)0x2498AC > 0) {
        var_v0 = (u16) *(s16 *)0x2498AC - 1;
        goto block_12;
    }
    var_v0 = 5;
    if ((*(s32 *)((u8 *)(gFieldPad) + 0x10)) & 4) {
block_12:
        *(s16 *)0x2498AC = var_v0;
    }
    temp_v1 = *(s16 *)0x2498A8;
    switch (temp_v1) {
    case 0:
        var_v0_2 = 7;
        if (*(s16 *)0x2498AC <= 0) {
            var_v0_2 = 3;
            if ((*(s32 *)((u8 *)(gFieldPad) + 8)) & 0x80) {
                goto block_69;
            }
        } else {
block_69:
            *(s16 *)0x2498A8 = var_v0_2;
        }
    default:
        break;
    case 1:
        var_v0_2 = 8;
        if ((*(s16 *)0x2498AC <= 0) && (temp_v1_2 = (*(s32 *)((u8 *)(gFieldPad) + 8)), var_v0_2 = 4, ((temp_v1_2 & 0x80) == 0))) {
            var_v0_2 = 6;
            if (temp_v1_2 & 0x40) {
                goto block_69;
            }
        } else {
            goto block_69;
        }
        break;
    case 2:
        var_v0_2 = 9;
        if (*(s16 *)0x2498AC <= 0) {
            var_v0_2 = 5;
            if ((*(s32 *)((u8 *)(gFieldPad) + 8)) & 0x40) {
                goto block_69;
            }
        } else {
            goto block_69;
        }
        break;
    case 3:
        if ((*(f32 *)((u8 *)((*(u8 **)((u8 *)(*(s32 *)0x2498A4) + 0x24))) + 0x10)) <= 650.0f) {
            var_v0_2 = 4;
            if (!((*(s32 *)((u8 *)(gFieldPad) + 8)) & 0x80)) {
                var_v0_2 = 1;
            }
            goto block_69;
        }
        var_v0_2 = 6;
        if ((*(s32 *)((u8 *)(gFieldPad) + 8)) & 0x40) {
            goto block_69;
        }
        break;
    case 4:
        var_v0_2 = 2;
        if (!((*(f32 *)((u8 *)((*(u8 **)((u8 *)(*(s32 *)0x2498A4) + 0x24))) + 0x10)) <= 300.0f)) {
            var_v0_2 = 5;
            if ((*(s32 *)((u8 *)(gFieldPad) + 8)) & 0x40) {
                goto block_69;
            }
        } else {
            goto block_69;
        }
        break;
    case 5:
        if ((*(f32 *)((u8 *)((*(u8 **)((u8 *)(*(s32 *)0x2498A4) + 0x24))) + 0x10)) >= 650.0f) {
            var_v0_2 = 6;
            if (!((*(s32 *)((u8 *)(gFieldPad) + 8)) & 0x40)) {
                var_v0_2 = 1;
            }
            goto block_69;
        }
        var_v0_2 = 4;
        if ((*(s32 *)((u8 *)(gFieldPad) + 8)) & 0x80) {
            goto block_69;
        }
        break;
    case 6:
        if ((*(f32 *)((u8 *)((*(u8 **)((u8 *)(*(s32 *)0x2498A4) + 0x24))) + 0x10)) >= 1000.0f) {
block_39:
            *(s16 *)0x2498A8 = 0;
        } else {
            var_v0_2 = 3;
            if ((*(s32 *)((u8 *)(gFieldPad) + 8)) & 0x80) {
                goto block_69;
            }
        }
        break;
    case 7:
        if ((*(f32 *)((u8 *)((*(u8 **)((u8 *)(*(s32 *)0x2498A4) + 0x24))) + 8)) >= 4360.0f) {
            var_v0_2 = 0xD;
            if (func_00231588() == 0) {
                *(s16 *)0x2498A8 = 0xA;
                *(s16 *)0x2498AE = 0xA;
            } else {
                goto block_69;
            }
        }
        break;
    case 8:
        if ((*(f32 *)((u8 *)((*(u8 **)((u8 *)(*(s32 *)0x2498A4) + 0x24))) + 8)) >= 4360.0f) {
            var_v0_2 = 0xE;
            if (func_00231588() == 0) {
                var_a0 = 0xB;
block_51:
                *(s32 *)0x2498AE = 0xA;
                *(s16 *)0x2498A8 = var_a0;
            } else {
                goto block_69;
            }
        }
        break;
    case 9:
        if ((*(f32 *)((u8 *)((*(u8 **)((u8 *)(*(s32 *)0x2498A4) + 0x24))) + 8)) >= 4360.0f) {
            var_v0_2 = 0xF;
            if (func_00231588() == 0) {
                var_a0 = 0xC;
                goto block_51;
            }
            goto block_69;
        }
        break;
    case 10:
        if (*(s32 *)0x2498AE <= 0) {
            var_v0_2 = 0xD;
            goto block_69;
        }
block_57:
        *(s32 *)0x2498AE = (s16) ((u16) *(s32 *)0x2498AE - 1);
        break;
    case 11:
        if (*(s32 *)0x2498AE <= 0) {
            var_v0_2 = 0xE;
            goto block_69;
        }
        goto block_57;
    case 12:
        if (*(s32 *)0x2498AE > 0) {
            goto block_57;
        }
        var_v0_2 = 0xF;
        goto block_69;
    case 13:
        if ((*(f32 *)((u8 *)((*(u8 **)((u8 *)(*(s32 *)0x2498A4) + 0x24))) + 8)) <= 4200.0f) {
            var_v0_2 = 3;
            if ((*(s32 *)((u8 *)(gFieldPad) + 8)) & 0x80) {
                goto block_69;
            }
            goto block_39;
        }
        break;
    case 14:
        if ((*(f32 *)((u8 *)((*(u8 **)((u8 *)(*(s32 *)0x2498A4) + 0x24))) + 8)) <= 4200.0f) {
            temp_v1_3 = (*(s32 *)((u8 *)(gFieldPad) + 8));
            var_v0_2 = 4;
            if (!(temp_v1_3 & 0x80)) {
                var_v0_2 = 6;
                if (!(temp_v1_3 & 0x40)) {
                    var_v0_2 = 1;
                }
            }
            goto block_69;
        }
        break;
    case 15:
        if ((*(f32 *)((u8 *)((*(u8 **)((u8 *)(*(s32 *)0x2498A4) + 0x24))) + 8)) <= 4200.0f) {
            var_v0_2 = 5;
            if (!((*(s32 *)((u8 *)(gFieldPad) + 8)) & 0x80)) {
                var_v0_2 = 2;
            }
            goto block_69;
        }
        break;
    }
}
