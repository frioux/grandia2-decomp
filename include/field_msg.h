/*
 * The field program's message window: state, sound channels and the sound
 * driver calls it makes. Names and layouts are inferred from how FIELD.BIN
 * uses them; docs/voice-hooks.md says how sure each one is.
 */
#ifndef FIELD_MSG_H
#define FIELD_MSG_H

#include "common.h"
#include "sd.h"
#include "slots.h"

/* MsgState.flags */
#define MSG_RUN_ON_REQUEST 0x01
#define MSG_SCRIPT_DONE 0x02
#define MSG_WIDE_FONT 0x04

/* The message being run (0x236CC0). */
typedef struct {
    u16 id;          /* MSG_NONE when there is none */
    u8 flags;        /* MSG_* */
    u8 savedPortrait;
    u8 savedWait;    /* window state the script waits on; 0xFF: none */
    u8 savedColor;
    u8 unk6;
    u8 forcedBox;    /* MsgRequest's second argument */
    u8 *script;      /* next script command */
} MsgState;

#define MSG_NONE 0xFFFF

/* MsgWindow.flags */
#define WIN_LAYOUT 0x0001     /* lay out more text */
#define WIN_PAUSE 0x0002      /* leave the layout loop after this step */
#define WIN_CLOSING 0x0004    /* close when the player advances */
#define WIN_PAGE_DONE 0x0008  /* page is complete, waiting */
#define WIN_TIMER 0x0010      /* `timer` is counting down */
#define WIN_CHOICE 0x0020     /* choice list */
#define WIN_EVENT 0x0040
#define WIN_HIGHLIGHT 0x0080
#define WIN_WIDE_PAGE 0x0100
#define WIN_EVENT_PAGE 0x0200
#define WIN_NO_ARROW 0x0400
#define WIN_AUTO 0x0800       /* advance without a button */

/* The text box (0x236CE8). */
typedef struct {
    u8 state;            /* WIN_CLOSED, else open */
    u8 unk1;
    u16 flags;           /* WIN_* */
    u16 x;               /* pen position */
    u16 line;            /* pen line, in half lines */
    u8 rect[4];          /* left, top, right, bottom, in cells */
    u8 prevX;
    u8 prevLine;
    u8 hasHighlight;
    u8 choice;           /* selected line of a choice */
    u8 choiceCount;
    u8 pad11[3];
    f32 timer;           /* frames until more text is laid out */
    u8 *text;            /* next character of the page */
    u8 *scriptReturn[2]; /* return addresses of the script's calls */
    u8 *choiceText;
} MsgWindow;

#define WIN_CLOSED 0xFF

/* A text box's frame (two, at 0x236CD0). */
typedef struct {
    u8 kind;  /* box kind; 0xFF: unused */
    u8 flags; /* BOX_* */
    u8 unk2;
    u8 left, top, right, bottom; /* in cells */
    u8 pad7;
    u16 width;
    u8 speed;
    u8 padB;
} MsgBox;

#define BOX_OPENING 0x01
#define BOX_CLOSING 0x02
#define BOX_REMOVE 0x08
#define BOX_NEW 0x80

/* A speaker portrait slot (three, at 0x236D10). */
typedef struct {
    u8 face; /* 0xFF: none */
    u8 state;
    u8 side;
    u8 unk3;
    u8 loaded;  /* counts image loads, picks one of two buffers */
    u8 named;   /* counts name plate renders */
    u16 nameLength;
} MsgPortrait;

#define MSG_PORTRAITS 3

/* A sound slot of the message system (0x236D28). */
typedef struct {
    s32 handle; /* -1: none */
    s32 sound;  /* sound number; -1: not started */
    s32 unk8;
} MsgChannel;

#define MSG_CHANNELS 11
#define MSG_SE_CHANNEL 10 /* the message system's own effects */

/* One of the sound manager's handles. */
typedef struct {
    s8 used;
    u8 flags;
    s16 sound;
    s8 state; /* the driver's state, as SndUpdateSlots last saw it */
    u8 unk5;
    u16 unk6; /* volume */
} SndSlot;

/* A sound placed in the map; the manager has 64. */
typedef struct {
    s16 sound;
    u8 pad2[2];
    s16 handle; /* < 0: not playing */
    s16 unk6;
    u8 pad8[4];
    u16 flags; /* 1: looping */
    u8 padE[0x16];
    s32 volume;
    u8 pad28[0x44];
} SndEmitter;

/* The sound manager (0x237238). */
typedef struct {
    s32 emitterCount;
    SndEmitter *emitters;
    s32 slotCount;
    SndSlot *slots;
    s32 voiceCount;
    struct {
        s16 sound;
        s16 unk2;
    } voices[16];
} SndManager;

/* The driver's status of a handle, the part the field's own copies declare. */
typedef struct {
    s8 state;
    s8 type;
    s8 bank;
    u8 unk3;
    s32 unk4;
} SndStatus;

/* The sound driver, through the main executable's table at 0x102200. The tables
 * are words, not function pointers: read as such, an entry is loaded after the
 * words of the request before the call are stored. */
#define sdPrepare ((s32 (*)(void *))*(s32 *)sdPrepare_3Slot)
#define sdGetStatusFn ((s32 (*)(s32, SdStatus *))*(s32 *)sdGetStatusSlot)
#define sdPlayFn ((s32 (*)(void *))*(s32 *)sdPlaySlot)
#define sdStopFn ((void (*)(s32))*(s32 *)sdStopSlot)

/* A bank of sound effects in memory, for the driver to copy. */
typedef struct {
    s32 unk0;
    s32 bank;    /* its number, the bank's first half word */
    s32 address;
    s32 unkC;
} SndBankRequest;

#define sdLoadBankFn ((void (*)(SndBankRequest *))*(s32 *)sdLoadBankSlot)
#define sdLoadBankEnd ((void (*)(void))*(s32 *)sdFlushSlot)

static inline void SndSendBank(s16 *bank) {
    SndBankRequest r;

    r.bank = *bank;
    r.unk0 = 0;
    r.address = (s32)bank;
    r.unkC = 0;
    sdLoadBankFn(&r);
    sdLoadBankEnd();
}

/* The C library, through the table at 0x101900. */
#define sysSprintf ((s32 (*)(char *, char *, ...))*(s32 *)sprintfSlot)
#define sysMemset ((void *(*)(void *, s32, s32))*(s32 *)memsetSlot)
#define sysMemcpy ((void *(*)(void *, void *, s32))*(s32 *)memcpySlot)

/* The game's controller state: buttons newly pressed this frame at +0x10. */
typedef struct {
    u8 pad0[8];
    s32 held;
    s32 unkC;
    s32 pressed;
} FieldPad;

#define PAD_B 0x02
#define PAD_A 0x04
#define PAD_UP 0x10
#define PAD_DOWN 0x20

extern MsgState gMsgState;
extern MsgWindow gMsgWindow;
extern MsgChannel D_00236D28[MSG_CHANNELS];

extern MsgBox D_00236CD0[2];
extern MsgPortrait gMsgPortraits[MSG_PORTRAITS];

#define gMsg gMsgState
#define gBoxes D_00236CD0
#define gPortraits gMsgPortraits
#define gWin gMsgWindow
#define gChannels D_00236D28

s32 EvtScnrFlagGet(s32 flag);
SndManager *SndGetManager(void);
s32 SndAlloc(s32 sound);
s32 SndPlay(s32 handle, s32 sound);
s32 SndSetVolume(s32 handle, s32 volume, s32 time);
void SndFree(s32 handle);

#endif
