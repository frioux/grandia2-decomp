#include "common.h"
#include "field_msg.h"

extern SndManager gSndManager;
extern char D_00246750[];   /* error message buffer */
extern char D_0023FFD8[]; /* its format */
void func_00207828(s32 code, char *note);

/* Prepares `sound` on slot `handle`. */
s32 SndEmitterSetVolume(s32 handle, s32 sound) {
    struct {
        s32 handle;
        s32 sound;
        s32 unk8;
        s32 unkC;
    } request;
    s32 error;

    request.handle = handle;
    request.sound = sound;
    request.unk8 = 0;
    request.unkC = 0;
    error = sdPrepare(&request);
    if (error == 0) {
        SndSetVolume(handle, 0xFF, 0);
        gSndManager.slots[handle].used = 1;
        gSndManager.slots[handle].sound = sound;
        return handle;
    }
    sysSprintf(D_00246750, D_0023FFD8, sound);
    func_00207828(0x70000, D_00246750);
    return error;
}
