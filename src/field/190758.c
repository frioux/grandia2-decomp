#include "common.h"
#include "field_msg.h"

extern u8 gMsgWideFont;  /* wide font */
extern u8 gMsgTextColor;  /* text color */
extern u8 gMsgBoxKind;  /* kind of the open box */
extern u8 *gMsgCursor; /* command or character being read */
extern u8 gMsgSoundWait;  /* waiting for a sound to load */
extern u16 gMsgCharDelay; /* frames per character */
extern u16 gMsgLineDelay; /* frames per line */
extern f32 gMsgScriptWait; /* script wait, in frames */
extern u16 gMsgAutoCloseTimer; /* frames until the message closes itself */
extern u16 D_00236EA8;
extern u8 gTextEdgeStyle;

void MsgStateInit(void);
void MsgReset(void);
void MsgWindowInit(void);
void MsgPortraitsInit(void);
void MsgBoxesInit(void);





s32 DebugParticleTypeSize(s16 *type) {
    s16 t = *type;

    if (t == 0x29) {
        return 0x18;
    }
    if (t == 0x2A) {
        return 0x1C;
    }
    return 0x18;
}
