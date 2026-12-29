#include "common.h"
#include "field_pad.h"

typedef struct  {
    s32 active;
    f32 level;
} S221DB0;
extern s32 gScreenIdleFrames;
extern u16 gMsgWindowFlags;
extern s32 MsgBlocksPlay(void);
extern S221DB0 *ScreenDimGet(void);

void ScreenSaverUpdate(void) {
    S221DB0 *e;
    int new_var; /* matching quirk */
    gScreenIdleFrames++;
    new_var = gFieldPad->held;
    new_var = gFieldPad->turn | new_var;
    if ((new_var | (gFieldPad->buttons | gFieldPad->buttonsPressed)) | gFieldPad->unk1C) {
        if (gFieldPad->turn) {
            gScreenIdleFrames = 0;
        } else {
            gScreenIdleFrames = 0;
        }
    }
    if ((MsgBlocksPlay() != 0) && (!(gMsgWindowFlags & 8))) {
        gScreenIdleFrames = 0;
    }
    if (gScreenIdleFrames >= 9000) {
        e = ScreenDimGet();
        e->active = 1;
        e->level += 0.01f;
        if (0.7f <= e->level) {
            e->level = 0.7f;
        }
    } else {
        e = ScreenDimGet();
        if (e->active == 1) {
            if (e->level == 0.0f) {
                e->active = 0;
            } else {
                e->level -= 0.02f;
                if (e->level <= 0.0f) {
                    e->level = 0.0f;
                }
            }
        }
    }
}
