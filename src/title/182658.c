#include "common.h"

extern void SoundPlayEffect(s32);
extern s32 gTitleCursor;
extern void *titlePad;

void TitleDebugMenuCursor(void) {
    if ((*((s32 *) (((u8 *) titlePad) + 0x10))) & 0x10) {
        SoundPlayEffect(1);
        if (gTitleCursor != 0) {
            gTitleCursor -= 1;
        }
    }
    if ((*((s32 *) (((u8 *) titlePad) + 0x10))) & 0x20) {
        SoundPlayEffect(1);
        if (gTitleCursor < 3) {
            gTitleCursor += 1;
        }
    }
}
