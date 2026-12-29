/* The memory card screen: opening, closing and its textures. */
#include "common.h"
#include "slots.h"
#include "card.h"
#include "title_menu.h"

extern NJS_TEXANIM gCardTextAnims[]; /* the menu's text cells */
extern s32 gCardMessageRows;
extern s32 gCardPort;
extern s32 gCardScreenPhase;
extern s8 gTitleFading;
extern s32 gTitleCursor;
extern u8 gTitleState;
extern u8 gTitleTexMemList[];

extern void CardStartMount(s32);
extern void CardClosePort(s32);
extern void CardShowMessage(s32);
extern void CardLoadResources();
extern void CardSetupText(s32);
extern void CardFreeTextures(void);
extern void MenuBackgroundAlloc();
extern void MenuBackgroundFree(void);
extern s32 FadeBegin(s32 mode);
void MenuDrawTextCell(f32 x, f32 y, NJS_TEXANIM *cell, s32 n);

/* draws a column of the cells that hold the message's rows */
void CardDrawCellColumn(s32 x, s32 y) {
    NJS_TEXANIM cell = gCardTextAnims[8];
    s32 i;

    for (i = 0; i < gCardMessageRows; i++) {
        MenuDrawTextCell(x, i * 0x18 + y, &cell, 0);
        cell.texid++;
    }
}

/* opens the screen: its resources, then the chosen port */
void CardScreenOpen(void) {
    gCardScreenPhase = CARD_PHASE_CHECK;
    MenuBackgroundAlloc();
    CardLoadResources();
    CardSetupText(0);
    CardShowMessage(0);
    mcInit(0, 0, 0, 0);
    CardStartMount(gCardPort);
}

void CardScreenClose(void) {
    CardClosePort(gCardPort);
    if (gTitleFading != -1) {
        gTitleCursor = 1;
        gCardScreenPhase = CARD_PHASE_IDLE;
        gTitleState = TITLE_FROM_LOAD;
        FadeBegin(1);
    } else {
        gTitleState |= TITLE_LEAVING;
    }
}

/* what njGetTextureLoadStatus returns: any of the three errors gives up */
typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
} DriveStatus;

void CardFreeGraphics(void) {
    CardFreeTextures();
    MenuBackgroundFree();
}

/* loads a texture list, trying again while the drive is merely busy */
s32 TitleLoadTexture(struct NJS_TEXLIST *list) {
    s32 tries = 0;
    DriveStatus *status;
    s32 result;

    (*(s32 (**)(u8 *, s32))njGarbageTextureSlot)(gTitleTexMemList, 0x80);
    status = (*(DriveStatus *(**)(void))njGetTextureLoadStatusSlot)();
    do {
        result = (*(s32 (**)(struct NJS_TEXLIST *))njLoadTextureSlot)(list);
        if (status->unk8 != 0) {
            return -1;
        }
        if (status->unkC != 0) {
            return -1;
        }
        if (status->unk10 != 0) {
            return -1;
        }
        if (result != -1) {
            break;
        }
        tries++;
    } while (tries < 11);
    return result;
}
