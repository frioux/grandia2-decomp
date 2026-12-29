/*
 * Message boxes: setting up, closing, their sounds, and the update of an open
 * box.
 */
#include "common.h"
#include "field_msg.h"
#include "field_text.h"

#define BOX_CLOSE_STATE 0xA
#define ACTIVE(i) (gChannels[i].handle != -1 && gChannels[i].sound != -1)

/* Which frame a box kind uses and where it goes. */
typedef struct {
    u8 box;
    u8 left, top, right, bottom;
} BoxPlace;

typedef struct {
    BoxPlace kind[7];
} BoxPlaces;

extern u8 gMsgBoxKind; /* kind of the open box */
extern u8 gMsgFastForward; /* fast-forwarding */
extern BoxPlaces gMsgBoxPlaces;
extern s32 gMsgSoundStep; /* step of the two-sound sequence */
extern u8 gMsgSoundWait;  /* waiting for a sound to load */
extern u16 gMsgSoundWaitHandle; /* handle waited on */
extern u8 *gMsgCursor; /* command or character being read */
extern u8 gMsgTextPage;
extern u16 gTextFlags;
extern u8 gTextTexList[];

void MsgPortraitsInit(void);
void EvtMsgTileFramePlain(u8 left, u8 top, u8 right, u8 bottom);
void EvtMsgTileRectClear(s32 left, s32 top, s32 right, s32 bottom);
void EvtMsgTileFrame(u8 left, u8 top, u8 right, u8 bottom);
u8 *EvtScnrOpJump(u8 *script);
u8 *EvtScnrOpVar(u8 *script, s32 size);
u8 *EvtScnrOpFlag(u8 *script);
u8 *EvtScnrFind(u16 id);
/* This file passes the sound number without narrowing it to the s16 the
   sound manager takes, so it saw other prototypes. */
s32 SndAllocWord(s32 sound) asm("SndAlloc");
void SndPlayWord(s32 handle, s32 sound) asm("SndPlay");
void MsgLayout(void);
void TextDrawChar(TextRender *render);

void MsgWinTilesUpdate(void);
u8 *MsgSkipLeadOps(u8 *script);

void MsgBoxesInit(void) {
    s32 i;
    u8 kind = 0xFF;

    for (i = 1; i >= 0; i--) {
        gBoxes[i].kind = kind;
    }
}

void MsgWinUpdate(void) {
    s32 unused[2];
    s32 i;

    if (EvtScnrFlagGet(0x8D8) != 0) {
        if (gWin.flags & WIN_PAGE_DONE) {
            if (gWin.flags & WIN_CLOSING) {
                gWin.flags = 0;
                gWin.state = WIN_CLOSED;
                gMsgBoxKind = 0xFF;
                MsgPortraitsInit();
            } else {
                if (gWin.flags & WIN_WIDE_PAGE) {
                    gWin.flags &= ~WIN_WIDE_PAGE;
                }
                gMsgFastForward = 0;
                gWin.flags = (gWin.flags | WIN_LAYOUT) & 0x77F7;
            }
        }
    } else {
        for (i = 0; i < 2; i++) {
            unused[i] = 0;
            if (gBoxes[i].kind != 0xFF) {
                if (gBoxes[i].flags & BOX_OPENING) {
                    gBoxes[i].flags = (gBoxes[i].flags & 0xFE) | 0x84;
                }
                if (gBoxes[i].flags & BOX_CLOSING) {
                    gBoxes[i].flags = (gBoxes[i].flags & 0xFD) | 0x80;
                }
            }
        }
        MsgWinTilesUpdate();
    }
}

/* Removes the boxes marked for it, then creates the new ones. */
void MsgWinTilesUpdate(void) {
    s32 i;
    u8 left, top, right, bottom, kind;

    for (i = 0; i < 2; i++) {
        if (gBoxes[i].kind != 0xFF && (gBoxes[i].flags & BOX_NEW) && (gBoxes[i].flags & BOX_REMOVE)) {
            gBoxes[i].kind = 0xFF;
            gBoxes[i].flags = 0;
            EvtMsgTileRectClear(gBoxes[i].left, gBoxes[i].top, gBoxes[i].right, gBoxes[i].bottom);
        }
    }
    for (i = 0; i < 2; i++) {
        if (gBoxes[i].kind != 0xFF && (gBoxes[i].flags & BOX_NEW) && !(gBoxes[i].flags & BOX_REMOVE)) {
            gBoxes[i].flags &= ~BOX_NEW;
            left = gBoxes[i].left;
            top = gBoxes[i].top;
            right = gBoxes[i].right;
            bottom = gBoxes[i].bottom;
            kind = gBoxes[i].kind;
            if (kind == 3) {
                EvtMsgTileFramePlain(left, top, right, bottom);
            } else {
                EvtMsgTileFrame(left, top, right, bottom);
            }
        }
    }
}

/* Cells a line of `lines` half-height lines takes. */
static inline s32 lineCells(u16 lines) {
    return ((lines * 0x18) >> 4) + (lines & 1) + 1;
}

/* Sets up the frame of a box of `type` and writes its cells through the pointers. */
void MsgBoxSetup(u8 type, u8 *left, u8 *top, u8 *right, u8 *bottom, u16 lines, u16 width, u8 *kind) {
    BoxPlaces places = gMsgBoxPlaces;
    u32 cells;
    u8 box = places.kind[type].box;
    MsgBox *b = &gBoxes[box];
    u8 x;
    u8 y;

    b->kind = type;
    b->flags = BOX_OPENING;
    b->left = x = places.kind[type].left;
    b->top = y = places.kind[type].top;
    b->right = places.kind[type].right;
    b->bottom = places.kind[type].bottom;
    if (type == 2) {
        cells = width >> 4;
        if (width & 0xF) {
            cells++;
        }
        b->right = x + cells + 3;
        b->bottom = y + lineCells(lines);
    }
    if (type == 3) {
        b->left = b->right - (width >> 4);
        if (width & 0xF) {
            b->left--;
        }
        b->left--;
        b->bottom = b->top + lineCells(lines);
    }
    if (type == 4 || type == 5) {
        cells = width >> 4;
        if (width & 0xF) {
            cells++;
        }
        gBoxes[box].left = places.kind[type].left - ((u32)cells >> 1) - (cells & 1);
        gBoxes[box].right = places.kind[type].right + ((u32)cells >> 1) + 1;
        gBoxes[box].bottom = places.kind[type].top + lineCells(lines);
    }
    if (type == 6) {
        cells = width >> 4;
        if (width & 0xF) {
            cells++;
        }
        gBoxes[box].left = places.kind[6].left - cells - 1;
        gBoxes[box].right = places.kind[6].right;
        gBoxes[box].bottom = places.kind[6].top + lineCells(lines);
    }
    if (type < 2) {
        gBoxes[box].width = 0x230;
        gBoxes[box].speed = 3;
    } else if (type == 2) {
        gBoxes[box].width = (gBoxes[box].right - gBoxes[box].left - 2) * 16;
        gBoxes[box].speed = lines;
    } else {
        gBoxes[box].width = width;
        gBoxes[box].speed = lines;
    }
    *left = gBoxes[box].left;
    *top = gBoxes[box].top;
    *right = gBoxes[box].right;
    *bottom = gBoxes[box].bottom;
    *kind = type;
}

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

/* Copies name `face`, a line of the map's name message, to `name`; returns the
 * number of characters in it. */
s32 MsgNameCopy(s32 face, char *name) {
    s32 line = 0;
    s32 count = 0;
    s32 length;
    u8 *script;
    u8 *p;
    u32 code;
    if (EvtScnrFlagGet(0x8F9) != 0) {
        script = EvtScnrFind(0x1101);
    } else {
        script = EvtScnrFind(0x1100);
    }
    if (script != (u8 *)-1) {
        gWin.flags &= ~WIN_PAGE_DONE;
        script = MsgSkipLeadOps(script);
        if (*script < 3) {
            name[0] = 0;
            return 0;
        }
        script += 2;
        length = 1;
        p = script;
        while (1) {
            code = *p;
            if (line == face) {
                if (code >= 0x20) {
                    code = *p; /* read twice, as the disc has it */
                    count++;
                }
            }
            if ((u8)code == 0x1F) {
                if (line == face) {
                    line++;
                    break;
                }
                line++;
                length = 1;
                script = p + 1;
            }
            p++;
            if ((u8)code == 0x17) {
                if (*p++ == 0) {
                    break;
                }
            }
            length++;
        }
        {
            u32 size = length - 1;

            sysMemcpy(name, script, size);
            name[size] = 0;
        }
    } else {
        name[0] = 0;
    }
    return count;
}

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

/* Lays the choice lines out again, to move the highlight. */
void MsgChoiceRedraw(void) {
    u8 flags = gWin.flags;

    gWin.x = 0;
    gWin.line = 0;
    gWin.flags = (gWin.flags & ~WIN_CLOSING) | 0x4000;
    gMsgCursor = gWin.choiceText;
    MsgLayout();
    gWin.flags = flags;
}

/* Draws a blank over the open box's text page. */
void MsgBoxTextClear(void) {
    TextRender render;
    u16 blank = 0x20;
    u32 i;

    gTextFlags |= 0x8000;
    for (i = 0; i < 2; i++) {
        if (gBoxes[1 - i].kind != 0xFF) {
            {
                s32 base = 2;

                if (gBoxes[1 - i].kind == 0) {
                    base = 0;
                }
                render.page = base + gMsgTextPage;
            }
            render.width = 0x200;
            render.texture = gTextTexList;
            render.height = 0x80;
            render.x = 0x1E8;
            render.y = 0x68;
            render.stride = 0x200;
            render.text = &blank;
            TextDrawChar(&render);
            break;
        }
    }
    gTextFlags &= 0x7FFF;
}
