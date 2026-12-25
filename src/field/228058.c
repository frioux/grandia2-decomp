#include "common.h"
#include "field_msg.h"

extern u8 D_00236DF8;  /* wide font */
extern u8 D_00236DF9;  /* text color */
extern u8 D_00236E09;  /* kind of the open box */
extern u8 *D_00236E24; /* command or character being read */
extern u8 D_00236E8F;  /* waiting for a sound to load */
extern u16 D_00236E96; /* frames per character */
extern u16 D_00236E98; /* frames per line */
extern f32 D_00236EA0; /* script wait, in frames */
extern u16 D_00236EA4; /* frames until the message closes itself */
extern u16 D_00236EA8;
extern u8 D_00237290;

void MsgStateInit(void);
void MsgReset(void);
void MsgWindowInit(void);
void MsgPortraitsInit(void);
void MsgBoxesInit(void);





s32 func_00228058(s16 *type) {
    s16 t = *type;

    if (t == 0x29) {
        return 0x18;
    }
    if (t == 0x2A) {
        return 0x1C;
    }
    return 0x18;
}
