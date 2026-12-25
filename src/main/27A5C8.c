#include "common.h"
/* G: 8 */

typedef struct {
    f32 x;
    f32 y;
    f32 z;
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
extern u8 func_0027C090(f32 x, f32 z);
extern s32 sdPlay(SdPlayRequest *request);

s32 sdPlayAt(SdPlayAtRequest *request) {
    SdPlayRequest play;
    f32 x = request->position.x - D_003F4C00.x;
    f32 y = request->position.y - D_003F4C00.y;
    f32 z;

    play.handle = request->handle;
    play.sound = request->sound;
    z = request->position.z - D_003F4C00.z;
    play.volume = sqrtf(x * x + y * y + z * z) * D_004018B8 * 0.00390625f;
    play.pan = (func_0027C090(x, z) - D_004018B0) & 0xFF;
    return sdPlay(&play);
}
