/* PARKED at score 220: the disc stores sound and handle before it loads v.x
 * and multiplies; ours does both a few slots later, with other FPU registers. */
#include "common.h"
#include "field_msg.h"

extern SndManager D_00237238;
extern char D_0023FFE0[];
extern f32 D_00239E08;
extern f32 D_0023722C;

s32 func_0019C5A0(s32 type);
void func_00207828(s32 code, char *note);
void func_002148A8(f32 *out, f32 *in);

#define sdPlayRequest (*(s32 (**)(void *))0x102238)
#define sdPlayAtRequest (*(s32 (**)(void *))0x10223C)
#define sdSetVolume (*(s32 (**)(void *))0x10221C)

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
        func_00207828(0x70002, D_0023FFE0);
        return -1;
    }
    {
        f32 z = position[2];
        f32 y = position[1];
        f32 x = position[0];
        v.w = 1.0f;
        base = D_00239E08;
        v.x = x;
        v.y = y;
        v.z = z;
    }
    func_002148A8((f32 *)&v, (f32 *)&v);
    request.x = v.x;
    request.y = -v.y;
    request.z = v.z - base * (1.0f - D_0023722C);
    request.sound = sound;
    request.handle = handle;
    error = sdPlayAtRequest(&request);
    if (error == 0) {
        return 0;
    }
    (*(s32 (**)(s32))0x102240)(handle);
    if (error == -8) {
        return 0;
    }
    func_00207828(0x70002, 0);
    return error;
}

