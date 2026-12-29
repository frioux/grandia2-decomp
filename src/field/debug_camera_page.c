/*
 * The debug camera page and the helpers it uses.
 */
#include "common.h"
#include "field_party.h"
#include "field_pad.h"
#include "slots.h"

typedef struct {
    u16 flags;
    u16 unk2;
    f32 ax;
    f32 ay;
    f32 az;
    u8 unk10[0xC];
    s32 angz;
    s32 fov;
    f32 nearZ;
    f32 farZ;
    u8 unk2C[0x18];
    f32 bx;
    f32 by;
    f32 bz;
    f32 scale;
    s32 angx;
    s32 angy;
    f32 rate;
} DebugCamera;

typedef struct {
    f32 unk0;
    f32 dist;
    f32 width;
    f32 height;
    f32 unk10;
    f32 unk14;
} DebugView;

extern s32 gDebugPage;
extern s32 gDebugCameraCursor;
extern s32 gDebugCameraCursorLine;
extern s32 gDebugCameraZoomMode;
extern s32 gDebugCameraMode;
extern char *gDebugOffOn[];
extern char *gDebugCameraZoomNames[];
extern char *gDebugCameraFlagNames[];
extern s8 gCamTiltEnabled;
extern s8 gCamLimitsEnabled; /* bit 0; the rest is not used */
extern DebugView gFieldDisplay;

DebugCamera *CamGet(void);
void CamLockSet(s32 a, s32 b);
void CamRoomInit(void);
void FieldCamSetZoomMode(s32 index);
f32 fabsf(f32 x);

/* the value of `key` in a table of key and value pairs, 0 if it is not there */
s32 DebugNameOfCode(s32 key, s32 *table, s32 count) {
    s32 i;

    for (i = 0; i < count; i++, table += 2) {
        if (table[0] == key) {
            return table[1];
        }
    }
    return 0;
}

/* debug: with Y and X held, up and down move the leader in height */
void DebugMoveLeaderHeight(void) {
    FieldActor *leader;

    if ((gFieldPad->off & PAD_Y) && (gFieldPad->held & PAD_X)) {
        leader = PartyMemberGet(0);
        if (gFieldPad->held & PAD_UP) {
            leader->model->pos[1] += 10.0f;
        }
        if (gFieldPad->held & PAD_DOWN) {
            leader->model->pos[1] -= 10.0f;
        }
    }
}

void DebugCameraPage(void) {
    s32 changed = 0;
    DebugCamera *camera = CamGet();
    if (gFieldPad->held & 0x200) {
        if (gFieldPad->pressed & 0x10) {
            gDebugCameraCursor--;
        }
        if (gFieldPad->pressed & 0x20) {
            gDebugCameraCursor++;
        }
        if (gDebugCameraCursor >= 0x12) {
            gDebugCameraCursor = 0;
        }
        if (gDebugCameraCursor < 0) {
            gDebugCameraCursor = 0x11;
        }
        switch (gDebugCameraCursor) {
        case 0:
            gDebugCameraCursorLine = 0x8;
            if (gFieldPad->pressed & 0x40) {
                gDebugCameraMode--;
                changed = 1;
            }
            if (gFieldPad->pressed & 0x80) {
                gDebugCameraMode++;
                changed = 1;
            }
            if (gDebugCameraMode < 0) {
                gDebugCameraMode = 0;
                changed = 1;
            }
            if (gDebugCameraMode >= 4) {
                gDebugCameraMode = 3;
                changed = 1;
            }
            if (changed) {
                if (gDebugCameraMode == 0) {
                    CamLockSet(0, 0);
                    camera->flags &= ~7;
                } else {
                    CamLockSet(0, 1);
                }
                if (gDebugCameraMode == 1) {
                    camera->flags &= ~6;
                }
                if (gDebugCameraMode == 2) {
                    camera->flags |= 2;
                    camera->flags &= ~4;
                }
                if (gDebugCameraMode == 3) {
                    camera->flags |= 2;
                    camera->flags &= ~4;
                }
            }
            break;
        case 1:
            gDebugCameraCursorLine = 0x9;
            switch (gDebugCameraMode) {
            case 1:
                if (gFieldPad->held & 0x40) {
                    camera->angx -= 0x30;
                }
                if (gFieldPad->held & 0x80) {
                    camera->angx += 0x30;
                }
                break;
            case 2:
                if (gFieldPad->pressed & 0x40) {
                    camera->bx -= 10.0f;
                }
                if (gFieldPad->pressed & 0x80) {
                    camera->bx += 10.0f;
                }
                break;
            case 3:
                if (gFieldPad->pressed & 0x40) {
                    camera->ax -= 10.0f;
                }
                if (gFieldPad->pressed & 0x80) {
                    camera->ax += 10.0f;
                }
                break;
            }
            break;
        case 2:
            gDebugCameraCursorLine = 0xA;
            switch (gDebugCameraMode) {
            case 1:
                if (gFieldPad->held & 0x40) {
                    camera->angy -= 0x30;
                }
                if (gFieldPad->held & 0x80) {
                    camera->angy += 0x30;
                }
                break;
            case 2:
                if (gFieldPad->pressed & 0x40) {
                    camera->by -= 10.0f;
                }
                if (gFieldPad->pressed & 0x80) {
                    camera->by += 10.0f;
                }
                break;
            case 3:
                if (gFieldPad->pressed & 0x40) {
                    camera->ay -= 10.0f;
                }
                if (gFieldPad->pressed & 0x80) {
                    camera->ay += 10.0f;
                }
                break;
            }
            break;
        case 3:
            gDebugCameraCursorLine = 0xB;
            switch (gDebugCameraMode) {
            case 1:
                if (gFieldPad->held & 0x40) {
                    camera->angz -= 0x30;
                }
                if (gFieldPad->held & 0x80) {
                    camera->angz += 0x30;
                }
                break;
            case 2:
                if (gFieldPad->pressed & 0x40) {
                    camera->bz -= 10.0f;
                }
                if (gFieldPad->pressed & 0x80) {
                    camera->bz += 10.0f;
                }
                break;
            case 3:
                if (gFieldPad->pressed & 0x40) {
                    camera->az -= 10.0f;
                }
                if (gFieldPad->pressed & 0x80) {
                    camera->az += 10.0f;
                }
                break;
            }
            if (gDebugCameraMode == 0) {
                camera->flags &= ~7;
            }
            if (gDebugCameraMode == 1) {
                camera->flags |= 1;
                camera->flags &= ~6;
            }
            if (gDebugCameraMode == 2) {
                camera->flags |= 3;
                camera->flags &= ~4;
            }
            if (gDebugCameraMode == 3) {
                camera->flags |= 3;
                camera->flags &= ~4;
            }
            break;
        case 4:
            gDebugCameraCursorLine = 0xC;
            if (gFieldPad->pressed & 0xC0) {
                if (camera->flags & 2) {
                    camera->flags &= ~2;
                } else {
                    camera->flags |= 2;
                }
            }
            break;
        case 5:
            gDebugCameraCursorLine = 0xD;
            if (gFieldPad->held & 0x40) {
                camera->rate -= 0.01f;
            }
            if (gFieldPad->held & 0x80) {
                camera->rate += 0.01f;
            }
            break;
        case 6:
            gDebugCameraCursorLine = 0xE;
            if (gFieldPad->pressed & 0xC0) {
                if (gCamTiltEnabled) {
                    gCamTiltEnabled = 0;
                } else {
                    gCamTiltEnabled = 1;
                }
            }
            break;
        case 7: {
            s32 fov;
            f32 scale;
            s32 moved;
            gDebugCameraCursorLine = 0xF;
            moved = 0;
            fov = camera->fov;
            scale = camera->scale;
            if (gFieldPad->held & 0x200) {
                if (gFieldPad->held & 0x40) {
                    fov -= 0x5B;
                    moved = 1;
                }
                if (gFieldPad->held & 0x80) {
                    fov += 0x5B;
                    moved = 1;
                }
                if (fov < 0x38E) {
                    fov = 0x38E;
                }
                if (fov > 0x638E) {
                    fov = 0x638E;
                }
                if (moved) {
                    f32 half = gFieldDisplay.width * 0.5f;
                    f32 dist = gFieldDisplay.dist;
                    half *= njTan(0x4000 - (fov >> 1));
                    camera->fov = fov;
                    gFieldDisplay.dist = half;
                    scale = scale / dist * half;
                    camera->scale = scale;
                    ((void (*)(s32))(*(s32 *) func_0025D020Slot))(fov);
                    njSetCameraAngle(&camera->ax, fov);
                }
            }
            break;
        }
        case 8:
            gDebugCameraCursorLine = 0x10;
            if (gFieldPad->held & 0x200) {
                f32 dist = gFieldDisplay.dist;
                s32 fov;
                if (gFieldPad->held & 0x40) {
                    dist -= dist * 0.03125f;
                }
                if (gFieldPad->held & 0x80) {
                    dist += dist * 0.03125f;
                }
                fov = ((s32) (((*(f32(**)(f32)) atanfSlot)((gFieldDisplay.width * 0.5f) / dist) * 65536.0) /
                              6.283184)) *
                      2;
                camera->fov = fov;
                ((void (*)(s32))(*(s32 *) func_0025D020Slot))(fov);
                gFieldDisplay.dist = dist;
                njSetCameraAngle(&camera->ax, fov);
            }
            break;
        case 9:
            gDebugCameraCursorLine = 0x11;
            if (gFieldPad->held & 0x40) {
                camera->scale -= camera->scale * 0.02f;
            }
            if (gFieldPad->held & 0x80) {
                camera->scale += camera->scale * 0.02f;
            }
            break;
        case 10:
            gDebugCameraCursorLine = 0x12;
            if (gFieldPad->pressed & 0x40) {
                gDebugCameraZoomMode--;
            }
            if (gFieldPad->pressed & 0x80) {
                gDebugCameraZoomMode++;
            }
            if (gDebugCameraZoomMode < 0) {
                gDebugCameraZoomMode = 0;
            }
            if (gDebugCameraZoomMode >= 5) {
                gDebugCameraZoomMode = 4;
            }
            if (gFieldPad->held & 2) {
                FieldCamSetZoomMode(gDebugCameraZoomMode);
                CamRoomInit();
            }
            break;
        case 11:
            gDebugCameraCursorLine = 0x14;
            if (gFieldPad->held & 0x40) {
                camera->nearZ -= camera->nearZ * 0.02f;
            }
            if (gFieldPad->held & 0x80) {
                camera->nearZ += camera->nearZ * 0.02f;
            }
            break;
        case 12:
            gDebugCameraCursorLine = 0x15;
            if (gFieldPad->held & 0x40) {
                camera->farZ -= camera->farZ * 0.02f;
            }
            if (gFieldPad->held & 0x80) {
                camera->farZ += camera->farZ * 0.02f;
            }
            break;
        case 13:
            gDebugCameraCursorLine = 0x17;
            if (gFieldPad->held & 0x40) {
                gFieldDisplay.width -= 10.0f;
            }
            if (gFieldPad->held & 0x80) {
                gFieldDisplay.width += 10.0f;
            }
            break;
        case 14:
            gDebugCameraCursorLine = 0x18;
            if (gFieldPad->held & 0x40) {
                gFieldDisplay.height -= 10.0f;
            }
            if (gFieldPad->held & 0x80) {
                gFieldDisplay.height += 10.0f;
            }
            break;
        case 15:
            gDebugCameraCursorLine = 0x19;
            if (gFieldPad->held & 0x40) {
                gFieldDisplay.unk10 -= 10.0f;
            }
            if (gFieldPad->held & 0x80) {
                gFieldDisplay.unk10 += 10.0f;
            }
            break;
        case 16:
            gDebugCameraCursorLine = 0x1A;
            if (gFieldPad->held & 0x40) {
                gFieldDisplay.unk14 -= 10.0f;
            }
            if (gFieldPad->held & 0x80) {
                gFieldDisplay.unk14 += 10.0f;
            }
            break;
        case 17:
            gDebugCameraCursorLine = 0x1B;
            if (gFieldPad->pressed & 0xC0) {
                gCamLimitsEnabled = (gCamLimitsEnabled & 0xFE) | (~gCamLimitsEnabled & 1);
            }
            break;
        default:
            gDebugCameraCursorLine = 0;
            break;
        }
    }
    njPrintC(0xA0002, STR_0023C160);
    njPrintC(gDebugCameraCursorLine | 0x10000, STR_0023C168);
    njPrint(0x20005, STR_0023C170, camera->ax, camera->ay, camera->az);
    njPrint(0x20006, STR_0023C198, camera->bx, camera->by, camera->bz);
    njPrint(0x20007, STR_0023C1C0, (camera->angx * 360.0) / 65536.0, (camera->angy * 360.0) / 65536.0,
            (camera->angz * 360.0) / 65536.0);
    njPrint(0x20008, STR_0023C1E0, gDebugCameraMode);
    switch (gDebugCameraMode) {
    case 0:
    case 1:
        njPrint(0x20009, STR_0023C1F0, (camera->angx * 360.0) / 65536.0);
        njPrint(0x2000A, STR_0023C208, (camera->angy * 360.0) / 65536.0);
        njPrint(0x2000B, STR_0023C220, (camera->angz * 360.0) / 65536.0);
        break;
    case 2:
        njPrint(0x20009, STR_0023C238, camera->bx);
        njPrint(0x2000A, STR_0023C208, camera->by);
        njPrint(0x2000B, STR_0023C220, camera->bz);
        break;
    case 3:
        njPrint(0x20009, STR_0023C250, camera->ax);
        njPrint(0x2000A, STR_0023C208, camera->ay);
        njPrint(0x2000B, STR_0023C220, camera->az);
        break;
    }
    njPrint(0x2000C, STR_0023C268, gDebugCameraFlagNames[(camera->flags >> 1) & 1]);
    njPrint(0x2000D, STR_0023C278, camera->rate);
    njPrint(0x2000E, STR_0023C288, gDebugOffOn[gCamTiltEnabled]);
    njPrint(0x2000F, STR_0023C298, (camera->fov * 360.0) / 65536.0);
    njPrint(0x20010, STR_0023C2A8, gFieldDisplay.dist);
    njPrint(0x20011, STR_0023C2C0, camera->scale);
    njPrint(0x20012, STR_0023C2D8, gDebugCameraZoomNames[gDebugCameraZoomMode]);
    njPrint(0x20014, STR_0023C2E8, fabsf(camera->nearZ));
    njPrint(0x20015, STR_0023C300, fabsf(camera->farZ));
    njPrintC(0x20016, STR_0023C318);
    njPrint(0x20017, STR_0023C320, gFieldDisplay.width);
    njPrint(0x20018, STR_0023C338, gFieldDisplay.height);
    njPrint(0x20019, STR_0023C350, gFieldDisplay.unk10, gFieldDisplay.unk14);
    njPrint(0x2001B, STR_0023C370, gDebugOffOn[gCamLimitsEnabled & 1]);
}
