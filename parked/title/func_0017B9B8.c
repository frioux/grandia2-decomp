// Parked: score 1390. One more value is live across the loops than on the disc.
#include "common.h"
#include "slots.h"

typedef struct  {
    u8 unk0[0xC];
} Item17B9B8;
typedef struct  {
    u8 unk0[0x2C];
} Tex17B9B8;
typedef struct  {
    Item17B9B8 *items;
    s32 count;
} List17B9B8;
extern Item17B9B8 D_0018A198[];
extern List17B9B8 D_00187C50;
extern Tex17B9B8 D_0018ADD8[];
extern Tex17B9B8 D_0018AE04;
extern Tex17B9B8 D_0018AE5C;
extern s32 titleTextWork;
extern s32 func_0017B390();
extern s32 func_0017B450();
extern s32 func_0017B688();
extern void func_0017B830(void);
extern s32 func_001827E8();
extern s32 func_0017F1C0();

void func_0017B9B8(void) {
    s32 i;
    func_0017F1C0(titleTextWork, 0, 0x8000);
    func_0017B688();
    func_0017B450();
    func_0017B830();
    func_001827E8(0);
    (*((s32 (**)(Tex17B9B8 *, s32, s32, s32, s32)) njSetTextureInfoSlot))(&D_0018ADD8[0], titleTextWork, 0x8902, 0x200, 0x20);
    (*((void (**)(Item17B9B8 *, Tex17B9B8 *, u32, u32)) njSetTextureNameSlot))(&D_0018A198[0], &D_0018ADD8[0], 0x89100000, 0x40800000);
    (*((s32 (**)(Tex17B9B8 *, s32, s32, s32, s32)) njSetTextureInfoSlot))(&D_0018ADD8[0x3], titleTextWork, 0x8902, 0x100, 0x20);
    (*((s32 (**)()) njSetTextureNameSlot))(&D_0018A198[2], &D_0018ADD8[2], 0x89100002, 0x40800000, i);
    (*((s32 (**)(Tex17B9B8 *, s32, s32, s32, s32)) njSetTextureInfoSlot))(&D_0018AE5C, titleTextWork, 0x8902, 0x100, 0x20);
    (*((void (**)(Item17B9B8 *, Tex17B9B8 *, u32, u32)) njSetTextureNameSlot))(&D_0018A198[3], &D_0018AE5C, 0x89100003, 0x40800000);
    (*((s32 (**)(Tex17B9B8 *, s32, s32, s32, s32)) njSetTextureInfoSlot))(&D_0018AE04, titleTextWork, 0x8902, 0x80, 0x20);
    (*((void (**)(Item17B9B8 *, Tex17B9B8 *, u32, u32)) njSetTextureNameSlot))(&D_0018A198[1], &D_0018AE04, 0x89100001, 0x40800000);
    D_00187C50.items = D_0018A198;
    for (i = 0; i < 8; i++) {
        (*((s32 (**)(Tex17B9B8 *, s32, s32, s32, s32)) njSetTextureInfoSlot))(&D_0018ADD8[4 + i], titleTextWork, 0x8902, 0x200, 0x20);
        (*((void (**)(Item17B9B8 *, Tex17B9B8 *, u32, u32)) njSetTextureNameSlot))(&D_0018A198[4 + i], &D_0018ADD8[4 + i], 0x89100004 + i, 0x40800000);
    }
    for (i = 0; i < 4; i++) {
        (*((s32 (**)(Tex17B9B8 *, s32, s32, s32, s32)) njSetTextureInfoSlot))(&D_0018ADD8[12 + i], titleTextWork, 0x8902, 0x80, 0x20);
        (*((void (**)(Item17B9B8 *, Tex17B9B8 *, u32, u32)) njSetTextureNameSlot))(&D_0018A198[12 + i], &D_0018ADD8[12 + i], 0x8910000C + i, 0x40800000);
    }
    for (i = 0; i < 2; i++) {
        (*((s32 (**)(Tex17B9B8 *, s32, s32, s32, s32)) njSetTextureInfoSlot))(&D_0018ADD8[16 + i], titleTextWork, 0x8902, 0x40, 0x20);
        (*((void (**)(Item17B9B8 *, Tex17B9B8 *, u32, u32)) njSetTextureNameSlot))(&D_0018A198[16 + i], &D_0018ADD8[16 + i], 0x89100010 + i, 0x40800000);
    }
    for (i = 0; i < 2; i++) {
        (*((s32 (**)(Tex17B9B8 *, s32, s32, s32, s32)) njSetTextureInfoSlot))(&D_0018ADD8[18 + i], titleTextWork, 0x8902, 0x100, 0x20);
        (*((void (**)(Item17B9B8 *, Tex17B9B8 *, u32, u32)) njSetTextureNameSlot))(&D_0018A198[18 + i], &D_0018ADD8[18 + i], 0x89100012 + i, 0x40800000);
    }
    D_00187C50.count = 0x14;
    do {
        func_0017B390(&D_00187C50);
    }
    while (0);
}
