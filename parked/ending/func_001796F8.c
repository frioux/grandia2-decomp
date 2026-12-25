#include "common.h"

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
s32 func_00179638(List17FC40 *);

void func_001796F8(void) {
    s32 i;
    Entry182738 *e = D_00182738;
    Sprite181E98 *p;

    func_0017A5D8(D_00182870, 0, 0x20000);
    p = D_00181E98;
    for (i = 0; i < 0x18; i++, e++, p++) {
        (*(s32 (**)(Sprite181E98 *, u8 *, s32, s32, s32))0x100A18)(p, D_00182870, 0x8902, 0x200, 0x20);
        (*(void (**)(Entry182738 *, Sprite181E98 *, s32, s32))0x100A20)(e, p, 0x89000000 + i, 0x40800000);
    }
    D_0017FC40.entries = D_00182738;
    D_0017FC40.count = 0x18;
    func_00179638(&D_0017FC40);
    NO_TAIL_CALL();
}
