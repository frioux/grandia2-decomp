#include "common.h"
#include "ninja.h"
#include "slots.h"
#include "field_camera.h"

typedef struct {
    f32 dist;
    f32 width;
    f32 height;
    f32 centreX;
    f32 centreY;
} Screen;

typedef struct {
    f32 unk0;
    Screen base;
    Screen zoomed;
    f32 aspect;
} FieldScreen;

/* what njSetCamera takes: FieldCamera's fields from eye on */
typedef struct {
    NJS_VECTOR eye;
    NJS_VECTOR dir;
    s32 rest[10];
} CameraView;

extern FieldScreen gFieldDisplay;
extern Screen gCamDefaultScreen;
extern f32 gCamLastLookAtX;
extern f32 gCamLastLookAtY;
extern f32 gCamLastLookAtZ;
extern NJS_MATRIX D_002492B0;
extern NJS_VECTOR D_002492F0;
extern NJS_VECTOR D_00249300;
extern CameraView D_00249328;
extern void CamMatrixStackInit(void);
extern void CamTiltModeClear(void);

#define RAD_TO_ANG(n) ((n) * 65536.0 / (2.0 * 3.141592))

/*
 * Places the camera from where it looks, or turns it to where it looks, and
 * sets it. gCamLastLookAtX to 08 is the point it looked at last.
 */
void CamApply(FieldCamera *camera) {
    CameraView *view = (CameraView *) camera->eye;
    Screen *screen;
    f32 x, y, z, dist;
    f32 dx, dy, dz, length, flat, inv, c, c2;
    NJS_MATRIX unused[2];
    s32 pitch, yaw;

    CamMatrixStackInit();
    D_002492F0.x = 0.0f;
    D_002492F0.y = 0.0f;
    D_002492F0.z = 1.0f;
    (*(void (**)(NJS_MATRIX *)) njUnitMatrixSlot)(&D_002492B0);
    (*(void (**)(NJS_MATRIX *, s32)) njRotateYSlot)(&D_002492B0, camera->yaw);
    (*(void (**)(NJS_MATRIX *, NJS_VECTOR *, NJS_VECTOR *)) njCalcVectorSlot)(&D_002492B0, &D_002492F0,
                                                                              &D_00249300);
    x = camera->lookAt[0];
    y = camera->lookAt[1];
    z = camera->lookAt[2];
    dist = camera->dist;
    pitch = camera->pitch;
    if (camera->flags & 8) {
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
    if (!(camera->flags & 2)) {
        view->eye.x = D_00249300.x * njCos(pitch & 0xFFFF) * dist + x;
        view->eye.y = njSin(pitch) * dist + y;
        view->eye.z = D_00249300.z * njCos(pitch) * dist + z;
    }
    if (!(camera->flags & 4)) {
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
    D_00249328 = *view;
    D_00249328.eye.x += *(f32 *) &camera->unk60;
    D_00249328.eye.y += *(f32 *) &camera->unk64;
    D_00249328.eye.z += *(f32 *) &camera->unk68;
    (*(void (**)(CameraView *)) njSetCameraSlot)(&D_00249328);
    gCamDefaultScreen = gFieldDisplay.base;
    (*(void (**)(Screen *)) njSetScreenSlot)(&gCamDefaultScreen);
    screen = &gFieldDisplay.zoomed;
    if (camera->flags & 0x10) {
        njSetAspect(camera->zoom, camera->zoom * gFieldDisplay.aspect);
        gFieldDisplay.zoomed.dist = gFieldDisplay.base.dist;
    } else {
        njSetAspect(1.0f, gFieldDisplay.aspect);
        gFieldDisplay.zoomed.dist = camera->zoom * gFieldDisplay.base.dist;
    }
    screen->width = gCamDefaultScreen.width;
    screen->height = gCamDefaultScreen.height;
    screen->centreX = gCamDefaultScreen.centreX;
    screen->centreY = gCamDefaultScreen.centreY;
    (*(void (**)(f32)) njSetScreenDistSlot)(screen->dist);
    gCamLastLookAtX = x;
    gCamLastLookAtY = y;
    gCamLastLookAtZ = z;
    CamTiltModeClear();
    NO_TAIL_CALL();
}
