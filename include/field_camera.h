/* The field camera and the scripts that move it (src/field/2112B0.c to
 * 213D58.c). Angles held as integers count 0x10000 to the turn. */
#ifndef FIELD_CAMERA_H
#define FIELD_CAMERA_H

#include "common.h"
#include "field_mappath.h"
#include "field_pad.h"
#include "ninja.h"

/* From eye to lookAt it is the Ninja library's NJS_CAMERA, which the
 * njSetCamera calls take. */
typedef struct {
    u16 flags;          /* CAM_* */
    u16 pad2;
    f32 eye[3];
    f32 dir[3];
    s32 roll;
    s32 fov;
    f32 clipNear;
    f32 clipFar;
    u8 pad2C[0x18];
    f32 lookAt[3];
    f32 dist;
    s32 pitch;
    s32 yaw;
    f32 zoom;
    f32 shake[3];       /* added to the eye as it is set */
    u8 pad6C[4];
} FieldCamera;

#define CAM_NO_PAD    1    /* the pad does not turn it */
#define CAM_EYE_SET   2    /* the eye is given, not placed from the angles */
#define CAM_DIR_SET   4    /* so is its direction */
#define CAM_SMOOTH    8    /* goes half way to small changes of height */
#define CAM_ASPECT    0x10 /* zooms by the aspect, not the screen's distance */

/* how the picture is shown */
typedef struct {
    u32 mode;           /* the bits of the debug menu's display page */
    NJS_SCREEN screen;
    NJS_SCREEN zoomed;  /* the same, its distance times the camera's zoom */
    f32 aspect;
} FieldDisplay;

extern FieldDisplay gFieldDisplay;

/* a value moving from start to end over a number of frames */
typedef struct {
    f32 start;
    f32 end;
    s32 total;          /* frames */
    s32 period;         /* frames between changes */
    s32 mode;           /* the curve */
    f32 delta;          /* end - start */
    s32 active;
    s32 count;          /* frames so far */
    s32 timer;          /* frames until the next change */
    f32 cur;            /* distance covered */
} CamScrInterp;

/* the script words that describe an interpolation */
typedef struct {
    s32 op;
    s32 from;
    s32 to;
    s32 total;
    s32 period;
    s32 mode;
    s32 turnDir;        /* turns only, 0 the short way, 1 up, 2 down */
} CamScrInterpCmd;

/* in place of a value's float bits in a script */
#define CAM_SCR_KEEP 0x7FFFFFFF         /* leave as it is / start here */
#define CAM_SCR_KEEP2 0x7FFFFFFE        /* the same, in turn commands */
#define CAM_SCR_PLAYER 0x7FFFFFFD       /* the party leader's */
#define CAM_SCR_SAVESTART 0x7FFFFFFB    /* as saved when the script began */
#define CAM_SCR_SAVEMAP 0x7FFFFFFA      /* as saved on entering the room */

#define CAM_PAD_STICK 0x200             /* in held, the stick has moved */

/* the camera, and the two saved copies CamScrSaveCamera makes */
extern FieldCamera camField;
extern FieldCamera D_248F98;
extern FieldCamera D_249008;

extern f32 CamScrArgFloat(s32 bits);
extern f32 CamAngleWrap180(f32 degrees);
extern void CamSetFov(FieldCamera *camera, f32 degrees);
extern FieldCamera *CamGet(void);
extern f32 CamFovDistance(s32 fov);
extern void CamScrSaveCamera(s32 which);
extern void CamScrUpdate(void);
extern void CamScrReset(FieldCamera *camera);
extern void CamScrSetMove(FieldCamera *camera, s32 axis, s32 value);
extern void CamScrSetPos(FieldCamera *camera, s32 axis, s32 value);
extern void CamScrSetTurn(FieldCamera *camera, s32 axis, s32 value);
extern void CamScrSetClip(FieldCamera *camera, s32 axis, s32 value);
extern void CamScrMoveInterpStart(CamScrInterp *interp, s32 axis, CamScrInterpCmd *cmd, FieldCamera *camera);
extern void CamScrTurnInterpStart(CamScrInterp *interp, s32 axis, CamScrInterpCmd *cmd, FieldCamera *camera);
extern void CamScrPosInterpStart(CamScrInterp *interp, s32 axis, CamScrInterpCmd *cmd, FieldCamera *camera);
extern void CamScrZoomInterpStart(CamScrInterp *interp, CamScrInterpCmd *cmd, FieldCamera *camera);
extern void CamScrPersInterpStart(CamScrInterp *interp, CamScrInterpCmd *cmd, FieldCamera *camera);
extern void CamScrLengthInterpStart(CamScrInterp *interp, CamScrInterpCmd *cmd, FieldCamera *camera);
extern f32 CamScrInterpStep(CamScrInterp *interp);
extern void CamLockSet(s32 bit, s32 on);
extern void CamPadTurn(FieldPad *pad, FieldCamera *camera);
extern void CamPadTilt(FieldPad *pad, FieldCamera *camera);
extern void CamPadZoom(FieldPad *pad, FieldCamera *camera);
extern void CamPadTurnReset(void);
extern void CamTiltStep(FieldPad *pad, FieldCamera *camera);
extern void CamZoomStep(FieldCamera *camera);
extern s32 CamTiltModeGet(void);
extern void CamTiltModeSet(void);

extern MapPathWork *mapPathWork;

/* a camera point following one of them, x/y/z added */
typedef struct {
    s16 type;           /* 0 a short path, 1 a long one */
    s16 idx;
    s32 count;
    f32 x;
    f32 y;
    f32 z;
    s32 active;
    s16 frame;
} CamScrPath;

extern void CamScrPathStart(CamScrPath *path, s16 id);

#endif
