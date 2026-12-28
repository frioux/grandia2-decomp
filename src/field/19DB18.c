#include "common.h"
#include "field_msg.h"

/* The sound the field keeps running (number 0: none), its handle and volume. */
extern s32 D_002467DC;
extern s32 D_002467E0;
extern s32 D_002467E4;

extern char D_0023FFE0[];

s32 SndAssign(s32 handle, s32 sound);
void func_00207828(s32 code, char *note);

s32 SndResumeAmbient(void) {
    if (D_002467DC != 0) {
        SndAssign(D_002467E0, D_002467DC);
        SndSetVolume(D_002467E0, D_002467E4, 0);
    } else {
        return 0;
    }
}

/* Starts that sound once it has loaded and restarts it when it has ended;
 * 1 when there is nothing left to wait for. */
s32 SndAmbientTick(void) {
    SdStatus status;

    if (D_002467DC == 0) {
        return 1;
    }
    if (sdGetStatus(D_002467E0, &status) < 0) {
        func_00207828(0x70001, 0);
        return 1;
    }
    if (status.result == 10 || status.result == 11) {
        sdStop(D_002467E0);
        SndResumeAmbient();
        return 0;
    }
    if (status.state == SD_LOADING) {
        return 0;
    }
    if (status.state == SD_READY) {
        SndPlay(D_002467E0, D_002467DC);
        return 1;
    }
}

/* Starts `sound`, loaded on `handle`. */
s32 SndPlay(s32 handle, s32 sound) {
    struct {
        s32 handle;
        s32 sound;
        s32 unk8, unkC, unk10;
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
        func_00207828(0x70002, D_0023FFE0);
        return -1;
    }
    request.sound = sound;
    request.handle = handle;
    request.unk8 = 0;
    request.unkC = 0;
    request.unk10 = 0;
    error = sdPlay(&request);
    if (error == 0) {
        return 0;
    }
    sdStop(handle);
    func_00207828(0x70002, 0);
    return error;
}
