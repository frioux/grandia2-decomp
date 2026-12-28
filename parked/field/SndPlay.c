/* PARKED at score 20. */
#pragma nosched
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

static inline s32 handleIsBad(s32 handle) {
    s32 bad = handle < 0;

    if (handle >= 0x40) {
        bad++;
    }
    return bad;
}

static inline s32 handleIsBad2(s32 handle) {
    return handle < 0 || handle >= 0x40;
}

s32 SndPlay(s32 handle, s32 sound) {
    s32 request[5];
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
        /* score 20: with a 64-bit second argument the disc only differs in
         * the order of the two lui */
        ((void (*)(s32, s64))func_00207828)(0x70002, (s32)D_0023FFE0);
        return -1;
    }
    request[1] = sound;
    request[0] = handle;
    request[2] = 0;
    request[3] = 0;
    request[4] = 0;
    error = sdPlay(request);
    if (error == 0) {
        return 0;
    }
    sdStop(handle);
    func_00207828(0x70002, 0);
    return error;
}
