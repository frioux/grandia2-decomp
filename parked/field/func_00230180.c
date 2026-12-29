/* score 6706 - near miss, registers or instruction order differ */
#include "common.h"
#include "field_pad.h"

extern s16 D_0023BA78;
extern void ChrObjSetMotionNumberMiniGameDraw();
extern s32 LaneGameTryCatch();
extern s16 gLaneGameRunnerDelay;
extern void *gLaneGameRunner;
extern f32 D_00249880;
extern s16 D_002498AC;
extern s16 gLaneGameRunnerAction;
extern s16 D_002498AE;

void LaneGamePlayerUpdate(void) {
    f32 var_f0;
    s16 temp_v1;
    s16 var_a0;
    s16 var_v0;
    s16 var_v0_2;
    s32 temp_v1_2;
    s32 temp_v1_3;
    u8 *var_v1;
    u8 *temp_v0;
    if (gLaneGameRunnerDelay > 0) {
        if (D_0023BA78 >= 0) {
            D_0023BA78 = -1;
            var_v1 = *((u8 **) (((u8 *) gLaneGameRunner) + 0x24));
            var_f0 = (*((f32 *) (((u8 *) var_v1) + 0x10))) + 2.0f;
        } else {
            D_0023BA78 = 1;
            var_v1 = *((u8 **) (((u8 *) gLaneGameRunner) + 0x24));
            var_f0 = (*((f32 *) (((u8 *) var_v1) + 0x10))) - 2.0f;
        }
        *((f32 *) (((u8 *) var_v1) + 0x10)) = var_f0;
        temp_v0 = gLaneGameRunner;
        *((s32 *) (((u8 *) temp_v0) + 0x20)) = -0x4000;
        ChrObjSetMotionNumberMiniGameDraw(*((u8 **) (((u8 *) temp_v0) + 0x24)), 1);
        return;
    }
    if (D_0023BA78 == 0) {
        D_00249880 = *((f32 *) (((u8 *) (*((u8 **) (((u8 *) gLaneGameRunner) + 0x24)))) + 0x10));
    } else {
        D_0023BA78 = 0;
        *((f32 *) (((u8 *) (*((u8 **) (((u8 *) gLaneGameRunner) + 0x24)))) + 0x10)) = (f32) D_00249880;
    }
    if (D_002498AC > 0) {
        var_v0 = ((u16) D_002498AC) - 1;
        goto block_12;
    }
    var_v0 = 5;
    if ((*((s32 *) (((u8 *) gFieldPad) + 0x10))) & 4) {
        block_12:
        D_002498AC = var_v0;
    }
    temp_v1 = gLaneGameRunnerAction;
    switch (temp_v1) {
        case 0:
            var_v0_2 = 7;
            if (D_002498AC <= 0) {
            var_v0_2 = 3;
            if ((*((s32 *) (((u8 *) gFieldPad) + 8))) & 0x80) {
                goto block_69;
            }
        } else {
            block_69:
            gLaneGameRunnerAction = var_v0_2;
        }
        default:
            break;
        case 1:
            var_v0_2 = 8;
            if ((D_002498AC <= 0) && ((temp_v1_2 = *((s32 *) (((u8 *) gFieldPad) + 8)), var_v0_2 = 4, (temp_v1_2 & 0x80) == 0))) {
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
            if (D_002498AC <= 0) {
            var_v0_2 = 5;
            do {
            }
            while (0);
            if ((*((s32 *) (((u8 *) gFieldPad) + 8))) & 0x40) {
                goto block_69;
            }
        } else {
            goto block_69;
        }
            break;
        case 3:
            if ((*((f32 *) (((u8 *) (*((u8 **) (((u8 *) gLaneGameRunner) + 0x24)))) + 0x10))) <= 650.0f) {
            var_v0_2 = 4;
            if (!((*((s32 *) (((u8 *) gFieldPad) + 8))) & 0x80)) {
                var_v0_2 = 1;
            }
            goto block_69;
        }
            var_v0_2 = 6;
            if ((*((s32 *) (((u8 *) gFieldPad) + 8))) & 0x40) {
            goto block_69;
        }
            break;
        case 4:
            var_v0_2 = 2;
            if (!((*((f32 *) (((u8 *) (*((u8 **) (((u8 *) gLaneGameRunner) + 0x24)))) + 0x10))) <= 300.0f)) {
            var_v0_2 = 5;
            if ((*((s32 *) (((u8 *) gFieldPad) + 8))) & 0x40) {
                goto block_69;
            }
        } else {
            goto block_69;
        }
            break;
        case 5:
            if ((*((f32 *) (((u8 *) (*((u8 **) (((u8 *) gLaneGameRunner) + 0x24)))) + 0x10))) >= 650.0f) {
            var_v0_2 = 6;
            if (!((*((s32 *) (((u8 *) gFieldPad) + 8))) & 0x40)) {
                var_v0_2 = 1;
            }
            goto block_69;
        }
            var_v0_2 = 4;
            if ((*((s32 *) (((u8 *) gFieldPad) + 8))) & 0x80) {
            goto block_69;
        }
            break;
        case 6:
            if ((*((f32 *) (((u8 *) (*((u8 **) (((u8 *) gLaneGameRunner) + 0x24)))) + 0x10))) >= 1000.0f) {
            block_39:
            gLaneGameRunnerAction = 0;
        } else {
            var_v0_2 = 3;
            if ((*((s32 *) (((u8 *) gFieldPad) + 8))) & 0x80) {
                goto block_69;
            }
        }
            break;
        case 7:
            if ((*((f32 *) (((u8 *) (*((u8 **) (((u8 *) gLaneGameRunner) + 0x24)))) + 8))) >= 4360.0f) {
            var_v0_2 = 0xD;
            if (LaneGameTryCatch() == 0) {
                gLaneGameRunnerAction = 0xA;
                D_002498AE = 0xA;
            } else {
                goto block_69;
            }
        }
            break;
        case 8:
            if ((*((f32 *) (((u8 *) (*((u8 **) (((u8 *) gLaneGameRunner) + 0x24)))) + 8))) >= 4360.0f) {
            var_v0_2 = 0xE;
            if (LaneGameTryCatch() == 0) {
                var_a0 = 0xB;
                block_51:
                D_002498AE = 0xA;
                gLaneGameRunnerAction = var_a0;
            } else {
                goto block_69;
            }
        }
            break;
        case 9:
            if ((*((f32 *) (((u8 *) (*((u8 **) (((u8 *) gLaneGameRunner) + 0x24)))) + 8))) >= 4360.0f) {
            var_v0_2 = 0xF;
            if (LaneGameTryCatch() == 0) {
                var_a0 = 0xC;
                goto block_51;
            }
            goto block_69;
        }
            break;
        case 10:
            if (D_002498AE <= 0) {
            var_v0_2 = 0xD;
            goto block_69;
        }
            block_57:
        D_002498AE = (s16) (((u16) D_002498AE) - 1);
            break;
        case 11:
            if (D_002498AE <= 0) {
            var_v0_2 = 0xE;
            goto block_69;
        }
            goto block_57;
        case 12:
            if (D_002498AE > 0) {
            goto block_57;
        }
            var_v0_2 = 0xF;
            goto block_69;
        case 13:
            if ((*((f32 *) (((u8 *) (*((u8 **) (((u8 *) gLaneGameRunner) + 0x24)))) + 8))) <= 4200.0f) {
            var_v0_2 = 3;
            if ((*((s32 *) (((u8 *) gFieldPad) + 8))) & 0x80) {
                goto block_69;
            }
            goto block_39;
        }
            break;
        case 14:
            if ((*((f32 *) (((u8 *) (*((u8 **) (((u8 *) gLaneGameRunner) + 0x24)))) + 8))) <= 4200.0f) {
            temp_v1_3 = *((s32 *) (((u8 *) gFieldPad) + 8));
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
            if ((*((f32 *) (((u8 *) (*((u8 **) (((u8 *) gLaneGameRunner) + 0x24)))) + 8))) <= 4200.0f) {
            var_v0_2 = 5;
            if (!((*((s32 *) (((u8 *) gFieldPad) + 8))) & 0x80)) {
                var_v0_2 = 2;
            }
            goto block_69;
        }
            break;
    }
}
