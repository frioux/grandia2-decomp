#include "common.h"
#include "field_msg.h"

#define BOX_CLOSE_STATE 0xA

u8 *MsgCommandJump(u8 *script);
u8 *MsgVarCommand(u8 *script, s32 size);
u8 *EvtScnrOpFlag(u8 *script);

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
        slot = &SndGetManager()->slots[gChannels[channel].handle];
        if (slot->state != 0 && slot->sound == gChannels[channel].sound) {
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

/* Runs the variable, flag and jump codes before a message's text. */
u8 *MsgSkipPrelude(u8 *script) {
    while ((*script >= 8 && *script <= 11) || *script == 3) {
        if (*script == 3) {
            script = MsgCommandJump(script + 1);
        } else if (*script == 8) {
            script = MsgVarCommand(script + 1, 0);
        } else if (*script == 9) {
            script = MsgVarCommand(script + 1, 1);
        } else if (*script == 10) {
            script = MsgVarCommand(script + 1, 2);
        } else if (*script == 11) {
            script = EvtScnrOpFlag(script + 1);
        }
    }
    return script;
}
