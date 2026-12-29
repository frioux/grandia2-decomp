#include "common.h"
#include "battle.h"
#include "btl_actor.h"

extern void CameraStart(s32, s32, Actor *, void (*)(BattleCamera *, CameraShot *));

extern u8 btlOptionFlags;
extern u32 btlPadPressed; /* pad buttons pressed */

/* Changes the camera's view while the party chooses commands: one button goes
 * round the four views, two others round the party. */
void BtlCamViewInput(void) {
    if (!(btlOptionFlags & 0x10)) {
        btlCameraShot.view = 0;
        if ((btlCameraShot.kind & 0xFFF) == 1) {
            CameraStart(1, 0x40, NULL, NULL);
        }
    } else {
        if (btlPadPressed & 0x400) {
            btlCameraShot.view++;
            if (btlCameraShot.view >= 4) {
                btlCameraShot.view = 0;
            }
            if ((btlCameraShot.kind & 0xFFF) == 1) {
                CameraStart(1, 0x40, NULL, NULL);
                NO_TAIL_CALL();
            }
        } else if (btlCameraShot.view >= 2) {
            if (btlPadPressed & 0x30000) {
                if (btlPadPressed & 0x20000) {
                    do {
                        if (btlCameraShot.view_unit > 0) {
                            btlCameraShot.view_unit = btlCameraShot.view_unit - 1;
                        } else {
                            btlCameraShot.view_unit = 3;
                        }
                    } while (btlUnits[btlCameraShot.view_unit].life == 0);
                } else {
                    do {
                        if (btlCameraShot.view_unit < 3) {
                            btlCameraShot.view_unit++;
                        } else {
                            btlCameraShot.view_unit = 0;
                        }
                    } while (btlUnits[btlCameraShot.view_unit].life == 0);
                }
            }
        }
    }
}
