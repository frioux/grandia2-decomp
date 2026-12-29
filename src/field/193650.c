#include "common.h"
#include "field_msg.h"

extern s32 gMsgSoundStep; /* step of the two-sound sequence */
extern u8 gMsgSoundWait;  /* waiting for a sound to load */
extern u16 gMsgSoundWaitHandle; /* handle waited on */

/* This file passes the sound number without narrowing it to the s16 the
   sound manager takes, so it saw other prototypes. */
s32 SndAllocWord(s32 sound) asm("SndAlloc");
void SndPlayWord(s32 handle, s32 sound) asm("SndPlay");

#define ACTIVE(i) (gChannels[i].handle != -1 && gChannels[i].sound != -1)

void MsgSoundState(void) {
    SdStatus status;
    SdStatus spare;
    s32 ended = 0;

    switch (gMsgSoundStep) {
    case 0:
        if (ACTIVE(0) || ACTIVE(1)) {
            if (ACTIVE(0)) {
                sdGetStatus(gChannels[0].handle, &status);
                ended = status.result == 10 || status.result == 11;
            }
            if (ACTIVE(1)) {
                sdGetStatus(gChannels[1].handle, &status);
                if (status.result == 10 || status.result == 11) {
                    ended = 1;
                }
            }
            if (ended == 1) {
                if (ACTIVE(0)) {
                    SndFree(gChannels[0].handle);
                }
                if (ACTIVE(1)) {
                    SndFree(gChannels[1].handle);
                }
                gMsgSoundStep++;
            }
        }
        break;
    case 1:
        if (ACTIVE(0)) {
            gChannels[0].handle = SndAllocWord(gChannels[0].sound);
        }
        gMsgSoundWait = 1;
        gMsgSoundWaitHandle = gChannels[0].handle;
        gMsgSoundStep++;
        break;
    case 2:
        if (gChannels[0].handle != -1) {
            sdGetStatus(gChannels[0].handle, &status);
            if (status.state == SD_LOADING) {
                break;
            }
            if (status.state == SD_READY) {
                SndPlayWord(gChannels[0].handle, gChannels[0].sound);
            }
        }
        gMsgSoundStep++;
    case 3:
        if (ACTIVE(1)) {
            gChannels[1].handle = SndAllocWord(gChannels[1].sound);
        }
        gMsgSoundWait = 1;
        gMsgSoundWaitHandle = gChannels[0].handle;
        gMsgSoundStep++;
        break;
    case 4:
        if (gChannels[1].handle != -1) {
            sdGetStatus(gChannels[1].handle, &status);
            if (status.state == SD_LOADING) {
                break;
            }
            if (status.state == SD_READY) {
                SndPlayWord(gChannels[1].handle, gChannels[1].sound);
            }
        }
        gMsgSoundStep = 0;
        break;
    }
}
