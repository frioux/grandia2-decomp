#include "common.h"
#include "field_msg.h"
#include "slots.h"

extern SndManager gSndManager;
extern char gSndPlayErrorText[];
extern f32 gCamDistance;
extern f32 gSndDepthScale;

s32 SndLimitGet(s32 type);
void NoteLogAdd(s32 code, char *note);
void MtxTransformFull(f32 *out, f32 *in);

#define sdPlayAtRequest ((s32 (*)(void *))*(s32 *)sdPlayAt_3Slot)

typedef struct {
    f32 x, y, z, w;
} SndVector;

s32 SndPlayAt(s32 handle, s32 sound, f32 *position) {
    struct {
        s32 handle;
        s32 sound;
        f32 x, y, z;
    } request;
    SndVector v;
    f32 base;
    s32 error;
    s32 bad;

    bad = 0;
    if (handle < 0) {
        bad++;
    }
    if (handle >= 0x40) {
        bad++;
    }
    if (bad) {
        NoteLogAdd(0x70002, gSndPlayErrorText);
        return -1;
    }
    {
        f32 z = position[2];
        f32 y = position[1];
        f32 x = position[0];
        v.w = 1.0f;
        base = gCamDistance;
        v.x = x;
        v.y = y;
        v.z = z;
    }
    MtxTransformFull((f32 *)&v, (f32 *)&v);
    request.x = v.x;
    request.y = -v.y;
    request.z = v.z - base * (1.0f - gSndDepthScale);
    request.sound = sound;
    request.handle = handle;
    error = sdPlayAtRequest(&request);
    if (error == 0) {
        return 0;
    }
    (*(s32 (**)(s32))sdStopSlot)(handle);
    if (error == -8) {
        return 0;
    }
    NoteLogAdd(0x70002, 0);
    return error;
}

