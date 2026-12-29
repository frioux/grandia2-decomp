#include "common.h"
#include "battle.h"

extern void CameraStart(s32, s32, BattleUnit *, void (*)(BattleCamera *, CameraShot *));

extern u8 D_00164F73;
extern u32 D_00161818; /* pad buttons pressed */

/* Changes the camera's view while the party chooses commands: one button goes
 * round the four views, two others round the party. */
void func_00126508(void) {
    if (!(D_00164F73 & 0x10)) {
        btlCameraShot.view = 0;
        if ((btlCameraShot.kind & 0xFFF) == 1) {
            CameraStart(1, 0x40, NULL, NULL);
        }
    } else {
        if (D_00161818 & 0x400) {
            btlCameraShot.view++;
            if (btlCameraShot.view >= 4) {
                btlCameraShot.view = 0;
            }
            if ((btlCameraShot.kind & 0xFFF) == 1) {
                CameraStart(1, 0x40, NULL, NULL);
                NO_TAIL_CALL();
            }
        } else if (btlCameraShot.view >= 2) {
            if (D_00161818 & 0x30000) {
                if (D_00161818 & 0x20000) {
                    do {
                        if (btlCameraShot.view_unit > 0) {
                            btlCameraShot.view_unit = btlCameraShot.view_unit - 1;
                        } else {
                            btlCameraShot.view_unit = 3;
                        }
                    } while (btlUnits[btlCameraShot.view_unit].state == 0);
                } else {
                    do {
                        if (btlCameraShot.view_unit < 3) {
                            btlCameraShot.view_unit++;
                        } else {
                            btlCameraShot.view_unit = 0;
                        }
                    } while (btlUnits[btlCameraShot.view_unit].state == 0);
                }
            }
        }
    }
}
