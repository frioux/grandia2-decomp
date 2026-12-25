#include "common.h"
#include "sd.h"
/* G: 8 */

extern s32 iopCommand(s32, s32, s32, s32);
extern s8 D_004018A9;

s32 sdPause(s32 pause) {
    if (pause == 1) {
        if (iopCommand(0x240, 0, 0, 0) == 0) {
            return -0xB;
        }
        D_004018A9 = pause;
    } else {
        if (iopCommand(0x241, 0, 0, 0) == 0) {
            return -0xB;
        }
        D_004018A9 = 0;
    }
    return 0;
}

typedef struct {
    f32 x, y, z;
} SdVector;

extern SdVector D_003F4C00; /* listener position */
extern SdVector D_003F4C10; /* listener direction */
extern s32 D_004018B0;      /* listener angle, in 1/256 turns */
extern u8 sdAngle(f32 x, f32 z);

s32 sdSetListener(SdVector *position, SdVector *direction) {
    D_003F4C00.x = position->x;
    D_003F4C00.y = position->y;
    D_003F4C00.z = position->z;
    D_003F4C10.x = direction->x;
    D_003F4C10.y = direction->y;
    D_003F4C10.z = direction->z;
    D_004018B0 = sdAngle(D_003F4C10.x, D_003F4C10.z);
    return 0;
}
