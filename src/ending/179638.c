#include "common.h"
#include "slots.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
} Status17FC98;
extern u8 gEndingTexMemList[];

s32 EndingLoadTexture(s32 a) {
    s32 tries = 0;
    Status17FC98 *p;
    s32 result;

    (*(s32 (**)(u8 *, s32))func_002590A8Slot)(gEndingTexMemList, 0x80);
    p = func_00259440();
    do {
        result = njLoadTexture(a);
        if (p->unk8 != 0) {
            return -1;
        }
        if (p->unkC != 0) {
            return -1;
        }
        if (p->unk10 != 0) {
            return -1;
        }
        if (result != -1) {
            break;
        }
        tries++;
    } while (tries < 11);
    return result;
}

typedef struct {
    u8 unk0[0x2C];
} EndingSprite;

typedef struct {
    u8 unk0[0xC];
} SpriteEntry;

typedef struct {
    SpriteEntry *entries;
    s32 count;
} SpriteList;

extern EndingSprite endingTextTexInfos[];
extern SpriteEntry endingTextTexNames[];
extern SpriteList endingTextTexList;
extern u8 *gTextWork;
void TextFill(void *, u16, s32);
s32 EndingLoadTexture(s32);

void EndingInitTextTextures(void) {
    s32 i;
    SpriteEntry *e = endingTextTexNames;
    EndingSprite *p;

    TextFill(gTextWork, 0, 0x20000);
    p = endingTextTexInfos;
    for (i = 0; i < 0x18; i++, e++, p++) {
        (*(s32 (**)(EndingSprite *, u8 *, s32, s32, s32))njSetTextureInfoSlot)(p, gTextWork, 0x8902, 0x200, 0x20);
        /* matching quirk: no effect on the values, but it decides the saved registers */
        e++;
        e--;
        (*(void (**)(SpriteEntry *, EndingSprite *, s32, s32))njSetTextureNameSlot)(e, p, i + 0x89000000, 0x40800000);
    }
    endingTextTexList.entries = endingTextTexNames;
    /* matching quirk: the list is stored twice */
    {
        SpriteList *l = &endingTextTexList;
        l->entries = endingTextTexNames;
    }
    endingTextTexList.count = 0x18;
    EndingLoadTexture((s32)&endingTextTexList);
    NO_TAIL_CALL();
}
