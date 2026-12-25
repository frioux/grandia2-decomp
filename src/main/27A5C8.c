#include "common.h"
/* G: 8 */

typedef struct {
    f32 x, y, z;
} SdVector;

typedef struct {
    s32 handle;
    s32 sound;
    SdVector position;
} SdPlayAtRequest;

typedef struct {
    s32 handle;
    s32 sound;
    s32 volume;
    s32 pan;
    s32 unk10[4];
} SdPlayRequest;

extern SdVector D_003F4C00;
extern s32 D_004018B0;
extern f32 D_004018B8;
extern u8 sdAngle(f32 x, f32 z);
extern f32 func_0027FF80(f32);
extern s32 sdPlay(SdPlayRequest *request);

/* Plays a sound at a position: volume from the distance to the listener, pan
 * from the direction. */
s32 sdPlayAt(SdPlayAtRequest *request) {
    SdPlayRequest play;
    f32 x = request->position.x - D_003F4C00.x;
    f32 y = request->position.y - D_003F4C00.y;
    f32 z;
    s32 handle;

    handle = request->handle;
    play.sound = request->sound;
    play.handle = handle;
    z = request->position.z - D_003F4C00.z;
    play.volume = sqrtf(x * x + y * y + z * z) * D_004018B8 * 0.00390625f;
    play.pan = (sdAngle(x, z) - D_004018B0) & 0xFF;
    return sdPlay(&play);
}
