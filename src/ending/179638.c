#include "common.h"
#include "slots.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
} Status17FC98;
extern u8 D_0017FC98[];

s32 func_00179638(s32 a) {
    s32 tries = 0;
    Status17FC98 *p;
    s32 result;

    (*(s32 (**)(u8 *, s32))func_002590A8Slot)(D_0017FC98, 0x80);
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
} Sprite181E98;

typedef struct {
    u8 unk0[0xC];
} Entry182738;

typedef struct {
    Entry182738 *entries;
    s32 count;
} List17FC40;

extern Sprite181E98 D_00181E98[];
extern Entry182738 D_00182738[];
extern List17FC40 D_0017FC40;
extern u8 *D_00182870;
void func_0017A5D8(void *, u16, s32);
s32 func_00179638(s32);

void func_001796F8(void) {
    s32 i;
    Entry182738 *e = D_00182738;
    Sprite181E98 *p;

    func_0017A5D8(D_00182870, 0, 0x20000);
    p = D_00181E98;
    for (i = 0; i < 0x18; i++, e++, p++) {
        (*(s32 (**)(Sprite181E98 *, u8 *, s32, s32, s32))njSetTextureInfoSlot)(p, D_00182870, 0x8902, 0x200, 0x20);
        /* no effect on the values, but it decides the saved registers */
        e++;
        e--;
        (*(void (**)(Entry182738 *, Sprite181E98 *, s32, s32))njSetTextureNameSlot)(e, p, i + 0x89000000, 0x40800000);
    }
    D_0017FC40.entries = D_00182738;
    {
        List17FC40 *l = &D_0017FC40;
        l->entries = D_00182738;
    }
    D_0017FC40.count = 0x18;
    func_00179638((s32)&D_0017FC40);
    NO_TAIL_CALL();
}
