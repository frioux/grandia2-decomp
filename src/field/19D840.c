#include "common.h"
#include "field_msg.h"

extern SndManager gSndManager;
extern char gSndErrorText[];   /* error message buffer */
extern char gSndErrorFormat[]; /* its format */
void NoteLogAdd(s32 code, char *note);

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
    sysSprintf(gSndErrorText, gSndErrorFormat, sound);
    NoteLogAdd(0x70000, gSndErrorText);
    return error;
}
