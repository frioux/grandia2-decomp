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

extern SdVector sndListenerPos;
extern s32 sndListenerAngle;
extern f32 sndDistanceScale;
extern u8 sdAngle(f32 x, f32 z);
extern s32 sdPlay(SdPlayRequest *request);

/* Plays a sound at a position: volume from the distance to the listener, pan
 * from the direction. */
s32 sdPlayAt(SdPlayAtRequest *request) {
    SdPlayRequest play;
    f32 x = request->position.x - sndListenerPos.x;
    f32 y = request->position.y - sndListenerPos.y;
    f32 z;

    play.handle = request->handle;
    play.sound = request->sound;
    z = request->position.z - sndListenerPos.z;
    play.volume = sqrtf(x * x + y * y + z * z) * sndDistanceScale * 0.00390625f;
    play.pan = (sdAngle(x, z) - sndListenerAngle) & 0xFF;
    return sdPlay(&play);
}
