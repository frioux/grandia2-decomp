#include "common.h"
#include "field_camera.h"

typedef struct CamScrTable {
    s32 count;
    s32 offs[1];
} CamScrTable;
extern CamScrTable *camScrTable;
void *CamScrGet(s32 arg0) {
    CamScrTable *t = camScrTable;

    CamScrTable *q = (CamScrTable *)((u8 *)t + arg0 - arg0);

    if (t == ((void *)0)) {
        return ((void *)0);
    }
    if (arg0 >= t->count) {
        return ((void *)0);
    }
    if (arg0 < 0) {
        return ((void *)0);
    }
    return (u8 *)t + q->offs[arg0];
}

extern s32 camScrState;
extern s32 gCamScrStartId;
extern void EvtSystemFlagSet(s32, s32, s32);
extern s32 ScriptFlagTestBit(s32, s32, s32);
extern void *CamScrGet(s32);
extern s32 CamScrExec(s32, u8 *, void *);

void CamScrUpdate(void) {
    switch (camScrState) {
    case 0:
        EvtSystemFlagSet(0x18, 0, 0);
        EvtSystemFlagSet(0x18, 1, 0);
        return;
    case 2:
        EvtSystemFlagSet(0x18, 1, 0);
        camScrState = CamScrExec(camScrState, (u8 *)&camField, 0);
        break;
    case 1:
        EvtSystemFlagSet(0x18, 0, 1);
        EvtSystemFlagSet(0x18, 1, 0);
        {
            void *script = CamScrGet(gCamScrStartId);

            camScrState = CamScrExec(camScrState, (u8 *)&camField, script);
        }
        break;
    case 3:
        if (ScriptFlagTestBit(0x18, 1, 0) != 0) {
            camScrState = 2;
            camScrState = CamScrExec(2, (u8 *)&camField, 0);
        }
        break;
    case 4:
        camScrState = 0;
        return;
    }
    switch (camScrState) {
    case 0:
        EvtSystemFlagSet(0x18, 0, 0);
        return;
    case 2:
        EvtSystemFlagSet(0x18, 1, 0);
        return;
    case 3:
        EvtSystemFlagSet(0x18, 1, 1);
        return;
    case 4:
        camScrState = 0;
        break;
    }
}


s32 CamScrStateGet(void) {
    return camScrState;
}

typedef struct {
    s32 unk0;
    s32 flags;
    u8 pad8[8];
    f32 angle;
} S214050;

extern S214050 *FldCamConfigGet(void);
extern s32 FieldCamGetZoomMode(void);
extern f32 CamScrClampYaw(f32);

void CamScrApplyLimits(void) {
    f32 angle;
    S214050 *limits;

    if (camField.flags & 1) {
        return;
    }
    angle = camField.yaw * 360.0 / 65536.0;
    limits = FldCamConfigGet();
    switch (FieldCamGetZoomMode()) {
    case 0:
    case 2:
    case 3:
        break;
    case 1:
        angle = limits->angle;
        break;
    case 4:
        angle = CamScrClampYaw(angle);
        break;
    }
    if (limits->flags & 0x10) {
        angle = CamScrClampYaw(angle);
    }
    if (camScrState == 0) {
        camField.yaw = angle * 65536.0 / 360.0;
    }
}
