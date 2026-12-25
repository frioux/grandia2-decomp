/* needs: MOD_VOICE_HOOK */
#include "common.h"

/*
 * The voice hook, as far as showing that it works. tools/mod_build.py points
 * the game's calls to MsgRequest and MsgTick here. With MOD_VOICE_HOOK,
 * opening a message box plays a sound, and HOLD frames later the mod presses
 * "confirm" for the player: where a voice line would start, and how its box
 * would be held for the length of the clip and then released.
 */

#define HOLD 90

extern s32 MsgRequest(u16 id, u8 flag); /* 0 when the message is shown */
extern void MsgPlaySound(s16 sound);
extern void MsgTick(void);
extern u8 *D_00239834; /* the u32 at +16 holds this frame's button presses */

#ifdef MOD_VOICE_HOOK
static s32 hold;
#endif

/* hook: MsgRequest = modMsgRequest */
s32 modMsgRequest(u16 id, u8 flag) {
    s32 result = MsgRequest(id, flag);
#ifdef MOD_VOICE_HOOK
    if (result == 0) {
        MsgPlaySound(1);
        hold = HOLD;
    }
#endif
    return result;
}

/* hook: MsgTick = modMsgTick */
void modMsgTick(void) {
#ifdef MOD_VOICE_HOOK
    if (hold != 0 && --hold == 0) {
        *(u32 *)(D_00239834 + 16) |= 2;
    }
#endif
    MsgTick();
}
