#include "common.h"
#include "title_menu.h"

typedef struct {
    u8 unk0[0x4C];
    s32 mounting;
    u8 unk50[0xC];
} CardPort;

extern Pad *titlePad;
extern u32 gTitleCardFlags;
extern s32 gTitleCursor;
extern s8 gTitleFading;
extern s32 gTitleResult;
extern s32 gTitleDebugMenu;
extern u8 gTitleState;
extern s32 SoundPlayEffect(s16 arg0);
extern CardPort *CardGetPort(s32 index);
extern void CardCheckPorts(s32 player, u32 *mask);
extern s32 FadeBegin(s32 mode);

void TitlePressStartUpdate(void) {
    s32 i;

    if (titlePad->pressed & 8) {
        SoundPlayEffect(2);
        for (i = 0; i < 2; i++) {
            s32 id = CardGetPort(i)->mounting;

            if ((gTitleCardFlags & (1 << i)) >> i != id) {
                CardCheckPorts(i, &gTitleCardFlags);
                break;
            }
        }
        gTitleState = 1;
        gTitleCursor = 1;
    }
}
