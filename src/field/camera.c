/*
 * The field camera: its scripts, following the party, the player's turning,
 * tilting and zooming, and the matrices it hands to the renderer.
 */

#include "common.h"
#include "field_parts.h"
#include "field_msg.h"
#include "slots.h"
#include "field_gph.h"
#include "field_camera.h"
#include "ninja.h"
#include "field_pad.h"
#include "field_chr.h"
#include "field_party.h"
#include "field_map.h"
#include "field_entrance.h"
#include "save_file.h"

#define RAD_TO_ANG(n) ((n) * 65536.0 / (2.0 * 3.141592))

/* what a distance mode sets */
typedef struct {
    f32 dist;
    f32 pitchLow;   /* degrees */
    f32 pitchHigh;
    f32 fov;
    u8 tilt;        /* 1: the player tilts it */
} CamPreset;

/* what njSetCamera takes: FieldCamera's fields from eye on */
typedef struct {
    NJS_VECTOR eye;
    NJS_VECTOR dir;
    s32 rest[10];
} CameraView;

/* a map's camera scripts */
typedef struct {
    s32 count;
    s32 offs[1];    /* from the table's start */
} CamScrTable;

/* the words of a camera script; the arguments follow */
enum {
    CAM_OP_NOP = 0x10001,
    CAM_OP_LOOK_AT = 0x10011,     /* x, y, z */
    CAM_OP_EYE = 0x10012,         /* x, y, z */
    CAM_OP_TURN = 0x10013,        /* pitch, yaw, roll */
    CAM_OP_LENS = 0x10014,        /* field of view, near, far */
    CAM_OP_ZOOM = 0x10015,
    CAM_OP_WAIT = 0x10021,        /* frames */
    CAM_OP_FLAG = 0x10022,        /* sets the event flag 0xF0 */
    CAM_OP_SHAKE = 0x10023,       /* x, y, z, speeds */
    CAM_OP_PAUSE = 0x10024,       /* until the event script goes on */
    CAM_OP_SHAKE_FLOAT = 0x10025, /* the same, the speeds not whole */
    /* the next ones move a value: from, to, frames, frames a step, curve */
    CAM_OP_MOVE_X = 0x10031,
    CAM_OP_MOVE_Y,
    CAM_OP_MOVE_Z,
    CAM_OP_MOVE_PITCH,
    CAM_OP_MOVE_YAW,
    CAM_OP_MOVE_ROLL,
    CAM_OP_MOVE_ZOOM,
    CAM_OP_MOVE_FOV = 0x10043,
    CAM_OP_EYE_SET = 0x10046,     /* the eye stays where the script puts it */
    CAM_OP_TILT = 0x10047,        /* lets the player tilt the camera */
    CAM_OP_YAW_ONLY = 0x10048,    /* the one yaw the camera is held at */
    CAM_OP_MOVE_EYE_X = 0x10051,
    CAM_OP_MOVE_EYE_Y,
    CAM_OP_MOVE_EYE_Z,
    CAM_OP_MOVE_DIST,
    CAM_OP_PATH = 0x10061,        /* path, x, y, z: the point follows it */
    CAM_OP_EYE_PATH,
    CAM_OP_STOP = 0x1FFFE,        /* leaves the camera as it is */
    CAM_OP_END = 0x1FFFF          /* gives it back to the player */
};

/* the camera script interpreter */
extern s32 gCamScrWait;          /* frames the script waits */
extern s32 gCamScrAbortScript[];
extern s32 gCamScrState16Script[];
extern s32 gCamScrState17Script[];
extern s32 *gCamScrPc;         /* the next script word */
extern s32 gCamScrFlags;          /* 1: skip to the end, 2: do not pause */
extern s8 gCamTiltEnabled;
extern CamScrInterp D_249078[3];  /* the point it looks at */
extern CamScrInterp D_2490F0[3];  /* its pitch, yaw and roll */
extern CamScrInterp D_249168;     /* the zoom */
extern CamScrInterp D_249190[3];  /* the eye */
extern CamScrInterp D_249208;     /* the field of view */
extern CamScrInterp D_249230;     /* the distance */
extern CamScrPath D_249258;       /* the path the point follows */
extern CamScrPath D_249278;       /* and the eye */
extern s16 FieldCamGetZoomMode(void);
extern s32 EvtFlagSetByType(s16, s16, s32);
extern s32 FldMoveCmdCameraShake(s32 *, f32, f32);
extern FldPath *fldPathTable;
extern s32 fldPathCount;
s32 MapPathBuild(FldPath *);
extern s32 gCamLockFlags;
extern NJS_SCREEN gCamDefaultScreen;
extern s32 gCamPitchLow;
extern f32 gCamEntryYawOffset;
extern s32 gFieldProgramArg;
extern CamPreset gCamZoomPresets[5];
extern s32 gCamPitchHigh;
extern s32 camScrState;
extern void EvtSystemFlagSet(s32, s32, s32);
extern f32 *PartyLeaderGetPosition(void);
extern f32 gCamTiltFrames;
extern f32 gCamTurnSpeed;
extern f32 gCamTurnTriggerR;
extern f32 gCamTurnTriggerL;
extern s32 gCamTiltMode;
extern s32 gCamMatrixStack;
extern f32 gCamLastLookAtX;
extern f32 gCamLastLookAtY;
extern f32 gCamLastLookAtZ;
extern NJS_MATRIX gCamYawMatrix;
extern NJS_VECTOR gCamForwardAxis;
extern NJS_VECTOR gCamForward;
extern CameraView gCamShakenView;
extern NJS_SCREEN gCamScaledScreen;
extern s32 DebugGetMode();
extern void DebugMoveLeaderHeight();
extern s32 gFieldInputLock;
extern s8 gCamLimitsEnabled;
extern s32 gCamScrStartId;
extern CamScrTable *camScrTable;
extern s32 ScriptFlagTestBit(s32, s32, s32);

f32 CamScrArgFloat(s32 word);
void CamScrSetMove(FieldCamera *camera, s32 axis, s32 value);
void CamScrSetPos(FieldCamera *camera, s32 axis, s32 value);
void CamScrSetTurn(FieldCamera *camera, s32 axis, s32 value);
void CamScrSetClip(FieldCamera *camera, s32 axis, s32 value);
void CamScrMoveInterpStart(CamScrInterp *tween, s32 axis, CamScrInterpCmd *cmd, FieldCamera *camera);
void CamScrTurnInterpStart(CamScrInterp *tween, s32 axis, CamScrInterpCmd *cmd, FieldCamera *camera);
void CamScrZoomInterpStart(CamScrInterp *tween, CamScrInterpCmd *cmd, FieldCamera *camera);
void CamScrPosInterpStart(CamScrInterp *tween, s32 axis, CamScrInterpCmd *cmd, FieldCamera *camera);
void CamScrPersInterpStart(CamScrInterp *out, CamScrInterpCmd *in, FieldCamera *camera);
void CamScrLengthInterpStart(CamScrInterp *tween, CamScrInterpCmd *cmd, FieldCamera *camera);
f32 CamScrInterpStep(CamScrInterp *tween);
void CamSetFov(FieldCamera *cam, f32 degrees);
void CamScrPathStart(CamScrPath *path, s16 id);
f32 CamAngleWrap180(f32 a);
void CamScrReset(FieldCamera *camera);
FieldCamera *CamGet(void);
void CamLockSet(s32 bit, s32 on);
f32 CamFovDistance(s32 fov);
void CamPadTurn(FieldPad *pad, FieldCamera *cam);
void CamPadTurnReset(void);
void CamApply(FieldCamera *camera);
s32 CamTiltModeGet(void);
void CamTiltModeSet(void);
void CamTiltModeClear(void);
void CamScrUpdate(void);
void CamScrApplyLimits(void);
f32 CamScrClampYaw(f32 angle);
f32 CamEdgeFade(void);

#define VEC_SUFFIX Cam
#include "field_vec_funcs.h"

#define OBJ_SUFFIX Cam
#include "field_obj_funcs.h"

static inline s32 TurnAngle(CamScrInterp *interp) {
    double full = 360.0;
    f32 degrees = CamScrInterpStep(interp);

    if (degrees >= full) {
        degrees -= full;
    } else if (degrees < 0.0f) {
        degrees += full;
    }
    return degrees * 65536.0 / 360.0;
}

static inline void SetPath(CamScrPath *path) {
    CamScrPathStart(path, ((s16 *) gCamScrPc)[2]);
    path->x = CamScrArgFloat(gCamScrPc[2]);
    path->y = CamScrArgFloat(gCamScrPc[3]);
    path->z = CamScrArgFloat(gCamScrPc[4]);
    gCamScrPc += 5;
}

u32 CamScrExec(u32 state, FieldCamera *camera, s32 *script) {
    u32 ret;
    s32 v;
    f32 f;

    ret = 2;
    switch (state) {
    case 1:
        gCamScrPc = script;
        CamScrReset(camera);
        break;
    case 0:
    case 3:
    case 4:
        return state;
    case 16:
        gCamScrPc = gCamScrState16Script;
        CamScrReset(camera);
        break;
    case 17:
        gCamScrPc = gCamScrState17Script;
        CamScrReset(camera);
        break;
    case 2:
    default:
        break;
    }

    if (gCamScrFlags & 1) {
        gCamScrWait = 0;
        gCamScrPc = gCamScrAbortScript;
    }

    while (gCamScrWait == 0) {
        if (*gCamScrPc == CAM_OP_END) {
            s16 kind = FieldCamGetZoomMode();
            s32 flags = FldCamConfigGet()->flags;

            if (flags & MAP_CAM_OWN) {
                if (flags & MAP_CAM_TILT) {
                    gCamTiltEnabled = 1;
                }
            } else if (kind != 1) {
                gCamTiltEnabled = 1;
            }
            CamLockSet(0, 0);
            ret = 0;
            CamLockSet(1, 0);
            gCamScrWait = 0;
            camera->flags |= CAM_SMOOTH;
            gCamScrFlags &= ~0xFF;
            break;
        } else if (*gCamScrPc == CAM_OP_STOP) {
            gCamScrWait = 0;
            ret = 0;
            gCamScrFlags &= ~0xFF;
            break;
        } else if (*gCamScrPc == CAM_OP_LOOK_AT) {
            CamScrSetMove(camera, 0, gCamScrPc[1]);
            CamScrSetMove(camera, 1, gCamScrPc[2]);
            CamScrSetMove(camera, 2, gCamScrPc[3]);
            gCamScrPc += 4;
        } else if (*gCamScrPc == CAM_OP_EYE) {
            CamScrSetPos(camera, 0, gCamScrPc[1]);
            CamScrSetPos(camera, 1, gCamScrPc[2]);
            CamScrSetPos(camera, 2, gCamScrPc[3]);
            gCamScrPc += 4;
        } else if (*gCamScrPc == CAM_OP_TURN) {
            CamScrSetTurn(camera, 0, gCamScrPc[1]);
            CamScrSetTurn(camera, 1, gCamScrPc[2]);
            CamScrSetTurn(camera, 2, gCamScrPc[3]);
            gCamScrPc += 4;
        } else if (*gCamScrPc == CAM_OP_LENS) {
            CamScrSetClip(camera, 0, gCamScrPc[1]);
            CamScrSetClip(camera, 1, gCamScrPc[2]);
            CamScrSetClip(camera, 2, gCamScrPc[3]);
            gCamScrPc += 4;
        } else if (*gCamScrPc == CAM_OP_ZOOM) {
            v = gCamScrPc[1];
            if (v == CAM_SCR_SAVESTART) {
                camera->zoom = D_248F98.zoom;
            } else if (v == CAM_SCR_SAVEMAP) {
                camera->zoom = D_249008.zoom;
            } else {
                camera->zoom = CamScrArgFloat(v);
            }
            gCamScrPc += 2;
        } else if (*gCamScrPc == CAM_OP_WAIT) {
            gCamScrWait = gCamScrPc[1];
            if (gCamScrWait < 0) {
                gCamScrWait = 0;
            }
            gCamScrPc += 2;
        } else if (*gCamScrPc == CAM_OP_FLAG) {
            EvtFlagSetByType(1, 0xF0, gCamScrPc[1]);
            gCamScrPc += 2;
        } else if (*gCamScrPc == CAM_OP_SHAKE) {
            FldMoveCmdCameraShake(gCamScrPc + 1, gCamScrPc[5], gCamScrPc[4]);
            gCamScrPc += 6;
        } else if (*gCamScrPc == CAM_OP_SHAKE_FLOAT) {
            FldMoveCmdCameraShake(gCamScrPc + 1, CamScrArgFloat(gCamScrPc[5]), CamScrArgFloat(gCamScrPc[4]));
            gCamScrPc += 6;
        } else if (*gCamScrPc == CAM_OP_PAUSE) {
            if (!(gCamScrFlags & 2)) {
                ret = state = 3;
            }
            gCamScrPc += 1;
            break;
        } else if (*gCamScrPc == CAM_OP_MOVE_FOV) {
            CamScrPersInterpStart(&D_249208, (CamScrInterpCmd *) gCamScrPc, camera);
            gCamScrPc += 6;
        } else if (*gCamScrPc == CAM_OP_MOVE_X) {
            CamScrMoveInterpStart(&D_249078[0], 0, (CamScrInterpCmd *) gCamScrPc, camera);
            gCamScrPc += 6;
        } else if (*gCamScrPc == CAM_OP_MOVE_Y) {
            CamScrMoveInterpStart(&D_249078[1], 1, (CamScrInterpCmd *) gCamScrPc, camera);
            gCamScrPc += 6;
        } else if (*gCamScrPc == CAM_OP_MOVE_Z) {
            CamScrMoveInterpStart(&D_249078[2], 2, (CamScrInterpCmd *) gCamScrPc, camera);
            gCamScrPc += 6;
        } else if (*gCamScrPc == CAM_OP_MOVE_PITCH) {
            CamScrTurnInterpStart(&D_2490F0[0], 0, (CamScrInterpCmd *) gCamScrPc, camera);
            gCamScrPc += 7;
        } else if (*gCamScrPc == CAM_OP_MOVE_YAW) {
            CamScrTurnInterpStart(&D_2490F0[1], 1, (CamScrInterpCmd *) gCamScrPc, camera);
            gCamScrPc += 7;
        } else if (*gCamScrPc == CAM_OP_MOVE_ROLL) {
            CamScrTurnInterpStart(&D_2490F0[2], 2, (CamScrInterpCmd *) gCamScrPc, camera);
            gCamScrPc += 7;
        } else if (*gCamScrPc == CAM_OP_MOVE_ZOOM) {
            CamScrZoomInterpStart(&D_249168, (CamScrInterpCmd *) gCamScrPc, camera);
            gCamScrPc += 6;
        } else if (*gCamScrPc == CAM_OP_MOVE_EYE_X) {
            CamScrPosInterpStart(&D_249190[0], 0, (CamScrInterpCmd *) gCamScrPc, camera);
            gCamScrPc += 6;
        } else if (*gCamScrPc == CAM_OP_MOVE_EYE_Y) {
            CamScrPosInterpStart(&D_249190[1], 1, (CamScrInterpCmd *) gCamScrPc, camera);
            gCamScrPc += 6;
        } else if (*gCamScrPc == CAM_OP_MOVE_EYE_Z) {
            CamScrPosInterpStart(&D_249190[2], 2, (CamScrInterpCmd *) gCamScrPc, camera);
            gCamScrPc += 6;
        } else if (*gCamScrPc == CAM_OP_MOVE_DIST) {
            CamScrLengthInterpStart(&D_249230, (CamScrInterpCmd *) gCamScrPc, camera);
            gCamScrPc += 6;
        } else if (*gCamScrPc == CAM_OP_PATH) {
            SetPath(&D_249258);
        } else if (*gCamScrPc == CAM_OP_EYE_PATH) {
            SetPath(&D_249278);
        } else if (*gCamScrPc == CAM_OP_EYE_SET) {
            if (gCamScrPc[1] == 0) {
                camera->flags &= ~CAM_EYE_SET;
            } else {
                camera->flags |= CAM_EYE_SET;
            }
            gCamScrPc += 2;
        } else if (*gCamScrPc == CAM_OP_TILT) {
            if (gCamScrPc[1] == 0) {
                gCamTiltEnabled = 0;
            } else {
                gCamTiltEnabled = 1;
            }
            gCamScrPc += 2;
        } else if (*gCamScrPc == CAM_OP_YAW_ONLY) {
            f32 yaw = CamScrArgFloat(gCamScrPc[1]);
            MapConfig *map = FldCamConfigGet();

            map->yawLimit[0] = yaw;
            map->yawLimit[1] = yaw;
            gCamScrPc += 2;
        } else if (*gCamScrPc == CAM_OP_NOP) {
            gCamScrPc += 1;
        } else {
            camera->flags = 0;
            ret = 4;
            gCamScrWait = 0;
            break;
        }
    }

    if (gCamScrWait > 0) {
        gCamScrWait--;
        if (D_249078[0].active) {
            camera->lookAt[0] = CamScrInterpStep(&D_249078[0]);
        }
        if (D_249078[1].active) {
            camera->lookAt[1] = CamScrInterpStep(&D_249078[1]);
        }
        if (D_249078[2].active) {
            camera->lookAt[2] = CamScrInterpStep(&D_249078[2]);
        }
        if (D_2490F0[0].active) {
            camera->pitch = TurnAngle(&D_2490F0[0]);
        }
        if (D_2490F0[1].active) {
            camera->yaw = TurnAngle(&D_2490F0[1]);
        }
        if (D_2490F0[2].active) {
            camera->roll = TurnAngle(&D_2490F0[2]);
        }
        if (D_249168.active) {
            camera->zoom = CamScrInterpStep(&D_249168);
        }
        if (D_249190[0].active) {
            camera->eye[0] = CamScrInterpStep(&D_249190[0]);
        }
        if (D_249190[1].active) {
            camera->eye[1] = CamScrInterpStep(&D_249190[1]);
        }
        if (D_249190[2].active) {
            camera->eye[2] = CamScrInterpStep(&D_249190[2]);
        }
        if (D_249208.active) {
            CamSetFov(camera, CamScrInterpStep(&D_249208));
        }
        if (D_249230.active) {
            camera->dist = CamScrInterpStep(&D_249230);
        }
        if (D_249258.active) {
            if (D_249258.type == 0) {
                camera->lookAt[0] = mapPathWork->small[D_249258.idx].x[D_249258.frame] + D_249258.x;
                camera->lookAt[1] = mapPathWork->small[D_249258.idx].y[D_249258.frame] + D_249258.y;
                camera->lookAt[2] = mapPathWork->small[D_249258.idx].z[D_249258.frame] + D_249258.z;
            } else {
                camera->lookAt[0] = mapPathWork->big[D_249258.idx].x[D_249258.frame] + D_249258.x;
                camera->lookAt[1] = mapPathWork->big[D_249258.idx].y[D_249258.frame] + D_249258.y;
                camera->lookAt[2] = mapPathWork->big[D_249258.idx].z[D_249258.frame] + D_249258.z;
            }
            if (++D_249258.frame >= D_249258.count) {
                D_249258.active = 0;
                if (D_249258.type == 0) {
                    mapPathWork->smallUsed[D_249258.idx] = 0;
                } else {
                    mapPathWork->bigUsed[D_249258.idx] = 0;
                }
            }
        }
        if (D_249278.active) {
            /* the type is the other path's, which looks unintended */
            if (D_249258.type == 0) {
                camera->eye[0] = mapPathWork->small[D_249278.idx].x[D_249278.frame] + D_249278.x;
                camera->eye[1] = mapPathWork->small[D_249278.idx].y[D_249278.frame] + D_249278.y;
                camera->eye[2] = mapPathWork->small[D_249278.idx].z[D_249278.frame] + D_249278.z;
            } else {
                camera->eye[0] = mapPathWork->big[D_249278.idx].x[D_249278.frame] + D_249278.x;
                camera->eye[1] = mapPathWork->big[D_249278.idx].y[D_249278.frame] + D_249278.y;
                camera->eye[2] = mapPathWork->big[D_249278.idx].z[D_249278.frame] + D_249278.z;
            }
            if (++D_249278.frame >= D_249278.count) {
                D_249278.active = 0;
                if (D_249278.type == 0) {
                    mapPathWork->smallUsed[D_249278.idx] = 0;
                } else {
                    mapPathWork->bigUsed[D_249278.idx] = 0;
                }
            }
        }
    }
    return ret;
}

f32 CamScrArgFloat(s32 word) {
    return (*(f32 *) &word);
}

void CamScrSetMove(FieldCamera *camera, s32 axis, s32 value) {
    f32 v = CamScrArgFloat(value);
    f32 pos[4];

    if (value == CAM_SCR_KEEP) {
        return;
    }
    if (value == CAM_SCR_PLAYER) {
        ObjGetPositionCam(PartyMemberGet(0)->model, pos);
        switch (axis) {
        case 0:
            camera->lookAt[0] = pos[0];
            break;
        case 1:
            camera->lookAt[1] = pos[1] + 180.0f;
            break;
        case 2:
            camera->lookAt[2] = pos[2];
            break;
        }
    } else {
        switch (axis) {
        case 0:
            camera->lookAt[0] = v;
            break;
        case 1:
            camera->lookAt[1] = v;
            break;
        case 2:
            camera->lookAt[2] = v;
            break;
        }
    }
}

void CamScrSetPos(FieldCamera *camera, s32 axis, s32 value) {
    f32 v;

    v = CamScrArgFloat(value);
    if (value != CAM_SCR_KEEP) {
        switch (axis) {
        case 0:
            camera->eye[0] = v;
            break;
        case 1:
            camera->eye[1] = v;
            break;
        case 2:
            camera->eye[2] = v;
            break;
        }
    }
}

void CamScrSetTurn(FieldCamera *camera, s32 axis, s32 value) {
    f32 v = CamScrArgFloat(value);

    if (value == CAM_SCR_KEEP2) {
        return;
    }
    if (value == CAM_SCR_SAVESTART) {
        switch (axis) {
        case 0:
            camera->pitch = D_248F98.pitch;
            break;
        case 1:
            camera->yaw = D_248F98.yaw;
            break;
        case 2:
            camera->roll = D_248F98.roll;
            break;
        }
    } else if (value == CAM_SCR_SAVEMAP) {
        switch (axis) {
        case 0:
            camera->pitch = D_249008.pitch;
            break;
        case 1:
            camera->yaw = D_249008.yaw;
            break;
        case 2:
            camera->roll = D_249008.roll;
            break;
        }
    } else {
        switch (axis) {
        case 0:
            camera->pitch = (v * 65536.0) / 360.0;
            break;
        case 1:
            camera->yaw = (v * 65536.0) / 360.0;
            break;
        case 2:
            camera->roll = (v * 65536.0) / 360.0;
            break;
        }
    }
}

void CamScrSetClip(FieldCamera *camera, s32 axis, s32 value) {
    f32 v = CamScrArgFloat(value);

    if (value == CAM_SCR_KEEP) {
        return;
    }
    if (value == CAM_SCR_SAVESTART) {
        switch (axis) {
        case 1:
            camera->clipNear = D_248F98.clipNear;
            break;
        case 2:
            camera->clipFar = D_248F98.clipFar;
            break;
        }
    } else if (value == CAM_SCR_SAVEMAP) {
        switch (axis) {
        case 1:
            camera->clipNear = D_249008.clipNear;
            break;
        case 2:
            camera->clipFar = D_249008.clipFar;
            break;
        }
    } else {
        switch (axis) {
        case 0:
            CamSetFov(camera, v);
            return;
        case 1:
            camera->clipNear = -v;
            break;
        case 2:
            camera->clipFar = -v;
            break;
        }
    }
}

/* Sets up one axis of a scripted move of the look-at point. */
void CamScrMoveInterpStart(CamScrInterp *tween, s32 axis, CamScrInterpCmd *cmd, FieldCamera *camera) {
    f32 other[3];

    if (cmd->from == CAM_SCR_KEEP) {
        switch (axis) {
        case 0:
            tween->start = camera->lookAt[0];
            break;
        case 1:
            tween->start = camera->lookAt[1];
            break;
        case 2:
            tween->start = camera->lookAt[2];
            break;
        }
    } else {
        tween->start = CamScrArgFloat(cmd->from);
    }
    if (cmd->to == CAM_SCR_PLAYER) {
        ObjGetPositionCam(PartyMemberGet(0)->model, other);
        switch (axis) {
        case 0:
            tween->end = other[0];
            break;
        case 1:
            tween->end = other[1] + 180.0;
            break;
        case 2:
            tween->end = other[2];
            break;
        }
    } else {
        tween->end = CamScrArgFloat(cmd->to);
    }
    tween->total = cmd->total;
    tween->period = cmd->period;
    tween->mode = cmd->mode;
    tween->active = 1;
    tween->delta = tween->end - tween->start;
    tween->timer = 1;
    tween->count = 0;
    tween->cur = 0.0f;
}

void CamScrTurnInterpStart(CamScrInterp *tween, s32 axis, CamScrInterpCmd *cmd, FieldCamera *camera) {
    f32 v;

    if (cmd->from == CAM_SCR_KEEP) {
        switch (axis) {
        case 0:
            tween->start = camera->pitch * 360.0 / 65536.0;
            break;
        case 1:
            tween->start = camera->yaw * 360.0 / 65536.0;
            v = tween->start;
            tween->start = CamAngleWrap180(v);
            break;
        case 2:
            tween->start = camera->roll * 360.0 / 65536.0;
            break;
        }
    } else {
        tween->start = CamScrArgFloat(cmd->from);
        if (axis == 1) {
            tween->start = CamAngleWrap180(tween->start);
        }
    }
    if (cmd->to == CAM_SCR_SAVESTART) {
        switch (axis) {
        case 0:
            tween->end = D_248F98.pitch * 360.0 / 65536.0;
            break;
        case 1:
            tween->end = D_248F98.yaw * 360.0 / 65536.0;
            break;
        case 2:
            tween->end = D_248F98.roll * 360.0 / 65536.0;
            break;
        }
    } else if (cmd->to == CAM_SCR_SAVEMAP) {
        switch (axis) {
        case 0:
            tween->end = D_249008.pitch * 360.0 / 65536.0;
            break;
        case 1:
            tween->end = D_249008.yaw * 360.0 / 65536.0;
            break;
        case 2:
            tween->end = D_249008.roll * 360.0 / 65536.0;
            break;
        }
    } else {
        v = CamScrArgFloat(cmd->to);
        tween->end = v;
        if (axis == 1) {
            tween->end = CamAngleWrap180(v);
        }
    }
    tween->total = cmd->total;
    tween->period = cmd->period;
    tween->mode = cmd->mode;
    switch (cmd->turnDir) {
    case 0:
        if (tween->start <= tween->end) {
            if (tween->end - tween->start > 180.0) {
                tween->end -= 360.0;
            }
        } else {
            if (tween->start - tween->end >= 180.0) {
                tween->end += 360.0;
            }
        }
        break;
    case 1:
        if (tween->start > tween->end) {
            tween->end += 360.0;
        }
        break;
    case 2:
        if (tween->start < tween->end) {
            tween->end -= 360.0;
        }
        break;
    }
    tween->cur = 0.0f;
    tween->delta = tween->end - tween->start;
    tween->active = 1;
    tween->count = 0;
    tween->timer = 1;
}

void CamScrZoomInterpStart(CamScrInterp *tween, CamScrInterpCmd *cmd, FieldCamera *camera) {
    if (cmd->from == CAM_SCR_KEEP) {
        tween->start = camera->zoom;
    } else {
        tween->start = CamScrArgFloat(cmd->from);
    }
    if (cmd->to == CAM_SCR_SAVESTART) {
        tween->end = D_248F98.zoom;
    } else if (cmd->to == CAM_SCR_SAVEMAP) {
        tween->end = D_249008.zoom;
    } else {
        tween->end = CamScrArgFloat(cmd->to);
    }
    tween->total = cmd->total;
    tween->period = cmd->period;
    tween->mode = cmd->mode;
    tween->active = 1;
    tween->delta = tween->end - tween->start;
    tween->timer = 1;
    tween->count = 0;
    tween->cur = 0.0f;
}

/* Sets up one axis of a scripted move of the eye. */
void CamScrPosInterpStart(CamScrInterp *tween, s32 axis, CamScrInterpCmd *cmd, FieldCamera *camera) {
    f32 other[3];

    if (cmd->from == CAM_SCR_KEEP) {
        switch (axis) {
        case 0:
            tween->start = camera->eye[0];
            break;
        case 1:
            tween->start = camera->eye[1];
            break;
        case 2:
            tween->start = camera->eye[2];
            break;
        }
    } else {
        tween->start = CamScrArgFloat(cmd->from);
    }
    if (cmd->to == CAM_SCR_PLAYER) {
        ObjGetPositionCam(PartyMemberGet(0)->model, other);
        switch (axis) {
        case 0:
            tween->end = other[0];
            break;
        case 1:
            tween->end = other[1] + 180.0;
            break;
        case 2:
            tween->end = other[2];
            break;
        }
    } else {
        tween->end = CamScrArgFloat(cmd->to);
    }
    tween->total = cmd->total;
    tween->period = cmd->period;
    tween->mode = cmd->mode;
    tween->active = 1;
    tween->delta = tween->end - tween->start;
    tween->timer = 1;
    tween->count = 0;
    tween->cur = 0.0f;
}

/* The start of a scripted change of the field of view, in degrees. */
void CamScrPersInterpStart(CamScrInterp *out, CamScrInterpCmd *in, FieldCamera *camera) {
    if (in->from == CAM_SCR_KEEP) {
        out->start = camera->fov * 360.0 / 65536.0;
    } else {
        out->start = CamScrArgFloat(in->from);
    }
    out->end = CamScrArgFloat(in->to);
    out->total = in->total;
    out->period = in->period;
    out->mode = in->mode;
    out->active = 1;
    out->delta = out->end - out->start;
    out->timer = 1;
    out->count = 0;
    out->cur = 0.0f;
}

void CamScrLengthInterpStart(CamScrInterp *tween, CamScrInterpCmd *cmd, FieldCamera *camera) {
    if (cmd->from == CAM_SCR_KEEP) {
        tween->start = camera->dist;
    } else {
        tween->start = CamScrArgFloat(cmd->from);
    }
    if (cmd->to == CAM_SCR_SAVESTART) {
        tween->end = D_248F98.dist;
    } else if (cmd->to == CAM_SCR_SAVEMAP) {
        tween->end = D_249008.dist;
    } else {
        tween->end = CamScrArgFloat(cmd->to);
    }
    tween->total = cmd->total;
    tween->period = cmd->period;
    tween->mode = cmd->mode;
    tween->active = 1;
    tween->delta = tween->end - tween->start;
    tween->timer = 1;
    tween->count = 0;
    tween->cur = 0.0f;
}

f32 CamScrInterpStep(CamScrInterp *tween) {
    f32 t;

    tween->count++;
    if (tween->count >= tween->total) {
        tween->active = 0;
        return tween->end;
    }
    tween->timer--;
    if (tween->timer <= 0) {
        t = (f32)tween->count / (f32)tween->total;
        tween->timer = tween->period;
        switch (tween->mode) {
        case 0:
            tween->cur = tween->delta * t;
            break;
        case 1:
            tween->cur = tween->delta * (f32)((-cosf(t * 3.141592) + 1.0f) * 0.5);
            break;
        case 2:
            t = -cosf(t * 1.570796) + 1.0f;
            tween->cur = tween->delta * t;
            break;
        case 3:
            tween->cur = tween->delta * sinf(t * 1.570796);
            break;
        }
    }
    return tween->cur + tween->start;
}

void CamSetFov(FieldCamera *cam, f32 degrees) {
    f32 value;
    s32 angle;
    f32 width;
    f32 distance;
    if (degrees < 5.0) {
        degrees = 5.0f;
    } else
        if (degrees > 140.0) {
        degrees = 140.0f;
    }
    angle = (degrees * 65536.0) / 360.0;
    width = gFieldDisplay.screen.w * 0.5f;
    distance = gFieldDisplay.screen.dist;
    value = cam->dist;
    width *= SLOT_AS_INT(njTan)(0x4000 - (angle >> 1));
    cam->fov = angle;
    value = (value / distance) * width;
    gFieldDisplay.screen.dist = width;
    cam->dist = value;
    SLOT_AS_INT(func_0025D020)(angle);
    SLOT_AS_INT(njSetCameraAngle)(cam->eye, angle);
}

void CamScrPathStart(CamScrPath *path, s16 id) {
    s32 i;
    s32 found;
    s32 r;

    found = -1;
    for (i = 0; i < fldPathCount; i++) {
        if (fldPathTable[i].id == id) {
            found = i;
            break;
        }
    }
    if (found < 0 || (r = MapPathBuild(&fldPathTable[found])) < 0) {
        path->active = 0;
        return;
    }
    if (r & 0x10000) {
        path->type = 1;
        r &= 0xFF;
        path->idx = r;
        path->count = mapPathWork->bigUsed[r];
    } else {
        path->type = 0;
        r &= 0xFF;
        path->idx = r;
        path->count = mapPathWork->smallUsed[r];
    }
    path->frame = 0;
    path->active = 1;
}

void CamScrSaveCamera(s32 which) {
    FieldCamera *dst;

    switch (which) {
    case 0:
        dst = &D_248F98;
        break;
    case 1:
        dst = &D_249008;
        break;
    default:
        return;
    }
    dst->lookAt[0] = camField.lookAt[0];
    dst->pitch = camField.pitch;
    dst->lookAt[1] = camField.lookAt[1];
    dst->yaw = camField.yaw;
    dst->lookAt[2] = camField.lookAt[2];
    dst->roll = camField.roll;
    dst->dist = camField.dist;
    dst->zoom = camField.zoom;
    dst->clipNear = camField.clipNear;
    dst->clipFar = camField.clipFar;
}

f32 CamAngleWrap180(f32 a) {
    if (a > 0.0f) {
        while (a > 180.0f) {
            a -= 360.0f;
        }
    } else {
        while (a < -180.0f) {
            a += 360.0f;
        }
    }
    return a;
}

void CamScrReset(FieldCamera *camera) {
    s32 i;

    CamScrSaveCamera(0);
    for (i = 0; i < 3; i++) {
        D_249078[i].active = 0;
        D_2490F0[i].active = 0;
        D_249190[i].active = 0;
        D_249168.active = 0;
        D_249208.active = 0;
        D_249230.active = 0;
        D_249258.active = 0;
        D_249278.active = 0;
    }
    CamLockSet(0, 1);
    CamLockSet(1, 1);
    camera->flags &= ~CAM_SMOOTH;
    gCamTiltEnabled = 0;
}

s32 CamLockGet(void) {
    return gCamLockFlags;
}

void CamFieldInit(void) {
    njInitCamera(camField.eye);
    camField.flags = CAM_SMOOTH;
    camField.eye[2] = 2400.0f;
    camField.pitch = gCamPitchLow;
    camField.zoom = 1.0f;
    camField.eye[0] = 0.0f;
    camField.eye[1] = 0.0f;
    camField.lookAt[0] = 0;
    camField.lookAt[1] = 0;
    camField.lookAt[2] = 0;
    camField.yaw = 0;
    camField.shake[0] = 0;
    camField.shake[1] = 0;
    camField.shake[2] = 0;
    gFieldDisplay.screen = gCamDefaultScreen;
    gFieldDisplay.screen.dist = CamFovDistance(camField.fov);
    njSetScreen(&gFieldDisplay.screen);
    njSetCameraDepth(camField.eye, -350.0f, -60000.0f);
    CamApply(&camField);
    gCamEntryYawOffset = 0;
}

/* sets the camera up for a map that has loaded, from its settings and its entrance */
void CamRoomInit(void) {
    MapConfig *map;
    FieldCamera *camera;
    void *view;
    SaveFile *args;
    s32 saved[3];
    u32 mode;
    EntryPoint *entrance;

    args = gFieldArgData;
    map = FldCamConfigGet();
    if (gFieldProgramArg & 1) {
        saved[0] = args->pitch;
        saved[1] = args->yaw;
        saved[2] = args->roll;
    }
    camera = CamGet();
    view = camera->eye;
    njInitCamera(view);
    mode = FieldCamGetZoomMode();
    if (mode < 5) {
        CamPreset *preset = &gCamZoomPresets[mode];

        camera->dist = preset->dist;
        gCamPitchLow = (preset->pitchLow * 65536.0) / 360.0;
        gCamPitchHigh = (preset->pitchHigh * 65536.0) / 360.0;
        njSetCameraAngle(view, (s32) ((preset->fov * 65536.0) / 360.0));
        gCamTiltEnabled = preset->tilt & 1;
    }
    camera->flags = CAM_SMOOTH;
    camera->eye[2] = 2400.0f;
    camera->pitch = gCamPitchLow;
    camera->zoom = 1.0f;
    camera->eye[0] = 0;
    camera->eye[1] = 0;
    camera->lookAt[0] = 0;
    camera->lookAt[1] = 0;
    camera->lookAt[2] = 0;
    camera->yaw = 0;
    gFieldDisplay.screen = gCamDefaultScreen;
    gFieldDisplay.screen.dist = CamFovDistance(camera->fov);
    if (map->flags & MAP_CAM_OWN) {
        gCamPitchLow = (map->camPitch * 65536.0) / 360.0;
        gCamPitchHigh = ((map->camPitch + 6.0f) * 65536.0) / 360.0;
        njSetCameraAngle(view, 0xE38);
        CamSetFov(camera, map->camFov);
        camera->pitch = gCamPitchLow;
        camera->yaw = (map->camYaw * 65536.0) / 360.0;
        camera->zoom = map->camZoom;
        if (map->flags & MAP_CAM_TILT) {
            gCamTiltEnabled = 1;
        } else {
            gCamTiltEnabled = 0;
        }
    } else {
        camera->yaw = ((gCamEntryYawOffset + map->yaw) * 65536.0) / 360.0;
    }
    njSetScreen(&gFieldDisplay.screen);
    njSetCameraDepth(view, -350.0f, -60000.0f);
    camera->shake[0] = 0;
    camera->shake[1] = 0;
    camera->shake[2] = 0;
    CamApply(camera);
    entrance = MapEntranceGetCurrent();
    if (entrance != NULL && !(entrance->flags & 1)) {
        camera->yaw = (entrance->camYaw * 65536.0) / 360.0;
    }
    if (gFieldProgramArg & 1) {
        camera->pitch = saved[0];
        camera->yaw = saved[1];
        camera->roll = saved[2];
    }
    CamScrApplyLimits();
    CamScrSaveCamera(1);
    camScrState = 0;
    EvtSystemFlagSet(0x18, 0, 0);
    EvtSystemFlagSet(0x18, 1, 0);
    gCamLockFlags = 0;
    CamPadTurnReset();
}

void CamPadTurnUpdate(void) {
    if (!(camField.flags & CAM_NO_PAD)) {
        CamPadTurn(gFieldPad, &camField);
    }
}

FieldCamera *CamGet(void) {
    return &camField;
}

void CamLockSet(s32 bit, s32 on) {
    if (on != 0) {
        gCamLockFlags |= 1 << bit;
    } else {
        gCamLockFlags &= ~(1 << bit);
    }
}

void CamFollowLeader(void) {
    FieldCamera *camera;
    f32 *pos;

    camera = CamGet();
    if (!(gCamLockFlags & 1)) {
        pos = PartyLeaderGetPosition();
        camera->lookAt[0] = pos[0];
        camera->lookAt[1] = pos[1] + 180.0f;
        camera->lookAt[2] = pos[2];
    }
}

f32 *CamGetEye(void) {
    return camField.eye;
}

f32 *func_00212E88(void) {
    return camField.dir;
}

void CamPadZoom(FieldPad *pad, FieldCamera *camera) {
    f32 dist;
    f32 dist2;
    s16 stick;

    if (pad->held & CAM_PAD_STICK) {
        stick = pad->stickX;
        if (stick >= 0x33) {
            dist = camera->dist;
            camera->dist = dist + (dist * 0.02f);
        }
        if (stick < -0x32) {
            dist2 = camera->dist;
            camera->dist = dist2 - (dist2 * 0.02f);
        }
    }
}

/* how far the screen is for a field of view */
f32 CamFovDistance(s32 fov) {
    f32 half = gFieldDisplay.screen.w * 0.5f;

    return half * njTan(0x4000 - (fov >> 1));
}

void CamPadTiltStart(FieldPad *pad, FieldCamera *camera) {
    if (CamTiltModeGet() != 1) {
        if (!(pad->off & 2)) {
            CamTiltModeSet();
        }
    }
}

void CamTiltFramesSet(f32 value) {
    gCamTiltFrames = value;
}

f32 CamTiltFramesGet(void) {
    return gCamTiltFrames;
}

/* a button's pressure, 0 to 1 */
f32 PadPressureRatio(u32 pressure) {
    return (f32) pressure / 255.0f;
}

void CamTurnSpeedSet(f32 value) {
    gCamTurnSpeed = value;
}

f32 CamTurnSpeedGet(void) {
    return gCamTurnSpeed;
}

void CamPadTurn(FieldPad *pad, FieldCamera *cam) {
    f32 angle;
    f32 limit;
    f32 speed;
    f32 t;
    f32 decay = 0.8f;
    angle = (cam->yaw * 360.0) / 65536.0;
    limit = CamEdgeFade();
    speed = gCamTurnSpeed * limit;
    if ((gCamTurnTriggerL * decay) > ((f32) pad->triggerL)) {
        t = PadPressureRatio((u32) gCamTurnTriggerL);
        angle += (t * t) * speed;
        gCamTurnTriggerL *= decay;
        if (gCamTurnTriggerL < 10.0f) {
            gCamTurnTriggerL = 0.0f;
        }
    } else
        if (pad->triggerL > 20) {
        t = PadPressureRatio(pad->triggerL - 20);
        angle += (t * t) * speed;
        gCamTurnTriggerL = pad->triggerL;
    }
    if (((f32) pad->triggerR) < (gCamTurnTriggerR * decay)) {
        t = PadPressureRatio((u32) gCamTurnTriggerR);
        angle -= (t * t) * speed;
        gCamTurnTriggerR *= decay;
        if (gCamTurnTriggerR < 10.0f) {
            gCamTurnTriggerR = 0.0f;
        }
    } else
        if (pad->triggerR > 20) {
        t = PadPressureRatio(pad->triggerR - 20);
        angle -= (t * t) * speed;
        gCamTurnTriggerR = pad->triggerR;
    }
    cam->yaw = (angle * 65536.0) / 360.0;
}

void CamPadTurnReset(void) {
    gCamTurnTriggerL = 0;
    gCamTurnTriggerR = 0;
}

void CamPadTilt(FieldPad *pad, FieldCamera *camera) {
    s32 v = camera->pitch;

    if (pad->held & CAM_PAD_STICK) {
        if (pad->stickY >= 0x33) {
            v += 0xB6;
        }
        if (pad->stickY < -0x32) {
            v -= 0xB6;
        }
    }
    if (v < -0x8000) {
        v = -0x8000;
    }
    if (v > 0x8000) {
        v = 0x8000;
    }
    camera->pitch = v;
}

void CamTiltStep(FieldPad *pad, FieldCamera *camera) {
    f32 rate = gCamTiltFrames;
    if (gCamTiltEnabled == 1) {
        s32 max = gCamPitchHigh;
        s32 min = gCamPitchLow;
        s32 mode = gCamTiltMode;
        s32 step = (max - min) / rate;
        s32 v = camera->pitch;
        s32 d;
        if (mode == 1) {
            d = max - v;
            v += (d > 0) * step;
            if (max < v) {
                v = max;
            }
        } else {
            d = v - min;
            if (d > 0) {
                v -= step;
            }
            if (v < min) {
                v = min;
            }
        }
        camera->pitch = v;
    }
}

void CamMatrixStackInit(void) {
    njInitMatrix(gCamMatrixStack, 0x80, 1);
}

/*
 * Places the camera from where it looks, or turns it to where it looks, and
 * sets it. gCamLastLookAtX to 08 is the point it looked at last.
 */
void CamApply(FieldCamera *camera) {
    CameraView *view = (CameraView *) camera->eye;
    NJS_SCREEN *screen;
    f32 x, y, z, dist;
    f32 dx, dy, dz, length, flat, inv, c, c2;
    NJS_MATRIX unused[2];
    s32 pitch, yaw;

    CamMatrixStackInit();
    gCamForwardAxis.x = 0.0f;
    gCamForwardAxis.y = 0.0f;
    gCamForwardAxis.z = 1.0f;
    (*(void (**)(NJS_MATRIX *)) njUnitMatrixSlot)(&gCamYawMatrix);
    (*(void (**)(NJS_MATRIX *, s32)) njRotateYSlot)(&gCamYawMatrix, camera->yaw);
    (*(void (**)(NJS_MATRIX *, NJS_VECTOR *, NJS_VECTOR *)) njCalcVectorSlot)(&gCamYawMatrix, &gCamForwardAxis,
                                                                              &gCamForward);
    x = camera->lookAt[0];
    y = camera->lookAt[1];
    z = camera->lookAt[2];
    dist = camera->dist;
    pitch = camera->pitch;
    if (camera->flags & CAM_SMOOTH) {
        double change;
        f32 lastX = gCamLastLookAtX; /* not used, but the disc's code has taken its address */
        f32 lastY = gCamLastLookAtY;
        f32 lastZ = gCamLastLookAtZ;
        change = lastY - y;
        if (change < 0)
            change = -change;
        length = change;
        if (length < 50.0f && length > 10.0f) {
            y = (gCamLastLookAtY + y) * 0.5f;
            x = (gCamLastLookAtX + x) * 0.5f;
            z = (gCamLastLookAtZ + z) * 0.5f;
            gCamLastLookAtY = y;
            gCamLastLookAtX = x;
            gCamLastLookAtZ = z;
        }
    }
    if (!(camera->flags & CAM_EYE_SET)) {
        view->eye.x = gCamForward.x * njCos(pitch & 0xFFFF) * dist + x;
        view->eye.y = njSin(pitch) * dist + y;
        view->eye.z = gCamForward.z * njCos(pitch) * dist + z;
    }
    if (!(camera->flags & CAM_DIR_SET)) {
        dx = x - view->eye.x;
        dy = y - view->eye.y;
        dz = z - view->eye.z;
        length = sqrtf(dx * dx + dy * dy + dz * dz);
        if (!(fabsf(length - camera->dist) < 0.01f)) {

            camera->dist = length;
        }
        inv = 1.0f / length;
        view->dir.x = dx * inv;
        view->dir.y = dy * inv;
        view->dir.z = dz * inv;
        if (fabsf(view->dir.y) < 0.99f) {
            flat = sqrtf(dx * dx + dz * dz);
            c = dz / flat;
            if (c > 1.0f) {
                c = 1.0f;
            }
            if (c < -1.0f) {
                c = -1.0f;
            }
            if (dx > 0.0f) {
                yaw = -(s32) RAD_TO_ANG(acosf(-c));
            } else {
                yaw = RAD_TO_ANG(acosf(-c));
            }
            if (abs(camera->yaw - yaw) >= 6) {
                camera->yaw = yaw;
            }
            c2 = flat * inv;
            if (c2 > 1.0f) {
                c2 = 1.0f;
            }
            if (c2 < -1.0f) {
                c2 = -1.0f;
            }
            if (dy >= 0.0f) {
                pitch = -(s32) RAD_TO_ANG(acosf(c2));
            } else {
                pitch = RAD_TO_ANG(acosf(c2));
            }
            if (abs(camera->pitch - pitch) >= 5) {
                camera->pitch = pitch;
            }
        }
    }
    gCamShakenView = *view;
    gCamShakenView.eye.x += camera->shake[0];
    gCamShakenView.eye.y += camera->shake[1];
    gCamShakenView.eye.z += camera->shake[2];
    (*(void (**)(CameraView *)) njSetCameraSlot)(&gCamShakenView);
    gCamDefaultScreen = gFieldDisplay.screen;
    njSetScreen(&gCamDefaultScreen);
    screen = &gFieldDisplay.zoomed;
    if (camera->flags & CAM_ASPECT) {
        njSetAspect(camera->zoom, camera->zoom * gFieldDisplay.aspect);
        gFieldDisplay.zoomed.dist = gFieldDisplay.screen.dist;
    } else {
        njSetAspect(1.0f, gFieldDisplay.aspect);
        gFieldDisplay.zoomed.dist = camera->zoom * gFieldDisplay.screen.dist;
    }
    screen->w = gCamDefaultScreen.w;
    screen->h = gCamDefaultScreen.h;
    screen->cx = gCamDefaultScreen.cx;
    screen->cy = gCamDefaultScreen.cy;
    njSetScreenDist(screen->dist);
    gCamLastLookAtX = x;
    gCamLastLookAtY = y;
    gCamLastLookAtZ = z;
    CamTiltModeClear();
    NO_TAIL_CALL();
}

void CamSetScreenScaled(NJS_SCREEN *src, f32 scale) {
    gCamScaledScreen = *src;
    camField.zoom = scale;
    gCamScaledScreen.w *= scale;
    njSetScreen(&gCamScaledScreen);
}

void CamZoomStep(FieldCamera *camera) {
    if (gCamTiltEnabled == 1) {
        f32 step = 0.3f / gCamTiltFrames;
        f32 low = 0.8f;
        f32 high = 1.0f;
        f32 zoom = camera->zoom;
        if (gCamTiltMode == 1) {
            zoom -= step;
            if (zoom < low) {
                zoom = low;
            }
        } else {
            zoom += step;
            if (high < zoom) {
                zoom = high;
            }
        }
        camera->zoom = zoom;
    }
}

s32 CamTiltModeGet(void) {
    return gCamTiltMode;
}

void CamTiltModeSet(void) {
    gCamTiltMode = 1;
}

void CamTiltModeClear(void) {
    gCamTiltMode = 0;
}

void CamPadUpdate(void) {
    FieldCamera *camera;

    camera = CamGet();
    CamPadTiltStart(gFieldPad, camera);
    CamPadZoom(gFieldPad, camera);
    CamPadTilt(gFieldPad, camera);
    DebugMoveLeaderHeight();
    if ((gFieldPad->held & CAM_PAD_STICK) && (DebugGetMode() == 0)) {
        CamPadTurnUpdate();
    }
}

void CamUpdate(void) {
    FieldCamera *cam = CamGet();

    do {
        if (gFieldInputLock & 2) {
            CamPadTurnReset();
            break;
        }
        if (!(gCamLockFlags & 2)) {
            CamPadTurnUpdate();
        }
    } while (0);
    CamTiltStep(gFieldPad, cam);
    CamZoomStep(cam);
    CamScrUpdate();
    if (gCamLimitsEnabled != 0 && !(gCamLockFlags & 2)) {
        CamScrApplyLimits();
    }
}

void CamScrStart(s32 script) {
    camScrState = 1;
    gCamScrStartId = script;
}

void CamScrSetTable(CamScrTable *table) {
    camScrTable = table;
}

/* the same from a second table, whose place the first word gives, in words */
u8 *CamScrTableEntry(s32 index) {
    s32 *base = (s32 *) camScrTable;
    s32 *table = base + base[0] + 1; /* a count, then offsets as in CamScrTable */
    s32 *entry;

    if (table[0] < index) {
        return NULL;
    }
    if (index < 0) {
        return NULL;
    }
    entry = &table[index];
    return (u8 *) base + entry[1];
}

/* the camera script of a number; NULL when there is none */
void *CamScrGet(s32 index) {
    CamScrTable *table = camScrTable;
    /* matching quirk: a copy of the pointer that the compiler does not see through;
     * a plain copy, an s32 or u8 pointer and an inline function lose it */
    CamScrTable *copy = (CamScrTable *) ((u8 *) table + index - index);

    if (table == NULL) {
        return NULL;
    }
    if (index >= table->count) {
        return NULL;
    }
    if (index < 0) {
        return NULL;
    }
    return (u8 *) table + copy->offs[index];
}

void CamScrUpdate(void) {
    switch (camScrState) {
    case 0:
        EvtSystemFlagSet(0x18, 0, 0);
        EvtSystemFlagSet(0x18, 1, 0);
        return;
    case 2:
        EvtSystemFlagSet(0x18, 1, 0);
        camScrState = CamScrExec(camScrState, &camField, 0);
        break;
    case 1:
        EvtSystemFlagSet(0x18, 0, 1);
        EvtSystemFlagSet(0x18, 1, 0);
        {
            void *script = CamScrGet(gCamScrStartId);

            camScrState = CamScrExec(camScrState, &camField, script);
        }
        break;
    case 3:
        if (ScriptFlagTestBit(0x18, 1, 0) != 0) {
            camScrState = 2;
            camScrState = CamScrExec(2, &camField, 0);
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

void CamScrApplyLimits(void) {
    f32 angle;
    MapConfig *map;

    if (camField.flags & CAM_NO_PAD) {
        return;
    }
    angle = camField.yaw * 360.0 / 65536.0;
    map = FldCamConfigGet();
    switch (FieldCamGetZoomMode()) {
    case 0:
    case 2:
    case 3:
        break;
    case 1:
        angle = map->yawLimit[0]; /* the one yaw there is */
        break;
    case 4:
        angle = CamScrClampYaw(angle);
        break;
    }
    if (map->flags & MAP_CAM_YAW_LIMIT) {
        angle = CamScrClampYaw(angle);
    }
    if (camScrState == 0) {
        camField.yaw = angle * 65536.0 / 360.0;
    }
}

f32 CamScrClampYaw(f32 angle) {
    MapConfig *map = FldCamConfigGet();

    if (map->yawLimit[0] > map->yawLimit[1]) {
        if (0.0f <= angle) {
            if (angle < map->yawLimit[0]) {
                angle = map->yawLimit[0];
            }
        } else if (map->yawLimit[1] < angle) {
            angle = map->yawLimit[1];
        }
    } else {
        if (angle < map->yawLimit[0]) {
            angle = map->yawLimit[0];
        } else if (map->yawLimit[1] < angle) {
            angle = map->yawLimit[1];
        }
    }
    if (angle < 0.0f) {
        angle += 360.0;
    }
    return angle;
}

/* how freely the player still turns the camera the way they are turning it: from 1 to 0
 * over the last 20 degrees before the map's limit */
f32 CamEdgeFade(void) {
    s32 mode;
    MapConfig *map;
    f32 angle;
    f32 edge;
    f32 over;

    mode = FieldCamGetZoomMode();
    map = FldCamConfigGet();
    angle = CamGet()->yaw * 360.0 / 65536.0;
    edge = 1.0f;
    if (mode != 4 && !(map->flags & MAP_CAM_YAW_LIMIT)) {
        return edge;
    }
    if (gFieldPad->triggerL > gFieldPad->triggerR) {
        if (map->yawLimit[1] < map->yawLimit[0] && angle >= 0.0f) {
            angle -= 360.0f;
        }
        if (angle < map->yawLimit[1]) {
            over = map->yawLimit[1] - angle;
            if (over < 20.0f) {
                edge = over / 20.0f;
            }
        }
    } else {
        if (map->yawLimit[1] < map->yawLimit[0] && angle < 0.0f) {
            angle += 360.0f;
        }
        if (angle > map->yawLimit[0]) {
            over = angle - map->yawLimit[0];
            if (over < 20.0f) {
                edge = over / 20.0f;
            }
        }
    }
    return edge;
}
