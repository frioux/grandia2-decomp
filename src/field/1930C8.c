#include "common.h"
#include "field_msg.h"

#define BOX_CLOSE_STATE 0xA

/* Closes both boxes' frames. */
void MsgBoxesClose(void) {
    s32 i;

    for (i = 0; i < 2; i++) {
        if (gBoxes[i].kind != 0xFF) {
            gBoxes[i].flags = BOX_CLOSING | BOX_REMOVE;
        }
    }
}

void MsgBoxClose(u8 index) {
    gBoxes[index].flags = BOX_CLOSING | BOX_REMOVE;
}

/* Frees the slot the channel holds if it still has the channel's sound. */
static inline void channelStop(s32 channel) {
    SdStatus status; /* unused, but it is in the frame */
    SndSlot *slot;

    if (gChannels[channel].handle != -1) {
        slot = &func_0019C260()->slots[gChannels[channel].handle];
        if (slot->unk4 != 0 && slot->sound == gChannels[channel].sound) {
            SndFree(gChannels[channel].handle);
            gChannels[channel].handle = -1;
            gChannels[channel].sound = -1;
        }
    }
}

/* Stops what the channel is playing, then plays `sound` on it. */
void MsgPlayChannelSound(s32 channel, s16 sound, s32 volume) {
    channelStop(channel);
    gChannels[channel].handle = SndAlloc(sound);
    SndPlay(gChannels[channel].handle, sound);
    SndSetVolume(gChannels[channel].handle, volume, 0);
}

void MsgPlaySound(s16 sound) {
    s32 channel = MSG_SE_CHANNEL;

    channelStop(channel);
    gChannels[channel].handle = SndAlloc(sound);
    SndPlay(gChannels[channel].handle, sound);
}
