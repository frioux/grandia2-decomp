#include "common.h"
#include "field_msg.h"

#define BOX_CLOSE_STATE 0xA

u8 *EvtScnrOpJump(u8 *script);
u8 *EvtScnrOpVar(u8 *script, s32 size);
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
u8 *MsgSkipLeadOps(u8 *script) {
    while ((*script >= 8 && *script <= 11) || *script == 3) {
        if (*script == 3) {
            script = EvtScnrOpJump(script + 1);
        } else if (*script == 8) {
            script = EvtScnrOpVar(script + 1, 0);
        } else if (*script == 9) {
            script = EvtScnrOpVar(script + 1, 1);
        } else if (*script == 10) {
            script = EvtScnrOpVar(script + 1, 2);
        } else if (*script == 11) {
            script = EvtScnrOpFlag(script + 1);
        }
    }
    return script;
}

u8 *EvtScnrFind(u16 id);

/* Copies a message's text to `out` and returns the number of characters. The
 * page's end code takes a length byte or two more in a `boxed` message. */
s32 MsgTextCopy(u16 id, char *out, s32 boxed) {
    s32 count = 0;
    s32 length;
    u8 *script;
    u8 *start;
    u8 c;

    start = EvtScnrFind(id);
    if (start != (u8 *)-1) {
        gWin.flags &= ~WIN_PAGE_DONE;
        script = MsgSkipLeadOps(start);
        c = *script;
        if (c < 3) {
            out[0] = 0;
            return 0;
        }
        start = script;
        length = 0;
        while (1) {
            /* the two arms are the same here; the donor tree's differ */
            if (boxed == 0) {
                if (c >= 0x20) {
                    count++;
                }
            } else {
                if (c >= 0x20) {
                    count++;
                }
            }
            script++;
            if (c == 0x17) {
                if (boxed == 0) {
                    if (*script++ == 0) {
                        break;
                    }
                } else {
                    if (*script == 0) {
                        break;
                    }
                    if (*script == 0x80) {
                        script += 2;
                    } else {
                        script++;
                    }
                }
            }
            c = *script;
            length++;
        }
        if (count > 0) {
            s32 n = length - 1;

            if (boxed == 0) {
                n = length - 2;
            }
            sysMemcpy(out, start + 4, n - 1);
            out[n - 1] = 0;
        } else {
            out[0] = 0;
        }
    } else {
        out[0] = 0;
    }
    return count;
}
