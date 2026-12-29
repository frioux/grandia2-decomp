/* The debug menu's camera page. With BTL_CAMERA_FREE the menu is hidden and the
 * pad moves the camera. */
#include "common.h"
#include "slots.h"
#include "btl_dbg.h"
#include "btl_camera.h"
#include "btl_unit.h"
#include "btl_env.h"

extern s32 btlCameraViewLens;
extern void *btlCameraProc;

#define STICK_ANGLE ((s32)(atan2f(btlPads[1].stickY, btlPads[1].stickX) * 65536.0 / 6.283184))
#define STICK_LENGTH njSqrt(btlPads[1].stickY * btlPads[1].stickY + btlPads[1].stickX * btlPads[1].stickX)

void DbgBtlCameraPage(void) {
    s32 speed;
    f32 step;
    f32 s;
    f32 c;

    switch (btlCameraShot.kind & ~0xFFF) {
    case 0:
        btlDebugColumn[0] = 0;
        break;
    case 0x1000:
        btlDebugColumn[0] = 1;
        break;
    case 0x2000:
        btlDebugColumn[0] = 2;
        break;
    }
    speed = (btlFlags & BTL_WAIT_VBLANK) ? 2 : 1;
    if (btlPads[1].held & PAD_Y) {
        if (btlPads[1].held & PAD_TRIGGER_L) {
            btlCameraShot.pitch += speed << 7;
        } else if (btlPads[1].held & PAD_TRIGGER_R) {
            btlCameraShot.pitch -= speed << 7;
        }
        if (btlPads[1].held & PAD_LEFT) {
            btlCameraShot.roll += speed << 7;
        } else if (btlPads[1].held & PAD_RIGHT) {
            btlCameraShot.roll -= speed << 7;
        }
        if (btlPads[1].held & PAD_UP) {
            btlCameraShot.target.y += speed * 5.0f;
            btlCameraShot.eye.y += speed * 5.0f;
        } else if (btlPads[1].held & PAD_DOWN) {
            btlCameraShot.target.y -= speed * 5.0f;
            btlCameraShot.eye.y -= speed * 5.0f;
        }
        s = njSin(STICK_ANGLE - btlCameraShot.yaw);
        c = njCos(STICK_ANGLE - btlCameraShot.yaw);
        btlCameraShot.target.x -= STICK_LENGTH * speed * c * 0.0625f;
        btlCameraShot.target.z -= STICK_LENGTH * speed * s * 0.0625f;
        btlCameraShot.eye.x -= STICK_LENGTH * speed * c * 0.0625f;
        btlCameraShot.eye.z -= STICK_LENGTH * speed * s * 0.0625f;
    } else if (btlPads[1].held & PAD_A) {
        if (btlFlags & BTL_CAMERA_FREE) {
            if (btlPads[1].held & PAD_DOWN) {
                btlCameraShot.fov += speed << 7;
            } else if (btlPads[1].held & PAD_UP) {
                btlCameraShot.fov -= speed << 7;
            }
            btlCameraViewLens = btlCameraShot.fov;
            btlCameraShot.fovScale = BtlCamFovScale();
            njGenerateFogTable3(btlFogTable, btlFogNear * BtlCamFovScale(),
                                btlFogFar - btlCameraShot.distance +
                                    btlCameraShot.distance * BtlCamFovScale());
            btlFogPending = 1;
        }
    } else {
        if (btlPads[1].held & PAD_TRIGGER_L) {
            btlCameraShot.yaw += speed << 7;
        } else if (btlPads[1].held & PAD_TRIGGER_R) {
            btlCameraShot.yaw -= speed << 7;
        }
        if (btlFlags & BTL_CAMERA_FREE) {
            if (btlPads[1].held & PAD_DOWN) {
                btlCameraShot.distance += speed * 10.0f;
            } else if (btlPads[1].held & PAD_UP) {
                btlCameraShot.distance -= speed * 10.0f;
            }
        }
    }
    if (!(btlFlags & BTL_CAMERA_FREE)) {
        DBG_MOVE_CURSOR(12) else if (btlPads[1].pressed & (PAD_LEFT | PAD_RIGHT)) {
            DBG_STEP(step)
            switch (btlDebugCursor) {
            case 0:
                if (step < 0.0f) {
                    if (--btlDebugColumn[0] < 0) {
                        btlDebugColumn[0] = 2;
                    }
                } else {
                    if (++btlDebugColumn[0] >= 3) {
                        btlDebugColumn[0] = 0;
                    }
                }
                break;
            case 1:
                btlCameraShot.target.x += step * 10.0f;
                break;
            case 2:
                btlCameraShot.target.y += step * 10.0f;
                break;
            case 3:
                btlCameraShot.target.z += step * 10.0f;
                break;
            case 4:
                btlCameraShot.eye.x += step * 10.0f;
                break;
            case 5:
                btlCameraShot.eye.y += step * 10.0f;
                break;
            case 6:
                btlCameraShot.eye.z += step * 10.0f;
                break;
            case 7:
                btlCameraShot.pitch += step * 256.0f;
                break;
            case 8:
                btlCameraShot.yaw += step * 256.0f;
                break;
            case 9:
                btlCameraShot.roll += step * 256.0f;
                break;
            case 10:
                btlCameraShot.distance += step * 10.0f;
                break;
            case 11:
                btlCameraShot.fov += step * 256.0f;
                btlCameraViewLens = btlCameraShot.fov;
                btlCameraShot.fovScale = BtlCamFovScale();
                njGenerateFogTable3(btlFogTable, btlFogNear * BtlCamFovScale(),
                                    btlFogFar - btlCameraShot.distance +
                                        btlCameraShot.distance * BtlCamFovScale());
                btlFogPending = 1;
                break;
            }
        }
        njPrint(AT(1, 7), STR_00167A60);
        if (btlDebugCursor < 7) {
            DbgBtlPrintCursor(2, btlDebugCursor + 9);
        } else {
            DbgBtlPrintCursor(22, btlDebugCursor + 3);
        }
        if (btlDebugColumn[0] == 1) {
            njPrint(AT(3, 9), STR_00167A70);
            njPrintColor(0xFF808080);
        } else {
            njPrintColor(0xFFC0C0C0);
        }
        njPrint(AT(3, 10), STR_00167A80, btlCameraShot.target.x);
        njPrint(AT(3, 11), STR_00167A90, btlCameraShot.target.y);
        njPrint(AT(3, 12), STR_00167AA0, btlCameraShot.target.z);
        if (btlDebugColumn[0] == 0) {
            njPrint(AT(3, 9), STR_00167AB0);
            njPrintColor(0xFF808080);
        } else {
            njPrintColor(0xFFC0C0C0);
        }
        njPrint(AT(3, 13), STR_00167AC0, btlCameraShot.eye.x);
        njPrint(AT(3, 14), STR_00167A90, btlCameraShot.eye.y);
        njPrint(AT(3, 15), STR_00167AA0, btlCameraShot.eye.z);
        if (btlDebugColumn[0] == 2) {
            njPrint(AT(3, 9), STR_00167AD0);
            njPrintColor(0xFF808080);
        } else {
            njPrintColor(0xFFC0C0C0);
        }
        njPrint(AT(23, 10), STR_00167AE0, btlCameraShot.pitch & 0xFFFFF);
        njPrint(AT(23, 11), STR_00167AF0, btlCameraShot.yaw & 0xFFFFF);
        njPrint(AT(23, 13), STR_00167B00, btlCameraShot.distance);
        njPrintColor(0xFFC0C0C0);
        njPrint(AT(23, 12), STR_00167B10, btlCameraShot.roll & 0xFFFFF);
        njPrint(AT(23, 14), STR_00167B20, btlCameraShot.fov);
        if (btlCameraProc == BtlCamProcMotion) {
            njPrint(AT(3, 16), STR_00167B30);
            njPrint(AT(3, 17), STR_00167B40, (*(f32 **)0x1020A4)[0], (*(f32 **)0x1020A4)[1],
                    (*(f32 **)0x1020A4)[2]);
        }
    }
    switch (btlDebugColumn[0]) {
    case 0:
        btlCameraShot.kind = btlCameraShot.kind & 0xFFF;
        break;
    case 1:
        btlCameraShot.kind = (btlCameraShot.kind & 0xFFF) | 0x1000;
        break;
    case 2:
        btlCameraShot.kind = (btlCameraShot.kind & 0xFFF) | 0x2000;
        break;
    }
}
