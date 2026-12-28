// Parked: score 2229. Fewer table addresses are kept in saved registers than on the disc.
#include "common.h"
#include "field_draw.h"
#include "slots.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
} Slots178780;

typedef struct {
    s32 unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC;
    f32 unk10;
    f32 unk14;
} View178780;

extern s32 D_00187A84;
extern u8 D_00187A90[];
extern s32 D_00187A94;
extern NJS_SPRITE D_00187A98;
extern s32 D_00187AC4;
extern s32 D_00187AC8;
extern s32 D_00187ACC;
extern s32 D_00187AD0;
extern s32 D_00187AD4;
extern Slots178780 D_00187AF0;
extern View178780 D_00187B08;
extern void *D_00187B20;
extern u8 D_00187C60[];
extern s32 D_00187C70[4][3];
extern u8 D_00187CC0[];
extern s32 *D_0018BA78;
extern void *D_0018BA7C;
extern NJS_TEXANIM D_0018C180;
extern void func_00178E30(void);
extern void func_00179748(void);
extern void func_00179BB0();
extern void func_00179F00();
extern void func_0017A768();
extern void func_0017DE50();
extern void func_0017E368();
extern void func_00183A00();
extern s32 func_00184190();
extern void func_00185548(void);

void func_00178780(void) {
    s32 *flags;
    s32 mode;
    f32 scale;
    s32 i;
    s32 j;

    switch ((*(s32 (**)(void))func_0025EF30Slot)()) {
    case 1:
        scale = 1.0f;
        mode = 1;
        break;
    case 0:
        mode = 0x38;
        scale = 0.91f;
        break;
    case 2:
        mode = 0x3A;
        scale = 1.09f;
        break;
    }
    func_00257068(mode, 0, scale);
    (*(void (**)(s32, s32))func_002510C0_4Slot)(0xF, 6);
    func_00256C38(0, 0);
    njSetBackColor(0, 0, 0);
    njInitVertexBuffer(0x27100, 0, 0x27100, 0, 0);
    func_0025F2C8(&D_00187AC4, &D_00187AC8);
    D_00187ACC = func_00256D48(0);
    D_00187AD4 = func_00256D48(2);
    D_00187AD0 = func_00256D48(1);
    func_00259598(0, 0, 0);
    (*(void (**)(s32))njPrintSizeSlot)(0x10);
    (*(void (**)(s32))njPrintColorSlot)(D_00187A84);
    D_00187B20 = (*(void *(**)(s32))memAllocSlot)(0x5000);
    njInitTextureBuffer(D_00187B20, 0x5000);
    (*(void (**)(u8 *, s32))njInitTextureSlot)(D_00187CC0, 0x80);
    (*(void (**)(s32))njPrintColorSlot)(D_00187A84);
    (*(void (**)(void (*)(void)))njSetVSyncFunctionSlot)(func_00178E30);
    flags = *(s32 **)0x10400C;
    *flags &= ~1;
    func_00179BB0(flags);
    func_00185548();
    func_0017E368();
    D_00187A98.tlist = (NJS_TEXLIST *)D_00187C60;
    D_00187A98.tanim = &D_0018C180;
    D_00187A98.sx = 1.0f;
    D_00187A98.ang = 0;
    D_00187A98.sy = 1.0f;
    func_00179F00(D_00187C60);
    D_0018BA7C = (*(void *(**)(s32))memAllocSlot)(0x10000);
    (*(void (**)(void *, s32, s32))memsetSlot)(D_0018BA7C, 0, 0x10000);
    func_0017A768();
    D_00187AF0.unk4 = -1;
    D_00187AF0.unkC = -1;
    D_00187AF0.unk0 = -1;
    D_00187AF0.unk10 = -1;
    func_00183A00();
    D_00187AF0.unk0 = func_00184190(0x6BC);
    func_00179748();
    D_00187A94 = *D_0018BA78 & 0x7F;
    (*(void (**)(void *, s32, s32))memsetSlot)(D_0018BA78, 0, 0xE84);
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            D_00187C70[i][j] = 0;
        }
    }
    D_00187B08.unk0 = 1;
    D_00187B08.unk14 = -0.06f;
    D_00187B08.unk8 = 1.25f;
    D_00187B08.unk4 = 1.0f;
    D_00187B08.unkC = 0;
    D_00187B08.unk10 = 0;
    func_0017DE50(0xFF, D_00187A90, &D_00187B08, D_00187C70);
    njFadeDisable();
}
