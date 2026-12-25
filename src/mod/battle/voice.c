/* needs: MOD_VOICE */
/*
 * The voice mod in battle (docs/voice-mod.md, "Battle"): a clip for each page
 * of the battle tutorials. The tutorial is a command stream (BTL/SYS.AFS:15)
 * drawn a page at a time, and a page is found in the pack by where its wait
 * command is in that file.
 */
#include "common.h"
#include "sd.h"

#define BATTLE_MAP 0xFFFE /* the pack's map number for battle text */
#define TUTORIAL_FIRST 0x65 /* the number of the first tutorial battle */
#define NOTE_MESSAGE D_00165674
#define NOTE_WINDOW (D_00170900 != NULL ? D_00170900->wait : 0)

/* The tutorial's state. */
typedef struct {
    s32 active;
    u8 pad4[0x10];
    u8 *script; /* the next byte */
    u8 *base;   /* of this battle's part of SYS.AFS:15 */
    u8 pad1C[8];
    s32 window; /* 0 closed */
    u8 pad28[8];
    s32 wait;   /* nonzero: the page waits for a button */
} Tutorial;

extern Tutorial *D_00170900;
extern s32 D_00165674; /* the battle's number */

#include "mod_voice.h"

extern u32 func_00108AF0(u32 a, u32 b, u32 c, u32 d); /* the program's set up */
extern u32 func_00108FA8(u32 a, u32 b, u32 c, u32 d); /* and its end */
extern u32 func_0014CD00(u32 a, u32 b, u32 c, u32 d); /* loads a tutorial */
extern void func_0014D5B0(void);                      /* runs its script */
extern u32 func_0014DEA8(u32 a, u32 b, u32 c, u32 d); /* called every frame */

/* where each tutorial battle's part starts in SYS.AFS:15 */
static const u32 TUTORIAL_PART[] = { 0xA0, 0x840, 0xCE0, 0x1400, 0x2080 };

/* hook: func_00108AF0 = modBattleInit */
u32 modBattleInit(u32 a, u32 b, u32 c, u32 d) {
    /* a clip the field left playing: the driver outlives the programs */
    sdStop(VOICE_HANDLE);
    return func_00108AF0(a, b, c, d);
}

/* hook: func_00108FA8 = modBattleEnd */
u32 modBattleEnd(u32 a, u32 b, u32 c, u32 d) {
    stop();
    return func_00108FA8(a, b, c, d);
}

/* hook: func_0014CD00 = modTutorialLoad */
u32 modTutorialLoad(u32 a, u32 b, u32 c, u32 d) {
#ifdef MOD_VOICE_TEST
    /* the program started by the debug disc has no battle number */
    if (D_00165674 < TUTORIAL_FIRST) {
        D_00165674 = TUTORIAL_FIRST;
    }
#endif
    /* while the battle loads, so that no page waits for the disc */
    if (D_00165674 >= TUTORIAL_FIRST) {
        loadIndex(BATTLE_MAP);
    }
    return func_0014CD00(a, b, c, d);
}

/* hook: func_0014D5B0 = modTutorialStep */
void modTutorialStep(void) {
    Tutorial *t = D_00170900;
    u8 *script = t->script;
    s32 wait = t->wait;
    u32 part = D_00165674 - TUTORIAL_FIRST;

    func_0014D5B0();
    /* one call can dismiss a page and draw the next */
    if (wait != 0 && (t->wait == 0 || t->script != script)) {
        stop();
    }
    if (t->wait != 0 && (wait == 0 || t->script != script)
        && part < sizeof(TUTORIAL_PART) / sizeof(TUTORIAL_PART[0])
        && (indexMap == BATTLE_MAP || loadIndex(BATTLE_MAP))) {
        u32 clip;

        voiceStatus.offset = TUTORIAL_PART[part] + (t->script - t->base);
        note('L', voiceStatus.offset);
        clip = find(voiceStatus.offset);
        if (clip != 0) {
            start(clip);
        }
    }
}

#ifdef MOD_VOICE_TEST
u32 voiceFrames; /* shows the test that the battle runs */
#endif

/* hook: func_0014DEA8 = modBattleFrame */
u32 modBattleFrame(u32 a, u32 b, u32 c, u32 d) {
    if (playing != 0 && (D_00170900 == NULL || D_00170900->active == 0)) {
        stop();
    }
    setLengths();
#ifdef MOD_VOICE_TEST
    voiceFrames++;
#endif
    return func_0014DEA8(a, b, c, d);
}
