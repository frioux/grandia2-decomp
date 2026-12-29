/* needs: MOD_VOICE */
/*
 * Plays a recorded clip for each text box page that has none of its own
 * (docs/voice-mod.md, include/mod_voice.h). A page the game would leave by
 * itself is held until its clip has played; a button press leaves it as ever.
 */
#include "common.h"
#include "field_msg.h"
#include "sd.h"

#define NOTE_MESSAGE gMsg.id
#define NOTE_WINDOW (gWin.flags | gWin.state << 16 | gFieldMap << 24)
#define ADVANCE_FLAG 0x8F2    /* the game flag: complete pages advance */

extern u32 gFieldMap;    /* the map in play */
#include "mod_voice.h"

extern u32 gFieldMapRequest;    /* the map being loaded */
extern u8 *gMsgCursor;    /* the byte of page text being read */
extern u8 *gMsgMapData;    /* the map's message data */
#ifdef MOD_VOICE_TEST
extern u8 *gScriptVars;    /* the game flags */
#endif
extern FieldPad *gFieldPad;
extern u16 gMsgAutoCloseTimer; /* frames until the message closes itself */
extern void MsgTick(void);
extern void MsgLayout(void);
extern void MsgClose(void);
extern void MsgSetMapData(u8 *block);
extern void MsgUpdate(void);

static s32 holding;        /* the game is asked to wait for a press */

#ifdef MOD_VOICE_TEST
u32 voiceRequest;          /* a message id to open, for the test */
u32 voiceLayouts[64];      /* the offsets laid out, a ring */
u32 voiceLayoutCount;
u32 voiceScript;           /* or script to run, from the map's message data */
u32 voiceAuto;             /* set the advance flag, as cutscenes do */
u32 voiceGame;             /* a sound for the game to play on the voice channel */
u32 voiceBattle;           /* start the map's first encounter */
extern struct {
    s32 count;
    u8 *encounters;
} *chrTenants;
extern void FieldBattleStart(u8 *encounter); /* starts a battle */
extern void MsgPlayChannelSound(u8 channel, s16 sound, u8 volume);
extern s32 MsgRequest(u16 id, u8 flag);
extern s32 MsgRunScript(u8 *script, u8 box);

#endif

/* Whether the box's text is from the map's messages: the game also makes
 * messages up as it runs (a number, a list, a built-in one). */
static s32 fromMap(void) {
    return gMsg.id != 0x1FFF && gMsg.id != 0xC000 && gMsg.id != 0xEF00;
}

/* hook: MsgLayout = modMsgLayout */
void modMsgLayout(void) {
    u32 offset = gMsgCursor - gMsgMapData;
    s32 map = gFieldMap;

#ifdef MOD_VOICE_TEST
    voiceLayouts[voiceLayoutCount++ & 63] = offset;
#endif
    voiceStatus.offset = offset;
    if (fromMap() && (map == indexMap || loadIndex(map))) {
        u32 clip = find(offset);

        if (clip != 0 && clip != playing) {
            start(clip);
        }
    }
    MsgLayout();
}

/* hook: MsgClose = modMsgClose */
void modMsgClose(void) {
    stop();
    MsgClose();
}

/* Game flags as they are, except that while a page is to be held MsgUpdate
 * reads the advance flag clear. */
/* hook: EvtScnrFlagGet = modTestFlag */
s32 modTestFlag(s32 flag) {
    u32 caller = (u32)__builtin_return_address(0);

    if (holding && (flag & 0xFFFF) == ADVANCE_FLAG && caller > (u32)MsgUpdate && caller < (u32)MsgLayout) {
        return 0;
    }
    return EvtScnrFlagGet(flag);
}

/* hook: MsgTick = modMsgTick */
void modMsgTick(void) {
    static s32 held;
    s32 done, hidden = 0;
    u32 starts = voiceStatus.starts;

#ifdef MOD_VOICE_TEST
    if (voiceRequest != 0 && gMsg.id == 0) {
        modMsgClose(); /* a script of ours that is still waiting */
    }
    if (voiceRequest != 0 && MsgRequest(voiceRequest, 0) == 0) {
        voiceRequest = 0;
    }
    if (voiceScript != 0 && MsgRunScript(gMsgMapData + voiceScript, 0) == 0) {
        voiceScript = 0;
    }
    if (voiceBattle != 0 && chrTenants->count > 0) {
        FieldBattleStart(chrTenants->encounters);
        voiceBattle = 0;
    }
    if (voiceGame != 0) {
        MsgPlayChannelSound(VOICE_CHANNEL, voiceGame, VOICE_VOLUME);
        voiceGame = 0;
    }
    if (voiceAuto != 0) {
        gScriptVars[ADVANCE_FLAG >> 3] |= 1 << (~ADVANCE_FLAG & 7);
        voiceAuto = 0;
    }
#endif
    done = gWin.state != WIN_CLOSED && (gWin.flags & WIN_PAGE_DONE);

    /* A page that would go on without the player waits for its clip; a press
     * lets it go. A page can be completed and left within one MsgTick, so
     * this is decided before it is complete. */
    if (playing != 0 && gWin.state != WIN_CLOSED && !(gWin.flags & WIN_CHOICE)
        && !(gFieldPad->pressed & (PAD_A | PAD_B)) && clipRunning()) {
        holding = 1;
        hidden = gWin.flags & (WIN_NO_ARROW | WIN_AUTO);
        gWin.flags &= ~hidden;
    }
    /* area titles and the like close themselves after a count */
    if (playing != 0 && gMsgAutoCloseTimer == 1 && clipRunning()) {
        gMsgAutoCloseTimer = 2;
    }
    MsgTick();
    setLengths();
    if (holding) {
        if (gWin.state != WIN_CLOSED) {
            gWin.flags |= hidden;
        }
    }
    /* count the pages that are waiting only because of the clip */
    if (holding && gWin.state != WIN_CLOSED && (gWin.flags & WIN_PAGE_DONE)
        && ((gWin.flags & (WIN_NO_ARROW | WIN_AUTO)) || EvtScnrFlagGet(ADVANCE_FLAG))) {
        if (!held) {
            held = 1;
            voiceStatus.holds++;
            note('H', voiceStatus.offset);
        }
    } else if (held) {
        held = 0;
        note('R', voiceStatus.offset);
    }
    holding = 0;
    /* stop when the box goes, or the game moves on from the page */
    if (gWin.state == WIN_CLOSED || gMsg.id == MSG_NONE
        || (done && !(gWin.flags & WIN_PAGE_DONE) && voiceStatus.starts == starts)) {
        stop();
    }
}

/* hook: MsgSetMapData = modMsgSetMapData */
void modMsgSetMapData(u8 *block) {
    stop();
    MsgSetMapData(block);
    note('M', gFieldMap | gFieldMapRequest << 16);
    /* read the new map's index while it is loading, so that no page waits
     * for the disc (loadIndex is tried again at a page if this fails) */
    if (block != NULL) {
        loadIndex(gFieldMapRequest);
    }
}
