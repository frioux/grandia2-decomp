#include "common.h"
#include "slots.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
} CardStatus;
extern u8 D_0017FC98[];

s32 func_00179638(s32 a) {
    s32 tries = 0;
    CardStatus *p;
    s32 result;

    (*(s32 (**)(u8 *, s32))func_002590A8Slot)(D_0017FC98, 0x80);
    p = (*(CardStatus *(**)(void))func_00259440Slot)();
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

extern EndingSprite D_00181E98[];
extern SpriteEntry D_00182738[];
extern SpriteList D_0017FC40;
extern u8 *D_00182870;
void func_0017A5D8(void *, u16, s32);
s32 func_00179638(s32);

void func_001796F8(void) {
    s32 i;
    SpriteEntry *e = D_00182738;
    EndingSprite *p;

    func_0017A5D8(D_00182870, 0, 0x20000);
    p = D_00181E98;
    for (i = 0; i < 0x18; i++, e++, p++) {
        (*(s32 (**)(EndingSprite *, u8 *, s32, s32, s32))njSetTextureInfoSlot)(p, D_00182870, 0x8902, 0x200, 0x20);
        /* matching quirk: no effect on the values, but it decides the saved registers */
        e++;
        e--;
        (*(void (**)(SpriteEntry *, EndingSprite *, s32, s32))njSetTextureNameSlot)(e, p, i + 0x89000000, 0x40800000);
    }
    D_0017FC40.entries = D_00182738;
    /* matching quirk: the list is stored twice */
    {
        SpriteList *l = &D_0017FC40;
        l->entries = D_00182738;
    }
    D_0017FC40.count = 0x18;
    func_00179638((s32)&D_0017FC40);
    NO_TAIL_CALL();
}
