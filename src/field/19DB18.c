#include "common.h"
#include "field_msg.h"

/* The sound the field keeps running (number 0: none), its handle and volume. */
extern s32 gSndAmbientNumber;
extern s32 gSndAmbientHandle;
extern s32 gSndAmbientVolume;

extern char gSndPlayErrorText[];

s32 SndAssign(s32 handle, s32 sound);
void NoteLogAdd(s32 code, char *note);

/* loads the ambient sound again after it was stopped */
s32 SndResumeAmbient(void) {
    if (gSndAmbientNumber != 0) {
        SndAssign(gSndAmbientHandle, gSndAmbientNumber);
        SndSetVolume(gSndAmbientHandle, gSndAmbientVolume, 0);
    } else {
        return 0;
    }
}

/* Starts that sound once it has loaded and restarts it when it has ended;
 * 1 when there is nothing left to wait for. */
s32 SndAmbientTick(void) {
    SdStatus status;

    if (gSndAmbientNumber == 0) {
        return 1;
    }
    if (sdGetStatus(gSndAmbientHandle, &status) < 0) {
        NoteLogAdd(0x70001, 0);
        return 1;
    }
    if (status.result == 10 || status.result == 11) {
        sdStop(gSndAmbientHandle);
        SndResumeAmbient();
        return 0;
    }
    if (status.state == SD_LOADING) {
        return 0;
    }
    if (status.state == SD_READY) {
        SndPlay(gSndAmbientHandle, gSndAmbientNumber);
        return 1;
    }
}

/* Starts `sound`, loaded on `handle`. */
s32 SndPlay(s32 handle, s32 sound) {
    struct {
        s32 handle;
        s32 sound;
        s32 volume, pan, unk10;
    } request;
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
    request.sound = sound;
    request.handle = handle;
    request.volume = 0;
    request.pan = 0;
    request.unk10 = 0;
    error = sdPlayFn(&request);
    if (error == 0) {
        return 0;
    }
    sdStopFn(handle);
    NoteLogAdd(0x70002, 0);
    return error;
}
