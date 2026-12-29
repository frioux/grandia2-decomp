/* The ending's texture loading and its text textures. */
#include "common.h"
#include "slots.h"
#include "title_menu.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
} DriveStatus;
extern u8 gEndingTexMemList[];

/* loads a texture list, trying again while the drive is merely busy */
s32 EndingLoadTexture(s32 list) {
    s32 tries = 0;
    DriveStatus *status;
    s32 result;

    (*(s32 (**)(u8 *, s32))njGarbageTextureSlot)(gEndingTexMemList, 0x80);
    status = (*(DriveStatus *(**)(void))njGetTextureLoadStatusSlot)();
    do {
        result = njLoadTexture(list);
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

extern NJS_TEXINFO endingTextTexInfos[];
extern NJS_TEXNAME endingTextTexNames[];
extern struct NJS_TEXLIST endingTextTexList;
extern u8 *gTextWork;
void TextFill(void *, u16, s32);
s32 EndingLoadTexture(s32);

/* the 24 textures the lines of the roll are rendered into */
void EndingInitTextTextures(void) {
    s32 i;
    NJS_TEXNAME *e = endingTextTexNames;
    NJS_TEXINFO *p;

    TextFill(gTextWork, 0, 0x20000);
    p = endingTextTexInfos;
    for (i = 0; i < 0x18; i++, e++, p++) {
        (*(s32 (**)(NJS_TEXINFO *, u8 *, s32, s32, s32))njSetTextureInfoSlot)(p, gTextWork, MENU_TEXFMT, 0x200, 0x20);
        /* matching quirk: no effect on the values, but it decides the saved registers */
        e++;
        e--;
        (*(void (**)(NJS_TEXNAME *, NJS_TEXINFO *, s32, s32))njSetTextureNameSlot)(e, p, i + 0x89000000, TEXATTR_MEMORY);
    }
    endingTextTexList.textures = endingTextTexNames;
    /* matching quirk: the list is stored twice */
    {
        struct NJS_TEXLIST *l = &endingTextTexList;
        l->textures = endingTextTexNames;
    }
    endingTextTexList.nbTexture = 0x18;
    EndingLoadTexture((s32)&endingTextTexList);
    NO_TAIL_CALL();
}
