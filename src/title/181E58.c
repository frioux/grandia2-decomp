#include "common.h"
#include "title_menu.h"

extern Pad *titlePad;
extern s8 gTitleFading;
extern s32 gTitleCursor;
extern u8 gTitleState;
extern s32 gTitleResult;
extern s32 gTitleDebugMenu;
extern s32 SoundPlayEffect(s16 arg0);
extern s32 FadeBegin(s32 mode);

void TitleMenuSelectUpdate(void) {
    switch (titlePad->pressed) {
    case 4:
    case 8:
        SoundPlayEffect(2);
        switch (gTitleCursor) {
        case 0:
            gTitleFading = -1;
            gTitleState |= 0xF0;
            FadeBegin(1);
            if (gTitleDebugMenu != 0) {
                gTitleResult = 0;
                if (titlePad->held & 0x200) {
                    gTitleResult = 0x100000;
                }
            } else {
                gTitleResult = 0x100000;
            }
            break;
        case 1:
            gTitleState = 5;
            FadeBegin(1);
            break;
        case 2:
            gTitleCursor = 0;
            gTitleState = 2;
            break;
        }
        break;
    case 0x10:
        SoundPlayEffect(1);
        if (gTitleCursor != 0) {
            gTitleCursor--;
        }
        break;
    case 0x20:
        SoundPlayEffect(1);
        if (gTitleDebugMenu == 1) {
            if (gTitleCursor < 2) {
                gTitleCursor++;
            }
        } else {
            if (gTitleCursor <= 0) {
                gTitleCursor++;
            }
        }
        break;
    }
}
