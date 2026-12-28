#include "common.h"
#include "sd.h"
/* G: 8 */

extern s32 iopCommand(s32, s32, s32, s32);
extern s8 sndPaused;

s32 sdPause(s32 pause) {
    if (pause == 1) {
        if (iopCommand(0x240, 0, 0, 0) == 0) {
            return -0xB;
        }
        sndPaused = pause;
    } else {
        if (iopCommand(0x241, 0, 0, 0) == 0) {
            return -0xB;
        }
        sndPaused = 0;
    }
    return 0;
}

typedef struct {
    f32 x, y, z;
} SdVector;

extern SdVector sndListenerPos; /* listener position */
extern SdVector sndListenerDir; /* listener direction */
extern s32 sndListenerAngle;      /* listener angle, in 1/256 turns */
extern u8 sdAngle(f32 x, f32 z);

s32 sdSetListener(SdVector *position, SdVector *direction) {
    sndListenerPos.x = position->x;
    sndListenerPos.y = position->y;
    sndListenerPos.z = position->z;
    sndListenerDir.x = direction->x;
    sndListenerDir.y = direction->y;
    sndListenerDir.z = direction->z;
    sndListenerAngle = sdAngle(sndListenerDir.x, sndListenerDir.z);
    return 0;
}
